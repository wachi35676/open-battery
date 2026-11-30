#pragma once
// The Windows audio endpoints of a headset (its speakers and microphone), found by the model name. Everything
// goes through Core Audio, the same controls as Windows' Sound settings, so muting the microphone silences it
// for every app, and nothing is sent to the headset's receiver itself.
#include <string>

namespace audio {

struct Endpoint {
    bool found = false;
    bool muted = false;
    float volume = 0;   // 0..1, the Windows volume slider
    bool isDefault = false;
    std::wstring name;  // "Microphone (G435 Wireless Gaming Headset)"
};

struct Headset {
    Endpoint speakers, microphone;
    bool any() const { return speakers.found || microphone.found; }
};

// `model` is matched against the endpoint names ("G435"). ModelToken() takes it from a device name.
Headset Find(const std::wstring& model);
std::wstring ModelToken(const std::wstring& deviceName);

bool SetMuted(const std::wstring& model, bool microphone, bool muted);
bool SetVolume(const std::wstring& model, bool microphone, float volume);

}  // namespace audio
