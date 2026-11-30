// HID++ 2.0 features used: 0x8100 onboard profiles, 0x1B0C analog buttons (HITS), 0x2202 extended DPI,
// 0x8061 extended report rate, 0x8090 mode status. Sector layout and encodings were checked against a
// PRO X2 SUPERSTRIKE (profile format 8); other formats are refused. References: github.com/pwr-Solaar/Solaar,
// OpenMouse's HID++ client.
//
// A profile write is: check the stored CRC, change only the known bytes, write, read back and compare, put
// the old sector back if they differ. The first time a sector is changed, the original is saved under
// %APPDATA%\WirelessBattery\mouse-backup.
#include "mouse_settings.h"

#include <tlhelp32.h>

#include <chrono>
#include <condition_variable>
#include <cstdio>
#include <deque>
#include <map>
#include <mutex>
#include <thread>
#include <vector>

#include "drivers/drivers.h"
#include "hid.h"

namespace mouse {
namespace {

constexpr BYTE kSwId = 0x0B;  // not the battery driver's, so neither takes the other's replies
constexpr size_t kSector = 255;
constexpr BYTE kProfileFormat = 8;

// Offsets in a format 8 profile sector.
constexpr size_t kOffRateWireless = 0x00, kOffRateWired = 0x01, kOffDpiDefault = 0x02, kOffDpi = 0x04,
                 kOffHits = 0x26, kOffCrc = 253;

using Bytes = std::vector<BYTE>;

class Link {
public:
    // Finds the mouse with this unit id behind any Logitech receiver or cable.
    bool Open(const std::wstring& unit) {
        for (const auto& c : EnumHid()) {
            bool longHidpp = c.vid == 0x046D && c.outLen() == 20 &&
                             ((c.page() == 0xFF00 && c.usage() == 0x0002) || (c.page() == 0xFF43 && (c.usage() == 0x0202 || c.usage() == 0x0302)));
            if (!longHidpp || !dev_.Open(c)) continue;
            for (BYTE idx : { 1, 0xFF, 2, 3, 4, 5, 6 }) {
                idx_ = idx;
                BYTE f = Feature(0x0003, 1200);  // a sleeping mouse takes a while to answer
                Bytes p;
                if (!f || !Call(f, 0, {}, p) || p.size() < 5) continue;
                if (Hex4((USHORT)((p[1] << 8) | p[2])) + Hex4((USHORT)((p[3] << 8) | p[4])) == unit) return true;
            }
            dev_.Close();
        }
        return false;
    }
    bool wired() const { return idx_ == 0xFF; }

