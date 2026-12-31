// Charging estimate for voltage-based headsets (src/drivers/headset_charge_estimate.h).
#include "../src/drivers/headset_charge_estimate.h"

#include <cassert>
#include <cstdio>

using namespace headset_charge_estimate;

int main() {
    // Curve: 0 -> 80 % in 120 min, 80 -> 100 % in 60 min.
    assert(Advance(0, 0) == 0);
    assert(Advance(0, 60) == 40);
    assert(Advance(0, 120) == 80);
    assert(Advance(80, 30) == 90);
    assert(Advance(0, 180) == 100);
    assert(Advance(19, 600) == 100);  // never above 100
    assert(Advance(50, -5) == 50);    // clock going backwards does not lower it

    // The G733 case: 19 % unplugged, then on the cable (voltage table would say 85 %).
    State s;
    const int64_t t0 = 1'000'000;
    assert(Update(s, false, 19, -1, t0) == 19);
    assert(Update(s, true, 85, 30, t0 + 60) == 19);              // starts from the unplugged reading
    assert(Update(s, true, 86, 30, t0 + 60 + 30 * 60) == 39);    // +30 min: 19 + 20
    assert(Update(s, true, 90, 30, t0 + 60 + 90 * 60) == 79);    // +90 min: 19 + 60
    assert(Update(s, true, 95, 30, t0 + 60 + 120 * 60) == 89);   // into the slow phase
    // A "not charging" blip (or the first minutes off the cable) reads high from the lifted voltage:
    // show the level the session reached, and do not remember the reading.
    assert(Update(s, false, 97, -1, t0 + 60 + 125 * 60) == 89);
    assert(s.startPct == 19 && s.lastPct == 19);
    // ... and if it was a blip, charging resumes the same session.
    assert(Update(s, true, 95, 30, t0 + 60 + 126 * 60) == 91);
    // A lower voltage reading while settling is shown as is.
    assert(Update(s, false, 70, -1, t0 + 60 + 130 * 60) == 70);
    // Off the cable for 10 min: the real reading wins again and ends the session.
    assert(Update(s, false, 90, -1, t0 + 60 + 137 * 60) == 90);
    assert(s.startPct == -1 && s.lastPct == 90);

    // The case seen on a real G733: on the cable from 18 %, one poll says "not charging" at 87 %
    // (voltage still lifted), the next says charging again. The session must stay at 18 %.
    State b;
    Update(b, false, 18, -1, t0);
    assert(Update(b, true, 85, 30, t0 + 30) == 18);
    assert(Update(b, true, 86, 30, t0 + 30 + 19 * 60) == 30);    // polls every minute meanwhile
    assert(Update(b, false, 87, -1, t0 + 30 + 20 * 60) == 30);   // level reached at the last charging poll
    assert(b.lastPct == 18);
    assert(Update(b, true, 86, 30, t0 + 30 + 21 * 60) == 32);

    // A restart (or a missed poll) within 75 min resumes the session instead of restarting it.
    State r;
    assert(Update(r, false, 40, -1, t0) == 40);
    assert(Update(r, true, 88, 30, t0 + 10) == 40);
    assert(Update(r, true, 88, 30, t0 + 10 + 10 * 60) == 46);    // 10 min later
    assert(Update(r, true, 88, 30, t0 + 10 + 20 * 60) == 53);    // 10 min gap: still the same session

    // No unplugged reading (app started with the headset already charging): the fallback starts it.
    State f;
    assert(Update(f, true, 85, 28, t0) == 28);
    assert(Update(f, true, 85, 28, t0 + 30 * 60) == 48);
    // ... and without any fallback the level stays unknown.
    State u;
    assert(Update(u, true, 85, -1, t0) == -1);

    // An unplugged reading older than a day is not trusted.
    State o;
    Update(o, false, 70, -1, t0);
    assert(Update(o, true, 85, 25, t0 + 2 * 24 * 3600) == 25);

    // A session that stopped being seen long ago (headset unplugged while the app was closed and
    // plugged back later) starts over from the last unplugged reading.
    State g;
    Update(g, false, 30, -1, t0);
    Update(g, true, 85, -1, t0 + 60);
    assert(Update(g, true, 85, -1, t0 + 60 + 2 * 3600) == 30);

    // Learning the speed, from the real G733 session: 18 % unplugged, 11 min on the cable while in
    // use, 21 % right after unplugging and 19 % ten minutes later.
    State L;
    Update(L, false, 18, -1, t0);
    for (int m = 0; m <= 11; m++) Update(L, true, 85, 30, t0 + m * 60);
    assert(Update(L, false, 21, -1, t0 + 12 * 60) == 21);         // settling: lower of 25 and 21
    assert(L.rateMilli == kDefaultRateMilli);                      // not learned while settling
    assert(Update(L, false, 19, -1, t0 + 22 * 60) == 19);         // trusted reading
    // Curve predicted +7 (18 -> 25), real +1: observed 0.14, speed moves halfway: 0.571.
    assert(L.rateMilli == 571);
    // The next session from 19 % advances at that speed: 60 min count as ~34 min.
    for (int m = 0; m <= 60; m++) Update(L, true, 85, 30, t0 + 3600 + m * 60);
    assert(Update(L, true, 85, 30, t0 + 3600 + 60 * 60) == 41);
    // A loss while charging clamps the observation at 0.1 (never stops the estimate entirely).
    State N;
    Update(N, false, 18, -1, t0);
    for (int m = 0; m <= 15; m++) Update(N, true, 85, 30, t0 + m * 60);
    Update(N, false, 15, -1, t0 + 26 * 60);
    assert(N.rateMilli == 550);
    // Too short a session, or a reading long after unplugging, teaches nothing.
    State S;
    Update(S, false, 50, -1, t0);
    for (int m = 0; m <= 5; m++) Update(S, true, 85, 30, t0 + m * 60);
    Update(S, false, 50, -1, t0 + 16 * 60);
    assert(S.rateMilli == kDefaultRateMilli);
    State W;
    Update(W, false, 50, -1, t0);
    for (int m = 0; m <= 30; m++) Update(W, true, 85, 30, t0 + m * 60);
    Update(W, false, 40, -1, t0 + 30 * 60 + 45 * 60);
    assert(W.rateMilli == kDefaultRateMilli);

    std::puts("headset_charge_estimate_test: ok");
    return 0;
}
