#pragma once
// The settings a Logitech HITS mouse (PRO X2 SUPERSTRIKE) keeps in its own onboard profile: per-button
// actuation point, rapid trigger and click haptics, DPI, polling rate, and the gaming surface mode. The mouse
// is the only place they are stored; nothing here keeps its own copy of the user's values. Changing one writes
// the profile on the mouse, so G HUB is not needed afterwards.
//
// All device traffic runs on this module's own thread. The UI reads a cached State and asks for changes.
#include <windows.h>
#include <string>

namespace mouse {

struct Click {
    int actuation = 0;        // 1..10
    int rapidLevel = 1;       // 1..5, kept while rapid trigger is off
    bool rapidOn = false;
    int haptics = 0;          // 0..5
};

struct State {
    enum class Status {
        Unknown,      // not read yet
        Ready,
        Unsupported,  // not a mouse with these settings
        Unreachable,  // asleep or switched off
        GhubRunning,  // G HUB is in charge of the mouse while it runs
        ReadOnly,     // the mouse runs a factory profile, which cannot be changed
    };
    Status status = Status::Unknown;
    bool writeFailed = false;  // the last change could not be saved; the mouse keeps what it had
    Click left, right;
    int dpi = 0;
    int rate = -1;             // index into 125, 250, 500, 1000, 2000, 4000, 8000 Hz
    unsigned rateMask = 0;     // which of those the mouse offers
    int surface = -1;          // 0 Auto, 1 On, 2 Off, -1 not offered
};

enum class Setting {
    LeftActuation, LeftRapid, LeftHaptics, RightActuation, RightRapid, RightHaptics,  // Rapid: 0 is off
    Dpi, Rate, Surface
};

// `notify` gets `message` whenever a cached state changed.
void Start(HWND notify, UINT message);
void Stop();

// `key` is the device's key from the Logitech driver ("logi:unit:XXXXXXXX").
State Get(const std::wstring& key);
void RequestRead(const std::wstring& key);
void RequestChange(const std::wstring& key, Setting setting, int value);

}  // namespace mouse