    bool Call(BYTE feature, BYTE fn, const Bytes& params, Bytes& out, int timeoutMs = 600) {
        Bytes m(20, 0);
        m[0] = 0x11;
        m[1] = idx_;
        m[2] = feature;
        m[3] = (BYTE)((fn << 4) | kSwId);
        for (size_t i = 0; i < params.size() && i < 16; i++) m[4 + i] = params[i];
        dev_.Flush();
        if (!dev_.Write(m)) return false;
        ULONGLONG end = GetTickCount64() + timeoutMs;
        Bytes r;
        while (GetTickCount64() < end) {
            if (dev_.Read(r, 20) < 7 || r[1] != idx_) continue;
            if (r[2] == feature && r[3] == m[3]) {
                out.assign(r.begin() + 4, r.end());
                out.resize(16, 0);
                return true;
            }
            if ((r[2] == 0xFF || r[2] == 0x8F) && r[3] == feature && r[4] == m[3]) return false;
        }
        return false;
    }
    BYTE Feature(USHORT id, int timeoutMs = 600) {
        Bytes p;
        return Call(0, 0, { (BYTE)(id >> 8), (BYTE)id }, p, timeoutMs) ? p[0] : 0;
    }

private:
    HidDev dev_;
    BYTE idx_ = 1;
};

unsigned short Crc(const Bytes& d, size_t n) {
    unsigned short c = 0xFFFF;
    for (size_t i = 0; i < n; i++) {
        c ^= (unsigned short)(d[i] << 8);
        for (int b = 0; b < 8; b++) c = (c & 0x8000) ? (unsigned short)((c << 1) ^ 0x1021) : (unsigned short)(c << 1);
    }
    return c;
}

bool CrcOk(const Bytes& d) { return Crc(d, kOffCrc) == (unsigned short)((d[kOffCrc] << 8) | d[kOffCrc + 1]); }

bool ReadSector(Link& l, BYTE prof, unsigned short sector, Bytes& d) {
    d.assign(kSector, 0);
    for (size_t off = 0; off < kSector; off += 16) {
        size_t at = off + 16 <= kSector ? off : kSector - 16;
        Bytes p;
        if (!l.Call(prof, 5, { (BYTE)(sector >> 8), (BYTE)sector, 0, (BYTE)at }, p)) return false;
        for (size_t i = 0; i < 16; i++) d[at + i] = p[i];
    }
    return true;
}

bool WriteSector(Link& l, BYTE prof, unsigned short sector, const Bytes& d) {
    Bytes p;
    if (!l.Call(prof, 6, { (BYTE)(sector >> 8), (BYTE)sector, 0, 0, 0, (BYTE)kSector }, p, 2000)) return false;
    for (size_t off = 0; off < d.size(); off += 16) {
        Bytes chunk(16, 0xFF);
        for (size_t i = 0; i < 16 && off + i < d.size(); i++) chunk[i] = d[off + i];
        if (!l.Call(prof, 7, chunk, p, 2000)) return false;
    }
    return l.Call(prof, 8, {}, p, 3000);
}

void SaveOriginal(const std::wstring& unit, unsigned short sector, const Bytes& d) {
    wchar_t appData[MAX_PATH];
    DWORD len = GetEnvironmentVariableW(L"APPDATA", appData, MAX_PATH);
    if (!len || len >= MAX_PATH) return;
    std::wstring dir = std::wstring(appData) + L"\\WirelessBattery";
    CreateDirectoryW(dir.c_str(), nullptr);
    dir += L"\\mouse-backup";
    CreateDirectoryW(dir.c_str(), nullptr);
    std::wstring path = dir + L"\\" + unit + L"-sector-" + Hex4(sector) + L".bin";
    HANDLE f = CreateFileW(path.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_NEW, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (f == INVALID_HANDLE_VALUE) return;  // already there: keep the first one
    DWORD written;
    WriteFile(f, d.data(), (DWORD)d.size(), &written, nullptr);
    CloseHandle(f);
}

// G HUB's agent drives the mouse in host mode and rewrites its settings while it runs.
bool GhubRunning() {
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snap == INVALID_HANDLE_VALUE) return false;
    PROCESSENTRY32W e{};
    e.dwSize = sizeof(e);
    bool found = false;
    for (BOOL more = Process32FirstW(snap, &e); more && !found; more = Process32NextW(snap, &e))
        found = !_wcsicmp(e.szExeFile, L"lghub_agent.exe");
    CloseHandle(snap);
    return found;
}

struct Session {
    Link link;
    BYTE prof = 0, hits = 0, rate = 0, surface = 0;
    unsigned short sector = 0;
    Bytes data;  // the current profile sector
};

// Opens the mouse and reads its current profile. Returns the status that describes the outcome.
State::Status Load(const std::wstring& key, Session& s) {
    const std::wstring prefix = L"logi:unit:";
    if (key.rfind(prefix, 0) != 0) return State::Status::Unsupported;
    if (!s.link.Open(key.substr(prefix.size()))) return State::Status::Unreachable;
    s.prof = s.link.Feature(0x8100);
    s.hits = s.link.Feature(0x1B0C);
    if (!s.prof || !s.hits) return State::Status::Unsupported;
    s.rate = s.link.Feature(0x8061);
    s.surface = s.link.Feature(0x8090);

    Bytes p;
    if (!s.link.Call(s.prof, 0, {}, p)) return State::Status::Unreachable;
    if (p[1] != kProfileFormat || (size_t)((p[7] << 8) | p[8]) != kSector) return State::Status::Unsupported;

    // In host mode the mouse reports no current profile: take the first enabled one from the directory.
    if (!s.link.Call(s.prof, 4, {}, p)) return State::Status::Unreachable;
    s.sector = (unsigned short)((p[0] << 8) | p[1]);
    if (s.sector == 0) {
        Bytes dir;
        if (!ReadSector(s.link, s.prof, 0, dir)) return State::Status::Unreachable;
        for (size_t i = 0; i + 3 < kSector; i += 4) {
            if (dir[i] == 0xFF && dir[i + 1] == 0xFF) break;
            if (dir[i + 2]) {
                s.sector = (unsigned short)((dir[i] << 8) | dir[i + 1]);
                break;
            }
        }
    }
    if (s.sector == 0 || s.sector >= 0x0100) return State::Status::ReadOnly;
    if (!ReadSector(s.link, s.prof, s.sector, s.data)) return State::Status::Unreachable;
    if (!CrcOk(s.data)) return State::Status::ReadOnly;
    return State::Status::Ready;
}

// The DPI stage the profile starts on.
size_t DpiOffset(const Bytes& d) {
    int stage = d[kOffDpiDefault] < 5 ? d[kOffDpiDefault] : 0;
    return kOffDpi + 5 * (size_t)stage;
}

State ReadState(const std::wstring& key) {
    State st;
    Session s;
    st.status = Load(key, s);
    if (st.status != State::Status::Ready) return st;

    const Bytes& d = s.data;
    Click* clicks[2] = { &st.left, &st.right };
    for (int b = 0; b < 2; b++) {
        const BYTE* q = &d[kOffHits + 3 * b];
        clicks[b]->actuation = q[0] >> 2;
        clicks[b]->rapidLevel = q[1] >> 2;
        clicks[b]->rapidOn = (q[1] & 1) != 0;
        clicks[b]->haptics = q[2] >> 2;
    }
    size_t at = DpiOffset(d);
    st.dpi = d[at] | (d[at + 1] << 8);
    st.rate = d[s.link.wired() ? kOffRateWired : kOffRateWireless];
    Bytes p;
    BYTE connection = s.link.wired() ? 0 : 1;
    if (s.rate && s.link.Call(s.rate, 0, { connection }, p)) st.rateMask = (p[0] << 8) | p[1];
    if (s.surface && s.link.Call(s.surface, 0, {}, p)) st.surface = (p[1] >> 1) & 3;
    if (GhubRunning()) st.status = State::Status::GhubRunning;
    return st;
}

// Patches one setting into a profile sector. Returns false for a value out of range.
bool Patch(Bytes& d, bool wired, Setting setting, int value) {
    switch (setting) {
        case Setting::LeftActuation: case Setting::RightActuation:
            if (value < 1 || value > 10) return false;
            d[kOffHits + (setting == Setting::RightActuation ? 3 : 0)] = (BYTE)(value << 2);
            return true;
        case Setting::LeftRapid: case Setting::RightRapid: {
            if (value < 0 || value > 5) return false;
            BYTE& q = d[kOffHits + (setting == Setting::RightRapid ? 3 : 0) + 1];
            q = value ? (BYTE)((value << 2) | 1) : (BYTE)(q & ~1);  // off keeps the level, as G HUB does
            return true;
        }
        case Setting::LeftHaptics: case Setting::RightHaptics:
            if (value < 0 || value > 5) return false;
            d[kOffHits + (setting == Setting::RightHaptics ? 3 : 0) + 2] = (BYTE)(value << 2);
            return true;
        case Setting::Dpi: {
            if (value < 100 || value > 32000) return false;
            size_t at = DpiOffset(d);
            d[at] = d[at + 2] = (BYTE)value;  // X and Y; the lift-off byte after them stays
            d[at + 1] = d[at + 3] = (BYTE)(value >> 8);
            return true;
        }
        case Setting::Rate:
            if (value < 0 || value > 6) return false;
            d[wired ? kOffRateWired : kOffRateWireless] = (BYTE)value;
            return true;
        default: return false;
    }
}

bool Change(const std::wstring& key, Setting setting, int value) {
    if (GhubRunning()) return false;
    Session s;
    if (Load(key, s) != State::Status::Ready) return false;
    Bytes p;

    if (setting == Setting::Surface) {
        // modeStatus1 bits 1-2, written under a change mask; not part of the profile.
        if (!s.surface || value < 0 || value > 2) return false;
        if (s.link.Call(s.surface, 0, {}, p) && ((p[1] >> 1) & 3) == value) return true;
        if (!s.link.Call(s.surface, 1, { 0x00, (BYTE)(value << 1), 0x00, 0x06 }, p, 2000)) return false;
        return s.link.Call(s.surface, 0, {}, p) && ((p[1] >> 1) & 3) == value;
    }

    // Onboard mode: the mouse runs what it has stored.
    if (!s.link.Call(s.prof, 2, {}, p)) return false;
    if (p[0] != 1 && (!s.link.Call(s.prof, 1, { 1 }, p) || !s.link.Call(s.prof, 2, {}, p) || p[0] != 1)) return false;

    Bytes next = s.data;
    if (!Patch(next, s.link.wired(), setting, value)) return false;
    if (next != s.data) {
        unsigned short crc = Crc(next, kOffCrc);
        next[kOffCrc] = (BYTE)(crc >> 8);
        next[kOffCrc + 1] = (BYTE)crc;
        SaveOriginal(key.substr(key.rfind(L':') + 1), s.sector, s.data);
        WriteSector(s.link, s.prof, s.sector, next);
        Bytes check;
        if (!ReadSector(s.link, s.prof, s.sector, check) || check != next) {
            if (check != s.data) WriteSector(s.link, s.prof, s.sector, s.data);
            return false;
        }
    }
    // Reload the profile so the change acts now, and set the buttons live as well.
    s.link.Call(s.prof, 3, { (BYTE)(s.sector >> 8), (BYTE)s.sector }, p);
    for (BYTE b = 0; b < 2; b++)
        s.link.Call(s.hits, 1, { b, next[kOffHits + 3 * b], next[kOffHits + 3 * b + 1], next[kOffHits + 3 * b + 2] }, p);
    return true;
}

struct Job {
    std::wstring key;
    bool change = false;
    Setting setting = Setting::Dpi;
    int value = 0;
    ULONGLONG due = 0;  // a change waits a moment, so a run of clicks ends in one write
};

constexpr ULONGLONG kSettleMs = 500;

std::mutex g_lock;
std::condition_variable g_wake;
std::deque<Job> g_jobs;
std::map<std::wstring, State> g_states;
std::thread g_thread;
bool g_stop = false;
HWND g_notify = nullptr;
UINT g_message = 0;

void Run() {
    for (;;) {
        Job job;
        {
            std::unique_lock<std::mutex> l(g_lock);
            g_wake.wait(l, [] { return g_stop || !g_jobs.empty(); });
            if (g_jobs.empty()) return;  // stopping, and every change has been written
            while (!g_stop && g_jobs.front().change && GetTickCount64() < g_jobs.front().due)
                g_wake.wait_for(l, std::chrono::milliseconds(g_jobs.front().due - GetTickCount64() + 1));
            job = g_jobs.front();
            g_jobs.pop_front();
        }
        bool failed;
        State st;
        {
            std::lock_guard<std::mutex> bus(LogitechBus());
            failed = job.change && !Change(job.key, job.setting, job.value);
            st = ReadState(job.key);
        }
        {
            std::lock_guard<std::mutex> l(g_lock);
            auto old = g_states.find(job.key);
            // A failure stays noted until a later change works.
            st.writeFailed = failed || (!job.change && old != g_states.end() && old->second.writeFailed);
            // A sleeping mouse does not erase what was read before.
            if (st.status == State::Status::Unreachable && old != g_states.end() && old->second.dpi) {
                State kept = old->second;
                kept.status = st.status;
                kept.writeFailed = st.writeFailed;
                st = kept;
            }
            // With another change queued, the values on screen are already newer than this reading.
            bool pending = false;
            for (const auto& j : g_jobs) pending |= j.change && j.key == job.key;
            if (pending && old != g_states.end()) old->second.writeFailed = st.writeFailed;
            else g_states[job.key] = st;
        }
        if (g_notify) PostMessageW(g_notify, g_message, 0, 0);
    }
}

void Push(const Job& job) {
    {
        std::lock_guard<std::mutex> l(g_lock);
        if (g_stop || !g_thread.joinable()) return;
        // One pending read per device is enough, and a newer value replaces an unwritten one.
        for (auto& j : g_jobs)
            if (j.key == job.key && j.change == job.change && (!job.change || j.setting == job.setting)) {
                j.value = job.value;
                j.due = job.due;
                return;
            }
        g_jobs.push_back(job);
    }
    g_wake.notify_one();
}

}  // namespace

void Start(HWND notify, UINT message) {
    g_notify = notify;
    g_message = message;
    g_stop = false;
    g_thread = std::thread(Run);
}

void Stop() {
    if (!g_thread.joinable()) return;
    {
        std::lock_guard<std::mutex> l(g_lock);
        g_stop = true;
        // Drop pending reads; a change in progress or queued is still written, never cut off half way.
        for (auto it = g_jobs.begin(); it != g_jobs.end();) it = it->change ? it + 1 : g_jobs.erase(it);
        g_notify = nullptr;
    }
    g_wake.notify_one();
    g_thread.join();
}

State Get(const std::wstring& key) {
    std::lock_guard<std::mutex> l(g_lock);
    auto it = g_states.find(key);
    return it == g_states.end() ? State{} : it->second;
}

void RequestRead(const std::wstring& key) {
    Job j;
    j.key = key;
    Push(j);
}

void RequestChange(const std::wstring& key, Setting setting, int value) {
    {
        // Show the new value at once; the read after the write replaces it with what the mouse holds.
        std::lock_guard<std::mutex> l(g_lock);
        auto it = g_states.find(key);
        if (it != g_states.end()) {
            State& s = it->second;
            auto rapid = [value](Click& c) { c.rapidOn = value > 0; if (value > 0) c.rapidLevel = value; };
            switch (setting) {
                case Setting::LeftActuation: s.left.actuation = value; break;
                case Setting::LeftRapid: rapid(s.left); break;
                case Setting::LeftHaptics: s.left.haptics = value; break;
                case Setting::RightActuation: s.right.actuation = value; break;
                case Setting::RightRapid: rapid(s.right); break;
                case Setting::RightHaptics: s.right.haptics = value; break;
                case Setting::Dpi: s.dpi = value; break;
                case Setting::Rate: s.rate = value; break;
                case Setting::Surface: s.surface = value; break;
            }
        }
    }
    Job j;
    j.key = key;
    j.change = true;
    j.setting = setting;
    j.value = value;
    j.due = GetTickCount64() + kSettleMs;
    Push(j);
}

}  // namespace mouse
