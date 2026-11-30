#include "device_controls.h"

#include <cmath>
#include "audio_control.h"
#include "i18n.h"
#include "mouse_settings.h"

namespace controls {
namespace {

using Control = flyout::Control;
using Kind = flyout::Control::Kind;

constexpr int kMicMute = 10, kMicLevel = 11, kSpeakerMute = 12, kSpeakerVolume = 13;
// Mouse: kMouseSetting + mouse::Setting; the left and right click share one set of ramps.
constexpr int kMouseTab = 20, kMouseSide = 21, kDpiPreset = 22, kMouseSetting = 30;
int g_tab = 0;   // 0 clicks, 1 sensor
int g_side = 0;  // which click the ramps show: 0 left, 1 right

const wchar_t* const kRates[] = { L"125", L"250", L"500", L"1K", L"2K", L"4K", L"8K" };
constexpr int kPresets[] = { 400, 800, 1600, 3200 };

// Segoe Fluent Icons.
constexpr wchar_t kGlyphMic = 0xE720, kGlyphMicOff = 0xEC54, kGlyphSpeaker = 0xE767, kGlyphMute = 0xE74F,
                  kGlyphHistory = 0xE81C;

Control Make(Kind kind, int id, const std::wstring& label, wchar_t glyph = 0) {
    Control c;
    c.kind = kind;
    c.id = id;
    c.label = label;
    c.glyph = glyph;
    return c;
}

Control Note(const std::wstring& text) {
    Control c = Make(Kind::Note, 0, L"");
    c.text = text;
    return c;
}

Control Space(float height) {
    Control c = Make(Kind::Space, 0, L"");
    c.value = height;
    return c;
}

Control Level(int id, int toggle, const std::wstring& label, const audio::Endpoint& e, wchar_t live, wchar_t muted) {
    Control c = Make(Kind::Level, id, label, e.muted ? muted : live);
    c.toggle = toggle;
    c.on = e.muted;
    c.value = std::round(e.volume * 100);
    c.min = 0;
    c.max = 100;
    c.step = 1;
    c.format = [](float v) { return std::to_wstring((int)v) + L"%"; };
    c.text = e.muted ? std::wstring(T(L"Muted")) : c.format(c.value);
    return c;
}

void Headset(std::vector<Control>& out, const std::wstring& name) {
    audio::Headset h = audio::Find(audio::ModelToken(name));
    if (!h.any()) {
        out.push_back(Note(T(L"Windows has no sound device for this headset right now.")));
        return;
    }
    if (h.microphone.found)
        out.push_back(Level(kMicLevel, kMicMute, T(L"Microphone"), h.microphone, kGlyphMic, kGlyphMicOff));
    if (h.speakers.found)
        out.push_back(Level(kSpeakerVolume, kSpeakerMute, T(L"Headphones"), h.speakers, kGlyphSpeaker, kGlyphMute));
}

int Id(mouse::Setting s) { return kMouseSetting + (int)s; }

Control Options(Kind kind, int id, const std::wstring& label, std::vector<std::wstring> options, int selected) {
    Control c = Make(kind, id, label);
    c.options = std::move(options);
    c.selected = selected;
    return c;
}

// Bars for 1..max. `off`: the label of the tile that stands for 0 (empty: there is no off).
Control Ramp(int id, const std::wstring& label, int value, int max, const std::wstring& off) {
    Control c = Make(Kind::Ramp, id, label);
    c.value = (float)value;
    c.min = 1;
    c.max = (float)max;
    if (!off.empty()) c.options = { off };
    c.format = [off](float v) { return v < 1 ? off : std::to_wstring((int)v); };
    c.text = c.format(c.value);
    return c;
}

void Mouse(std::vector<Control>& out, const DeviceStatus& device) {
    using Status = mouse::State::Status;
    using Setting = mouse::Setting;
    mouse::State m = mouse::Get(device.key);
    switch (m.status) {
        case Status::Unknown: out.push_back(Note(T(L"Reading the mouse..."))); return;
        case Status::Unsupported: return;
        case Status::ReadOnly: out.push_back(Note(T(L"This profile on the mouse cannot be changed."))); return;
        case Status::Unreachable: out.push_back(Note(T(L"The mouse is not answering. Move it to wake it."))); break;
        case Status::GhubRunning: out.push_back(Note(T(L"Close G HUB to change these: it controls the mouse while it runs."))); break;
        default: break;
    }
    if (!m.dpi) return;  // never read
    if (m.writeFailed) out.push_back(Note(T(L"The last change was not saved. The mouse kept its setting.")));

    out.push_back(Options(Kind::Tabs, kMouseTab, L"", { T(L"Clicks"), T(L"Sensor") }, g_tab));
    size_t first = out.size();
    std::wstring off = T(L"Off");
    if (g_tab == 0) {
        auto line = [&off](const mouse::Click& c) {  // actuation / rapid trigger / haptics
            return std::to_wstring(c.actuation) + L"  \u00B7  " + (c.rapidOn ? std::to_wstring(c.rapidLevel) : off) + L"  \u00B7  " +
                   (c.haptics ? std::to_wstring(c.haptics) : off);
        };
        Control sides = Options(Kind::Buttons, kMouseSide, L"", { T(L"Left click"), T(L"Right click") }, g_side);
        sides.details = { line(m.left), line(m.right) };
        out.push_back(sides);
        const mouse::Click& c = g_side ? m.right : m.left;
        out.push_back(Ramp(Id(g_side ? Setting::RightActuation : Setting::LeftActuation), T(L"Actuation point"), c.actuation, 10, L""));
        out.push_back(Ramp(Id(g_side ? Setting::RightRapid : Setting::LeftRapid), T(L"Rapid trigger"), c.rapidOn ? c.rapidLevel : 0, 5, off));
        out.push_back(Ramp(Id(g_side ? Setting::RightHaptics : Setting::LeftHaptics), T(L"Click haptics"), c.haptics, 5, off));
    } else {
        Control dpi = Make(Kind::Stepper, Id(Setting::Dpi), L"DPI");
        dpi.value = (float)m.dpi;
        dpi.min = 100;
        dpi.max = 32000;
        dpi.step = 50;
        dpi.format = [](float v) { return std::to_wstring((int)v); };
        dpi.text = dpi.format(dpi.value);
        out.push_back(dpi);

        std::vector<std::wstring> presets;
        int preset = -1;
        for (int i = 0; i < 4; i++) {
            presets.push_back(std::to_wstring(kPresets[i]));
            if (m.dpi == kPresets[i]) preset = i;
        }
        out.push_back(Options(Kind::Track, kDpiPreset, T(L"DPI presets"), presets, preset));

        // The rates this mouse offers.
        std::vector<std::wstring> rates;
        int selected = -1;
        for (int i = 0; i < 7; i++) {
            if (!(m.rateMask & (1u << i))) continue;
            if (i == m.rate) selected = (int)rates.size();
            rates.push_back(kRates[i]);
        }
        if (!rates.empty()) out.push_back(Options(Kind::Track, Id(Setting::Rate), T(L"Polling rate (Hz)"), rates, selected));
        if (m.surface >= 0)
            out.push_back(Options(Kind::Track, Id(Setting::Surface), T(L"Gaming surface"), { T(L"Auto"), T(L"On"), T(L"Off") }, m.surface));
        out.push_back(Space(8));  // as tall as the other tab, so the panel does not jump
    }

    // Shown but not changeable while the mouse cannot take a change.
    if (m.status != Status::Ready)
        for (size_t i = first; i < out.size(); i++)
            if (out[i].id != kMouseSide) out[i].enabled = false;
}

void ApplyMouse(const DeviceStatus& device, int id, int value) {
    auto setting = (mouse::Setting)(id - kMouseSetting);
    if (setting == mouse::Setting::Rate) {  // segment number -> rate index
        unsigned mask = mouse::Get(device.key).rateMask;
        for (int i = 0, n = 0; i < 7; i++)
            if ((mask & (1u << i)) && n++ == value) {
                mouse::RequestChange(device.key, setting, i);
                return;
            }
        return;
    }
    mouse::RequestChange(device.key, setting, value);
}

}  // namespace

void Opened(const DeviceStatus& device) {
    if (device.kind == DeviceKind::Mouse) {
        g_tab = 0;
        g_side = 0;
        mouse::RequestRead(device.key);
    }
}

std::vector<flyout::Control> Build(const DeviceStatus& device, const std::wstring& displayName) {
    std::vector<Control> out;
    if (device.kind == DeviceKind::Headset) Headset(out, displayName);
    if (device.kind == DeviceKind::Mouse) Mouse(out, device);
    out.push_back(Make(Kind::Action, kHistory, T(L"Battery history"), kGlyphHistory));
    return out;
}

bool Apply(const DeviceStatus& device, const std::wstring& displayName, int id, float value, bool preview) {
    if (device.kind == DeviceKind::Headset) {
        std::wstring model = audio::ModelToken(displayName);
        switch (id) {
            case kMicMute: audio::SetMuted(model, true, value != 0); return true;
            case kSpeakerMute: audio::SetMuted(model, false, value != 0); return true;
            case kMicLevel: audio::SetVolume(model, true, value / 100.f); return !preview;
            case kSpeakerVolume: audio::SetVolume(model, false, value / 100.f); return !preview;
        }
    }
    if (device.kind == DeviceKind::Mouse) {
        if (preview) return false;  // written to the mouse once, when the slider is let go
        if (id == kMouseTab || id == kMouseSide) {
            (id == kMouseTab ? g_tab : g_side) = value != 0;
            return true;
        }
        if (id == kDpiPreset) {
            int i = (int)std::lround(value);
            if (i >= 0 && i < 4) mouse::RequestChange(device.key, mouse::Setting::Dpi, kPresets[i]);
            return true;
        }
        if (id >= kMouseSetting && id <= kMouseSetting + (int)mouse::Setting::Surface) {
            ApplyMouse(device, id, (int)std::lround(value));
            return true;
        }
    }
    return false;
}

}  // namespace controls
