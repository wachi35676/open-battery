// Razer BlackShark V3 on its HyperSpeed dongle (1532:057A), vendor collection on interface 5.
// 64-byte output report 02: [02][00][60][00 00][00][size = 4 + argc][00 00][route][class][00][argc][args..],
// [62] = XOR of bytes 0..61. Route 80 passes the command on to the headset; 00 is for the dongle itself.
// Replies: [02][status][60]..[10]=class [12]=n [13..]=data; status 02 = done, 01 / 03 = busy, send again.
// A setting is read with its class & 0x7F and written with the class itself (5C / DC game-chat), except:
// sidetone (write 98 [1] then 99 [level], read 19), the mic-mute prompt (65 / E5 take a prompt index 0 first),
// and the speaker EQ, which is written as a batch: E1 [1], 95 [slot, bands], E0 [slot info, active = 1], E1 [2].
// EQ bands are sign-magnitude: -3 dB is 0x83. Commands and their order are those Synapse 4 sends (decoded
// from its device module for product 1401/1402 and checked against this headset); nothing else is ever
// sent, in particular never EF (factory reset) or the dongle mode write.
#include "headset_settings.h"

#include <tlhelp32.h>

#include <algorithm>
#include <chrono>
#include <condition_variable>
#include <deque>
#include <map>
#include <mutex>
#include <thread>
#include <vector>

#include "drivers/drivers.h"
#include "hid.h"

namespace headset {
namespace {

using Bytes = std::vector<BYTE>;
constexpr USHORT kVid = 0x1532, kPid = 0x057A;

class Link {
public:
    bool Open() {
        for (const auto& c : EnumHid())
            if (c.vid == kVid && c.pid == kPid && c.iface == 5 && c.outLen() >= 64 && c.inLen() >= 15 && dev_.Open(c))
                return true;
        return false;
    }

    // Sends one command and waits for its reply; `data` gets the reply's data bytes.
    bool Call(BYTE route, BYTE cls, const Bytes& args, Bytes* data = nullptr) {
        Bytes b(64, 0);
        b[0] = 0x02;
        b[2] = 0x60;
        b[6] = (BYTE)(4 + args.size());
        b[9] = route;
        b[10] = cls;
        b[12] = (BYTE)args.size();
        for (size_t i = 0; i < args.size() && 13 + i < 62; i++) b[13 + i] = args[i];
        BYTE x = 0;
        for (int i = 0; i < 62; i++) x ^= b[i];
        b[62] = x;
        for (int attempt = 0; attempt < 3; attempt++) {
            Pace();
            dev_.Flush();
            if (!dev_.Write(b)) return false;
            ULONGLONG end = GetTickCount64() + 600;
            Bytes r;
            int status = -1;
            for (;;) {
                int left = (int)((LONGLONG)end - (LONGLONG)GetTickCount64());
                if (left <= 0 || dev_.Read(r, left) < 15) break;
                if (r[0] == 0x02 && r[2] == 0x60 && r[10] == cls) {
                    status = r[1];
                    break;
                }
            }
            if (status == 0x02) {
                if (data) {
                    size_t n = r[12];
                    data->assign(r.begin() + 13, r.begin() + (std::min)(r.size(), 13 + n));
                }
                return true;
            }
            if (status != 0x01 && status != 0x03) return false;  // no reply, or refused
        }
        return false;
    }

