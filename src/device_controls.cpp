#include "device_controls.h"

#include <algorithm>
#include <cmath>
#include "audio_control.h"
#include "headset_settings.h"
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
// Headset (BlackShark V3): tabs, settings, and the two equalizers (their faders are id + band).
constexpr int kHsTab = 40, kHsMix = 41, kHsSidetone = 42, kHsWheel = 47, kHsLight = 48, kHsPower = 49, kHsPrompt = 50,
              kHsWireless = 51, kHsCall = 52, kHsEqReset = 53, kHsMicReset = 54, kHsEqBands = 60, kHsMicBands = 70;
int g_htab = 0;   // 0 sound, 1 mic, 2 headset, 3 wireless
constexpr int kPowerOff[] = { 0, 15, 30, 45, 60 };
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

void Levels(std::vector<Control>& out, const audio::Headset& h, bool mic, bool speakers) {
    if (mic && h.microphone.found)
        out.push_back(Level(kMicLevel, kMicMute, T(L"Microphone"), h.microphone, kGlyphMic, kGlyphMicOff));
    if (speakers && h.speakers.found)
        out.push_back(Level(kSpeakerVolume, kSpeakerMute, T(L"Headphones"), h.speakers, kGlyphSpeaker, kGlyphMute));
}

Control Options(Kind kind, int id, const std::wstring& label, std::vector<std::wstring> options, int selected);

// An equalizer drawn in place: Reset (flat) is offered unless every band is already 0.
Control Equalizer(int id, int reset, const std::wstring& label, const int* bands) {
    Control c = Make(Kind::HeadsetEq, id, label);
    c.text = T(L"Reset");
    c.bands.push_back(std::vector<int>(bands, bands + headset::kBands));
    c.other = std::any_of(bands, bands + headset::kBands, [](int b) { return b != 0; }) ? reset : 0;
    return c;
}

// The BlackShark V3's own settings, in four tabs; Windows' levels for the headphones and the microphone.
void Razer(std::vector<Control>& out, const DeviceStatus& device, const audio::Headset& h) {
    using Status = headset::State::Status;
    headset::State st = headset::Get(device.key);
    bool read = st.gameChat >= 0;
    if (st.status == Status::Unknown) out.push_back(Note(T(L"Reading the headset...")));
    if (st.status == Status::Unreachable) out.push_back(Note(T(L"The headset is off or out of range.")));
    if (!read) {
        Levels(out, h, true, true);
        return;
    }
    if (st.status == Status::SynapseRunning)
        out.push_back(Note(T(L"Close Synapse to change these: it controls the headset while it runs.")));
    if (st.writeFailed) out.push_back(Note(T(L"The last change was not saved. The headset kept its setting.")));
    bool can = st.status == Status::Ready;

    out.push_back(Options(Kind::Tabs, kHsTab, L"", { T(L"Sound"), T(L"Mic"), T(L"Headset"), T(L"Wireless") }, g_htab));
    size_t first = out.size();
    switch (g_htab) {
        case 0: {
            Levels(out, h, false, true);
            first = out.size();
            Control mix = Make(Kind::HeadsetMix, kHsMix, T(L"Game / chat mix"));
            mix.options = { T(L"Game"), T(L"Chat"), T(L"Balanced") };
            mix.value = (float)st.gameChat;
            mix.min = 0;
            mix.max = 20;
            mix.step = 1;
            out.push_back(mix);
            if (st.activeEq >= 0) out.push_back(Equalizer(kHsEqBands, kHsEqReset, T(L"Equalizer"), st.eq[st.activeEq].bands));
            break;
        }
        case 1: {
            Levels(out, h, true, false);
            first = out.size();
            Control side = Make(Kind::HeadsetSidetone, kHsSidetone, T(L"Sidetone (hear yourself)"));
            side.text = T(L"Off");
            side.value = (float)st.sidetone;
            side.min = 1;
            side.max = 15;
            out.push_back(side);
            out.push_back(Equalizer(kHsMicBands, kHsMicReset, T(L"Microphone equalizer"), st.micBands));
            break;
        }
        case 2: {
            Control wheel = Options(Kind::HeadsetChoice, kHsWheel, T(L"The wheel changes"),
                                    { T(L"Game / chat"), T(L"Sidetone"), T(L"Footsteps"), T(L"Bluetooth") }, st.wheel <= 3 ? st.wheel : -1);
            wheel.art = 0;
            out.push_back(wheel);
            out.push_back(Options(Kind::Track, kHsLight, T(L"Dongle light shows"), { T(L"Connection"), T(L"Battery"), T(L"Low battery") }, st.light));
            int power = -1;
            for (int i = 0; i < 5; i++)
                if (kPowerOff[i] == st.powerOff) power = i;
            out.push_back(Options(Kind::Track, kHsPower, T(L"Turn off when idle (minutes)"), { T(L"Never"), L"15", L"30", L"45", L"60" }, power));
            Control prompt = Make(Kind::Switch, kHsPrompt, T(L"Say when the mic is muted"));
            prompt.on = st.mutePrompt == 1;
            prompt.text = prompt.on ? T(L"On") : T(L"Off");
            out.push_back(prompt);
            out.push_back(Space(18));
            break;
        }
        default: {
            Control mode = Options(Kind::HeadsetChoice, kHsWireless, T(L"Wireless mode"), { T(L"Range"), T(L"Low latency") }, st.lowLatency);
            mode.art = 2;
            mode.details = { T(L"Reaches further"), T(L"Fastest sound") };
            out.push_back(mode);
            Control call = Options(Kind::HeadsetChoice, kHsCall, T(L"During a Bluetooth call"),
                                   { T(L"Hear both"), T(L"Lower game"), T(L"Mute game") }, st.callMix);
            call.art = 1;
            out.push_back(call);
            out.push_back(Space(28));
            break;
        }
    }
    // Shown but not changeable while the headset cannot take a change.
    if (!can)
        for (size_t i = first; i < out.size(); i++) out[i].enabled = false;
}

