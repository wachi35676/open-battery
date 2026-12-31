// Battery estimate for headsets whose level is derived from the battery voltage (HID++ ADC, e.g.
// Logitech G733). While the cable is in, the charger lifts the measured voltage far above the
// cell's resting voltage (a G733 at 19% reads ~3.65 V unplugged but ~3.99 V, "85%", on the cable),
// so the voltage says nothing about the real level. Instead, a charging session starts from the
// last reading taken off the cable and advances along a typical Li-ion charge curve.
//
// Charge curve (G733: about 3 h from empty to full according to third-party measurements; the
// headset limits its own charging current, so a stronger USB charger does not shorten it):
//   0 -> 80 %  constant-current phase, linear over 120 min
//  80 -> 100 % constant-voltage phase, linear over the last 60 min
// Real charging is often slower: a headset used while it charges (audio, RGB lighting) spends part
// of the current (a G733 in use gained ~1-2 % in 11 min instead of 7 %). So each device learns its
// own speed: when a session ends, the first trusted reading off the cable is compared with what
// the curve predicted, and the speed factor moves halfway towards the observed one.
// Pure logic, no Windows calls: unit tested in tests/headset_charge_estimate_test.cpp.
#pragma once

#include <algorithm>
#include <cmath>
#include <cstdint>

namespace headset_charge_estimate {

constexpr double kFastMinutes = 120.0;  // 0 -> 80 %
constexpr double kSlowMinutes = 60.0;   // 80 -> 100 %
// A session survives a gap between charging readings this long: an app restart, a reboot, or the
// longest "Check battery every" choice (1 h). A longer gap starts a new session.
constexpr int64_t kResumeGapSec = 75 * 60;
constexpr int64_t kStaleReadingSec = 24 * 60 * 60;    // an older unplugged reading is not trusted
// After the cable comes out the cell voltage stays lifted for several minutes, and the G733 also
// reports "not charging" for a single poll now and then while it is still on the cable. A
// reading this soon after the last charging one is neither shown as is nor remembered.
constexpr int64_t kSettleSec = 10 * 60;
// Learning the speed: only from sessions of at least 10 min whose curve gain is at least 3 points,
// with the trusted reading taken within 30 min of unplugging (later ones include too much use).
constexpr double kMinLearnMinutes = 10.0;
constexpr int kMinLearnGain = 3;
constexpr int64_t kLearnWindowSec = 30 * 60;
constexpr int kMinRateMilli = 100, kMaxRateMilli = 1500, kDefaultRateMilli = 1000;

// Minutes into a full 0 -> 100 % charge at which the battery holds `pct`.
inline double MinutesAt(double pct) {
    pct = std::clamp(pct, 0.0, 100.0);
    return pct <= 80.0 ? pct * kFastMinutes / 80.0 : kFastMinutes + (pct - 80.0) * kSlowMinutes / 20.0;
}

// Level reached after charging `minutes` from `startPct` at the nominal speed.
inline int Advance(int startPct, double minutes) {
    double t = MinutesAt(startPct) + std::max(0.0, minutes);
    double pct = t <= kFastMinutes ? t * 80.0 / kFastMinutes : 80.0 + (t - kFastMinutes) * 20.0 / kSlowMinutes;
    return (int)std::min(100.0, pct);
}

// Stored as raw bytes (registry), so no padding: the 64-bit fields come first. The first 32 bytes
// are the layout of the first version (no speed), which LoadCompatible still accepts.
struct State {
    int64_t lastPctAt = 0;      // when lastPct was read (seconds, wall clock)
    int64_t startAt = 0;        // when the charging session started
    int64_t seenChargingAt = 0; // last poll that saw it charging
    int32_t lastPct = -1;       // last level read off the cable
    int32_t startPct = -1;      // charging session: level it started from (-1 = no session)
    int32_t rateMilli = kDefaultRateMilli;  // learned charging speed, 1000 = the nominal curve
    int32_t reserved = 0;
};
static_assert(sizeof(State) == 40, "State is persisted as raw bytes");
constexpr unsigned kV1Size = 32;

inline int Rate(const State& s) { return std::clamp<int>(s.rateMilli, kMinRateMilli, kMaxRateMilli); }

// Level of the current session after `minutes` of charging, at the learned speed.
inline int SessionLevel(const State& s, double minutes) { return Advance(s.startPct, minutes * Rate(s) / 1000.0); }

// Compares a trusted reading after unplugging with the nominal curve and updates the speed.
inline void Learn(State& s, int measuredPct, int64_t now) {
    if (s.startPct < 0 || measuredPct < 0 || now < s.seenChargingAt || now - s.seenChargingAt > kLearnWindowSec) return;
    double minutes = (double)(s.seenChargingAt - s.startAt) / 60.0;
    int nominalGain = Advance(s.startPct, minutes) - s.startPct;
    if (minutes < kMinLearnMinutes || nominalGain < kMinLearnGain) return;
    double observed = (double)(measuredPct - s.startPct) / nominalGain;
    double rate = (Rate(s) / 1000.0 + std::clamp(observed, kMinRateMilli / 1000.0, kMaxRateMilli / 1000.0)) / 2.0;
    s.rateMilli = (int32_t)std::lround(rate * 1000.0);
}

// Feeds one reading and returns the level to show. `measuredPct` is the voltage-based level;
// `fallbackPct` is used to start a session when no recent unplugged reading exists.
inline int Update(State& s, bool charging, int measuredPct, int fallbackPct, int64_t now) {
    if (!charging) {
        bool settling = s.startPct >= 0 && now >= s.seenChargingAt && now - s.seenChargingAt < kSettleSec;
        if (settling) {
            // Keep the session (a blip resumes it) and show the level it had reached, or the
            // voltage reading if that is already lower.
            int reached = SessionLevel(s, (double)(s.seenChargingAt - s.startAt) / 60.0);
            return measuredPct >= 0 ? std::min(reached, measuredPct) : reached;
        }
        Learn(s, measuredPct, now);
        if (measuredPct >= 0) {
            s.lastPct = measuredPct;
            s.lastPctAt = now;
        }
        s.startPct = -1;
        return measuredPct;
    }
    bool resume = s.startPct >= 0 && now >= s.seenChargingAt && now - s.seenChargingAt <= kResumeGapSec;
    if (!resume) {
        bool recent = s.lastPct >= 0 && now >= s.lastPctAt && now - s.lastPctAt <= kStaleReadingSec;
        s.startPct = recent ? s.lastPct : fallbackPct;
        s.startAt = now;
        if (s.startPct < 0) return -1;
    }
    s.seenChargingAt = now;
    return SessionLevel(s, (double)(now - s.startAt) / 60.0);
}

}  // namespace headset_charge_estimate
