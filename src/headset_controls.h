#pragma once
// The settings a Razer BlackShark V3 keeps on the headset itself, read and changed through its HyperSpeed
// dongle (1532:057A): game/chat mix, sidetone, the speaker EQ presets and their bands, the mic EQ, auto
// power-off, wireless mode, Bluetooth call mix, the wheel's function, the dongle light and the mic-mute voice
// prompt. The headset is the only place they are stored; nothing here keeps its own copy of the user's values.
// THX Spatial and Synapse's sound and mic enhancements run on the PC inside Synapse and are not here.
//
// All device traffic runs on this module's own thread. The UI reads a cached State and asks for changes.
#include <windows.h>
#include <string>

namespace headset {

constexpr int kBands = 10;    // 31, 63, 125, 250, 500, 1k, 2k, 4k, 8k, 16k Hz
constexpr int kEqSlots = 9;
constexpr int kMaxDb = 6;     // each band is -6..+6 dB

struct Eq {
    bool enabled = false;     // in the headset's own preset rotation
    int cloudId = -1;         // which preset it is: 0 Default, 1 Game, 2 Music, 3 Movie, 10 Esports...
    int bands[kBands] = {};
};

struct State {
    enum class Status {
        Unknown,         // not read yet
        Ready,
        Unsupported,     // not a headset with these settings
        Unreachable,     // switched off, out of range or on Bluetooth only
        SynapseRunning,  // Synapse is in charge of the headset while it runs
    };
    Status status = Status::Unknown;
    bool writeFailed = false;  // the last change could not be saved; the headset keeps what it had
    int gameChat = -1;         // 0 all game .. 10 even .. 20 all chat
    int sidetone = -1;         // 0 off .. 15
    int micPreset = -1;        // 0 Default, 1 Mic boost, 2 Broadcast, 3 Conference
    int micBands[kBands] = {};
    bool headsetEq = true;     // false while THX Spatial had the headset's own EQ switched off
    int activeEq = -1;         // slot 0..8
    Eq eq[kEqSlots];
    int powerOff = -1;         // minutes, 0 = never
    int lowLatency = -1;       // 0 Range, 1 Ultra-low latency
    int callMix = -1;          // 0 combine, 1 lower 2.4 GHz audio, 2 mute 2.4 GHz audio
    int wheel = -1;            // 0 game/chat, 1 sidetone, 2 footstep boost, 3 Bluetooth volume, 47 nothing
    int light = -1;            // 0 connection, 1 battery level, 2 low battery warning
    int mutePrompt = -1;       // 0 off, 1 on
};

enum class Setting {
    GameChat, Sidetone, MicPreset, EqPreset, PowerOff, LowLatency, CallMix, Wheel, Light, MutePrompt,
    EqBand, MicBand,  // `band` says which; the value is in dB
    EqReset, MicReset,  // flat: every band 0 dB
};

// `notify` gets `message` whenever a cached state changed.
void Start(HWND notify, UINT message);
void Stop();

// `key` is the device's key from the Razer headset driver ("blackshark:057A").
bool Supported(const std::wstring& key);
State Get(const std::wstring& key);
void RequestRead(const std::wstring& key);
void RequestChange(const std::wstring& key, Setting setting, int value, int band = 0);

}  // namespace headset