    // A setting on the headset: GET `cls` -> data[0].
    int Value(BYTE cls) {
        Bytes d;
        return Call(0x80, cls, {}, &d) && !d.empty() ? d[0] : -1;
    }

private:
    void Pace() {  // the dongle wants a short gap between commands
        ULONGLONG now = GetTickCount64();
        if (now - last_ < 30) Sleep((DWORD)(30 - (now - last_)));
        last_ = GetTickCount64();
    }
    HidDev dev_;
    ULONGLONG last_ = 0;
};

int Db(BYTE b) { return (b & 0x80) ? -(int)(b & 0x7F) : (int)b; }
BYTE Raw(int db) {
    if (db > kMaxDb) db = kMaxDb;
    if (db < -kMaxDb) db = -kMaxDb;
    return db < 0 ? (BYTE)(0x80 | -db) : (BYTE)db;
}

bool SynapseRunning() {
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snap == INVALID_HANDLE_VALUE) return false;
    PROCESSENTRY32W e{};
    e.dwSize = sizeof(e);
    bool found = false;
    for (BOOL more = Process32FirstW(snap, &e); more && !found; more = Process32NextW(snap, &e))
        found = !_wcsicmp(e.szExeFile, L"RazerAppEngine.exe");
    CloseHandle(snap);
    return found;
}

// One EQ slot as the headset stores it: [slot, prompt, enabled, active, preset id, custom] and its bands.
struct Slot {
    Bytes info;
    Bytes bands;  // 10 raw bytes
};

bool ReadSlot(Link& l, int slot, Slot& s) {
    Bytes d;
    if (!l.Call(0x80, 0x60, { (BYTE)slot }, &d) || d.size() < 6 || d[0] != slot) return false;
    s.info = d;
    if (!l.Call(0x80, 0x15, { (BYTE)slot }, &d) || d.size() < 1 + kBands || d[0] != slot) return false;
    s.bands.assign(d.begin() + 1, d.begin() + 1 + kBands);
    return true;
}

bool ReadMicBands(Link& l, int* bands) {
    Bytes d;
    if (!l.Call(0x80, 0x17, {}, &d) || d.size() < kBands) return false;
    for (int i = 0; i < kBands; i++) bands[i] = Db(d[i]);
    return true;
}

bool Connected(Link& l) {
    Bytes d;
    return l.Call(0x00, 0x20, {}, &d) && !d.empty() && d[0] == 1;
}

State ReadState(Link& l) {
    State st;
    if (!Connected(l)) {
        st.status = State::Status::Unreachable;
        return st;
    }
    st.gameChat = l.Value(0x5C);
    st.sidetone = l.Value(0x19);
    int mic = l.Value(0x16);
    st.micPreset = mic >= 0x20 && mic <= 0x23 ? mic - 0x20 : -1;
    ReadMicBands(l, st.micBands);
    st.headsetEq = l.Value(0x1E) != 0;
    st.powerOff = l.Value(0x2C);
    st.lowLatency = l.Value(0x5F);
    st.callMix = l.Value(0x5D);
    st.wheel = l.Value(0x6A);
    st.light = l.Value(0x66);
    Bytes d;
    if (l.Call(0x80, 0x65, { 0 }, &d) && d.size() >= 2) st.mutePrompt = d[1];
    for (int i = 0; i < kEqSlots; i++) {
        Slot s;
        if (!ReadSlot(l, i, s)) continue;
        st.eq[i].enabled = s.info[2] != 0;
        st.eq[i].cloudId = s.info[4];
        for (int b = 0; b < kBands; b++) st.eq[i].bands[b] = Db(s.bands[b]);
        if (s.info[3]) st.activeEq = i;
    }
    // A headset that stopped answering half way is treated as gone, not as one with odd settings.
    st.status = (st.gameChat < 0 || st.sidetone < 0 || st.activeEq < 0) ? State::Status::Unreachable : State::Status::Ready;
    if (st.status == State::Status::Ready && SynapseRunning()) st.status = State::Status::SynapseRunning;
    return st;
}

// Writes one slot's bands and makes it the active preset, the way Synapse does.
bool WriteSlot(Link& l, int slot, const Slot& s) {
    // THX Spatial in Synapse switches the headset's own EQ off; without Synapse the presets need it on.
    if (l.Value(0x1E) == 0 && (!l.Call(0x80, 0x9E, { 1 }) || l.Value(0x1E) != 1)) return false;
    Bytes bands = { (BYTE)slot };
    bands.insert(bands.end(), s.bands.begin(), s.bands.end());
    Bytes info = s.info;
    info[3] = 1;
    bool ok = l.Call(0x80, 0xE1, { 1 }) && l.Call(0x80, 0x95, bands) && l.Call(0x80, 0xE0, info);
    ok = l.Call(0x80, 0xE1, { 2 }) && ok;  // always close the batch
    if (!ok) return false;
    Slot check;
    return ReadSlot(l, slot, check) && check.info[3] == 1 && check.bands == s.bands;
}

bool Set(Link& l, BYTE cls, BYTE value) { return l.Call(0x80, cls, { value }) && l.Value((BYTE)(cls & 0x7F)) == value; }

bool Change(Link& l, Setting setting, int value, int band) {
    switch (setting) {
        case Setting::GameChat: return value >= 0 && value <= 20 && Set(l, 0xDC, (BYTE)value);
        case Setting::Sidetone:
            return value >= 0 && value <= 15 && l.Call(0x80, 0x98, { 1 }) && l.Call(0x80, 0x99, { (BYTE)value }) &&
                   l.Value(0x19) == value;
        case Setting::MicPreset: return value >= 0 && value <= 3 && Set(l, 0x96, (BYTE)(0x20 + value));
        case Setting::PowerOff:
            return (value == 0 || value == 15 || value == 30 || value == 45 || value == 60) && Set(l, 0xAC, (BYTE)value);
        case Setting::LowLatency: {
            if (value != 0 && value != 1) return false;
            l.Call(0x80, 0xDF, { (BYTE)value });  // the link renegotiates: the reply may be lost
            for (int i = 0; i < 10; i++) {
                if (l.Value(0x5F) == value) return true;
                Sleep(200);
            }
            return false;
        }
        case Setting::CallMix: return value >= 0 && value <= 2 && Set(l, 0xDD, (BYTE)value);
        case Setting::Wheel: return ((value >= 0 && value <= 3) || value == 47) && Set(l, 0xEA, (BYTE)value);
        case Setting::Light: return value >= 0 && value <= 2 && Set(l, 0xE6, (BYTE)value);
        case Setting::MutePrompt: {
            Bytes d;
            return (value == 0 || value == 1) && l.Call(0x80, 0xE5, { 0, (BYTE)value }) &&
                   l.Call(0x80, 0x65, { 0 }, &d) && d.size() >= 2 && d[1] == value;
        }
        case Setting::MicBand: {
            int bands[kBands];
            if (band < 0 || band >= kBands || !ReadMicBands(l, bands)) return false;
            bands[band] = value;
            Bytes raw;
            for (int b : bands) raw.push_back(Raw(b));
            int check[kBands];
            return l.Call(0x80, 0x97, raw) && ReadMicBands(l, check) && Raw(check[band]) == Raw(value);
        }
        case Setting::EqPreset: {
            Slot s;
            return value >= 0 && value < kEqSlots && ReadSlot(l, value, s) && WriteSlot(l, value, s);
        }
        case Setting::EqBand: case Setting::EqReset: {
            // `value` dB for `band` of the active preset, or all of its factory bands.
            int active = -1;
            Slot s;
            for (int i = 0; i < kEqSlots && active < 0; i++)
                if (ReadSlot(l, i, s) && s.info[3]) active = i;
            if (active < 0) return false;
            if (setting == Setting::EqReset) {
                for (BYTE& b : s.bands) b = 0;
            } else {
                if (band < 0 || band >= kBands) return false;
                s.bands[band] = Raw(value);
            }
            return WriteSlot(l, active, s);
        }
        case Setting::MicReset: {
            int check[kBands];
            return l.Call(0x80, 0x97, Bytes(kBands, 0)) && ReadMicBands(l, check) &&
                   std::all_of(check, check + kBands, [](int b) { return b == 0; });
        }
    }
    return false;
}

struct Job {
    std::wstring key;
    bool change = false;
    Setting setting = Setting::GameChat;
    int value = 0, band = 0;
    ULONGLONG due = 0;  // a change waits a moment, so a run of clicks ends in one write
};

constexpr ULONGLONG kSettleMs = 400;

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
        bool failed = false;
        State st;
        {
            std::lock_guard<std::mutex> bus(RazerBus());
            Link link;
            if (!link.Open()) {
                st.status = State::Status::Unreachable;
                failed = job.change;
            } else {
                if (job.change) failed = SynapseRunning() || !Change(link, job.setting, job.value, job.band);
                st = ReadState(link);
            }
        }
        {
            std::lock_guard<std::mutex> l(g_lock);
            auto old = g_states.find(job.key);
            st.writeFailed = failed || (!job.change && old != g_states.end() && old->second.writeFailed);
            // A headset that is off does not erase what was read before.
            if (st.status == State::Status::Unreachable && old != g_states.end() && old->second.gameChat >= 0) {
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
            if (j.key == job.key && j.change == job.change &&
                (!job.change || (j.setting == job.setting && j.band == job.band))) {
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
        for (auto it = g_jobs.begin(); it != g_jobs.end();) it = it->change ? it + 1 : g_jobs.erase(it);
        g_notify = nullptr;
    }
    g_wake.notify_one();
    g_thread.join();
}

bool Supported(const std::wstring& key) { return key == L"blackshark:" + Hex4(kPid); }

State Get(const std::wstring& key) {
    std::lock_guard<std::mutex> l(g_lock);
    auto it = g_states.find(key);
    return it == g_states.end() ? State{} : it->second;
}

void RequestRead(const std::wstring& key) {
    if (!Supported(key)) return;
    Job j;
    j.key = key;
    Push(j);
}

void RequestChange(const std::wstring& key, Setting setting, int value, int band) {
    if (!Supported(key)) return;
    {
        // Show the new value at once; the read after the write replaces it with what the headset holds.
        std::lock_guard<std::mutex> l(g_lock);
        auto it = g_states.find(key);
        if (it != g_states.end()) {
            State& s = it->second;
            switch (setting) {
                case Setting::GameChat: s.gameChat = value; break;
                case Setting::Sidetone: s.sidetone = value; break;
                case Setting::MicPreset: s.micPreset = value; break;
                case Setting::EqPreset: s.activeEq = value; break;
                case Setting::PowerOff: s.powerOff = value; break;
                case Setting::LowLatency: s.lowLatency = value; break;
                case Setting::CallMix: s.callMix = value; break;
                case Setting::Wheel: s.wheel = value; break;
                case Setting::Light: s.light = value; break;
                case Setting::MutePrompt: s.mutePrompt = value; break;
                case Setting::MicBand: if (band >= 0 && band < kBands) s.micBands[band] = value; break;
                case Setting::EqBand:
                    if (band >= 0 && band < kBands && s.activeEq >= 0) s.eq[s.activeEq].bands[band] = value;
                    break;
                case Setting::EqReset:
                    if (s.activeEq >= 0) std::fill(s.eq[s.activeEq].bands, s.eq[s.activeEq].bands + kBands, 0);
                    break;
                case Setting::MicReset: std::fill(s.micBands, s.micBands + kBands, 0); break;
            }
        }
    }
    Job j;
    j.key = key;
    j.change = true;
    j.setting = setting;
    j.value = value;
    j.band = band;
    j.due = GetTickCount64() + kSettleMs;
    Push(j);
}

}  // namespace headset
