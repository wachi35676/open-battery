#include "device_controls.h"

#include <cmath>
#include "audio_control.h"
#include "i18n.h"

namespace controls {
namespace {

using Control = flyout::Control;
using Kind = flyout::Control::Kind;

constexpr int kMicMute = 10, kMicLevel = 11, kSpeakerMute = 12, kSpeakerVolume = 13;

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

Control Slider(int id, const std::wstring& label, float percent) {
    Control c = Make(Kind::Slider, id, label);
    c.value = std::round(percent * 100);
    c.min = 0;
    c.max = 100;
    c.step = 1;
    c.text = std::to_wstring((int)c.value) + L"%";
    return c;
}

Control Note(const std::wstring& text) {
    Control c = Make(Kind::Note, 0, L"");
    c.text = text;
    return c;
}

void Headset(std::vector<Control>& out, const std::wstring& name) {
    audio::Headset h = audio::Find(audio::ModelToken(name));
    if (!h.any()) {
        out.push_back(Note(T(L"Windows has no sound device for this headset right now.")));
        return;
    }
    if (h.microphone.found) {
        Control mute = Make(Kind::Toggle, kMicMute, T(L"Mute microphone"), h.microphone.muted ? kGlyphMicOff : kGlyphMic);
        mute.on = h.microphone.muted;
        out.push_back(mute);
        out.push_back(Slider(kMicLevel, T(L"Microphone level"), h.microphone.volume));
    }
    if (h.speakers.found) {
        Control mute = Make(Kind::Toggle, kSpeakerMute, T(L"Mute headphones"), h.speakers.muted ? kGlyphMute : kGlyphSpeaker);
        mute.on = h.speakers.muted;
        out.push_back(mute);
        out.push_back(Slider(kSpeakerVolume, T(L"Volume"), h.speakers.volume));
    }
}

}  // namespace

std::vector<flyout::Control> Build(const DeviceStatus& device, const std::wstring& displayName) {
    std::vector<Control> out;
    if (device.kind == DeviceKind::Headset) Headset(out, displayName);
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
    return false;
}

}  // namespace controls