void Headset(std::vector<Control>& out, const DeviceStatus& device, const std::wstring& name) {
    audio::Headset h = audio::Find(audio::ModelToken(name));
    if (headset::Supported(device.key)) {
        Razer(out, device, h);
        return;
    }
    if (!h.any()) {
        out.push_back(Note(T(L"Windows has no sound device for this headset right now.")));
        return;
    }
    Levels(out, h, true, true);
}

void ApplyHeadset(const DeviceStatus& device, int id, int value) {
    using S = headset::Setting;
    const std::wstring& key = device.key;
    headset::State st = headset::Get(key);
    switch (id) {
        case kHsMix: headset::RequestChange(key, S::GameChat, value); break;
        case kHsSidetone: headset::RequestChange(key, S::Sidetone, value); break;
        case kHsWheel: headset::RequestChange(key, S::Wheel, value); break;
        case kHsLight: headset::RequestChange(key, S::Light, value); break;
        case kHsPower: if (value >= 0 && value < 5) headset::RequestChange(key, S::PowerOff, kPowerOff[value]); break;
        case kHsPrompt: headset::RequestChange(key, S::MutePrompt, value); break;
        case kHsWireless: headset::RequestChange(key, S::LowLatency, value); break;
        case kHsCall: headset::RequestChange(key, S::CallMix, value); break;
        case kHsEqReset: headset::RequestChange(key, S::EqReset, 0); break;
        case kHsMicReset: headset::RequestChange(key, S::MicReset, 0); break;
        default:
            if (id >= kHsEqBands && id < kHsEqBands + headset::kBands) headset::RequestChange(key, S::EqBand, value, id - kHsEqBands);
            if (id >= kHsMicBands && id < kHsMicBands + headset::kBands) headset::RequestChange(key, S::MicBand, value, id - kHsMicBands);
            break;
    }
}

int Id(mouse::Setting s) { return kMouseSetting + (int)s; }

Control Options(Kind kind, int id, const std::wstring& label, std::vector<std::wstring> options, int selected) {
    Control c = Make(kind, id, label);
    c.options = std::move(options);
    c.selected = selected;
    return c;
}

// One picture-dial of a button. `art`: 0 actuation point (1..max), 1 rapid trigger, 2 haptics (0 is off).
Control Dial(int id, int art, const std::wstring& label, int value, int max, const std::wstring& off) {
    Control c = Make(Kind::MouseDial, id, label);
    c.art = art;
    c.text = off;
    c.value = (float)value;
    c.min = 1;
    c.max = (float)max;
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
        Control sides = Options(Kind::MouseSides, kMouseSide, L"", { T(L"Left click"), T(L"Right click") }, g_side);
        sides.text = off;
        const mouse::Click* both[2] = { &m.left, &m.right };
        for (int i = 0; i < 2; i++) {
            sides.clicks[i][0] = both[i]->actuation;
            sides.clicks[i][1] = both[i]->rapidOn ? both[i]->rapidLevel : 0;
            sides.clicks[i][2] = both[i]->haptics;
        }
        out.push_back(sides);
        const mouse::Click& c = *both[g_side];
        out.push_back(Dial(Id(g_side ? Setting::RightActuation : Setting::LeftActuation), 0, T(L"Actuation point"), c.actuation, 10, off));
        out.push_back(Dial(Id(g_side ? Setting::RightRapid : Setting::LeftRapid), 1, T(L"Rapid trigger"), c.rapidOn ? c.rapidLevel : 0, 5, off));
        out.push_back(Dial(Id(g_side ? Setting::RightHaptics : Setting::LeftHaptics), 2, T(L"Click haptics"), c.haptics, 5, off));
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
    if (device.kind == DeviceKind::Headset) {
        g_htab = 0;
        headset::RequestRead(device.key);
    }
}

std::vector<flyout::Control> Build(const DeviceStatus& device, const std::wstring& displayName) {
    std::vector<Control> out;
    if (device.kind == DeviceKind::Headset) Headset(out, device, displayName);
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
            case kHsTab: g_htab = (int)std::lround(value); return true;
        }
        if (headset::Supported(device.key) && id >= kHsMix) {
            if (preview) return false;  // written to the headset once, when the slider is let go
            ApplyHeadset(device, id, (int)std::lround(value));
            return true;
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
