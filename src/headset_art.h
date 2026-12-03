#pragma once
// The pictures of a headset's controls (Razer BlackShark V3 and alike): everything the stock Track, Level
// and Stepper cannot say. Each setting is drawn as what it does rather than as one more slider.
//
//   Game / chat mix   a balance: a lane with a notch in the middle, Game at one end and Chat at the other.
//                     The fill grows from the middle towards the favoured side, whose icon lights up.
//   Sidetone          fifteen bars rising like a volume ramp, with Off as its own tile.
//   Equalizer         ten vertical faders on a dB grid with the curve drawn through them, always shown.
//   Choice tiles      the wheel's job (a small picture per job), what a Bluetooth call does to the game
//                     sound (two level bars), and the wireless mode (reach against speed).
//   Switch row        a label and a Windows toggle switch.
//
// Layout, in DIPs, for a panel whose content is 328 wide (360 less 16 each side). Every tab is kTabHeight
// tall once each block but the last is followed by kGap (the stock Level pill carries 8, a Track 12):
//
//   Sound     Level 64, mix 56 + 12, equalizer 156                                    = 288
//   Mic       Level 64, sidetone 56 + 12, equalizer 156                               = 288
//   Headset   wheel 86 + 12, Track 68, Track 68, switch 36                            = 270, + 18 space
//   Wireless  mode (tall) 118 + 12, Bluetooth call (tall) 118 + 12                    = 260, + 28 space
//
// Nothing here keeps state, reads the pointer or animates: the caller passes the value to show (the dragged
// one while dragging) and what the pointer is over, and fades a disabled block with paint.alpha.
#include <string>
#include <vector>
#include "fluent.h"

namespace headset_art {

constexpr float kGap = 12;
constexpr float kMixHeight = 56, kSidetoneHeight = 56;
constexpr float kEqHeight = 156;                                // heading 22 + the faders' card 134
constexpr float kChoiceHeight = 86, kChoiceTallHeight = 118;    // heading 22 + tiles 64 or 96
constexpr float kSwitchHeight = 36;
constexpr float kTabHeight = 288;

constexpr int kNone = -1;   // the pointer is over nothing
constexpr int kOff = 0;     // sidetone
constexpr int kReset = -2;  // equalizer: its Reset button
constexpr int kMixMax = 20, kMixCentre = 10;
constexpr int kSidetoneMax = 15;
constexpr int kBands = 10, kBandMin = -6, kBandMax = 6;

// ---- game / chat mix ---------------------------------------------------------------------------
// `r` is kMixHeight tall. value 0 = all game (left end), kMixCentre = both in full, kMixMax = all chat.
// The heading's right side reads `balanced` at the centre, else "<game> +3" or "<chat> +7".
void DrawMix(fluent::Painter& p, const fluent::Palette& c, bool light, D2D1_RECT_F r, const std::wstring& label,
             const std::wstring& game, const std::wstring& chat, const std::wstring& balanced, int value, int hover = kNone,
             bool dragging = false);
// The value under a point. clamp = false: 0..kMixMax over the drag area, kNone elsewhere. clamp = true
// (dragging): always 0..kMixMax, the step nearest to x.
int MixAt(D2D1_RECT_F r, float x, float y, bool clamp = false);
// The lane (step 0 on its left end, kMixMax on its right end) and the drag area: the lane and 10 more on
// each side, so the panel's slider rule (x across the drag rectangle less 10 each side, min 0, max 20,
// step 1) gives the same value as MixAt.
D2D1_RECT_F MixLaneRect(D2D1_RECT_F r);
D2D1_RECT_F MixTrackRect(D2D1_RECT_F r);

// ---- sidetone ----------------------------------------------------------------------------------
// `r` is kSidetoneHeight tall. value 0 = off, 1..kSidetoneMax. Same rules as mouse_art's rapid trigger:
// SidetoneAt gives 1..max over the ramp, kOff over the Off tile, kNone elsewhere; with clamp it is always
// 1..max. A drag never lands on Off.
void DrawSidetone(fluent::Painter& p, const fluent::Palette& c, bool light, D2D1_RECT_F r, const std::wstring& label,
                  const std::wstring& off, int value, int hover = kNone, bool dragging = false);
int SidetoneAt(D2D1_RECT_F r, float x, float y, bool clamp = false);
D2D1_RECT_F SidetoneTrackRect(D2D1_RECT_F r);  // 15 equal cells
D2D1_RECT_F SidetoneOffRect(D2D1_RECT_F r);

// ---- equalizer ---------------------------------------------------------------------------------
// Ten faders shown in place, under a heading with Reset at its right. `r` is kEqHeight tall as laid out
// above, but everything hangs off `r`: a taller rectangle gives longer faders (120 is the least that reads).
// bands: kBands values, kBandMin..kBandMax. freqs: kBands labels, or null for 31 63 125 250 500 1k 2k 4k
// 8k 16k. hover: a band 0..9, kReset or kNone. dragBand: the band being dragged, or kNone.
// `reset` is the button's word (it means flat: every band 0); it gives way to the arrow alone when it does
// not fit. canReset = false greys it out (already flat). enabled = false (changes are refused) fades the
// whole block itself, so do not fade it with paint.alpha as well.
void DrawEq(fluent::Painter& p, const fluent::Palette& c, bool light, D2D1_RECT_F r, const std::wstring& label,
            const std::wstring& reset, const int* bands, const wchar_t* const* freqs = nullptr, int hover = kNone,
            int dragBand = kNone, bool pressed = false, bool canReset = true, bool enabled = true);
int EqAt(D2D1_RECT_F r, float x, float y);        // band 0..9, kReset, kNone
int EqBandValueAt(D2D1_RECT_F r, float y);        // the dB at a height, always kBandMin..kBandMax
D2D1_RECT_F EqBandRect(D2D1_RECT_F r, int band);  // a fader's whole column: press anywhere in it to set and drag
D2D1_RECT_F EqResetRect(D2D1_RECT_F r);

// ---- choice tiles ------------------------------------------------------------------------------
// A heading and a row of equal tiles in `r` (kChoiceHeight or kChoiceTallHeight tall), one chosen.
//   Wheel          4 options, in this order: game / chat mix, sidetone, footstep boost, Bluetooth volume.
//   BluetoothCall  3 options, in this order: combine both, lower the game, mute the game.
//   Wireless       2 options, in this order: range, low latency. `details` adds a second line to each.
enum class Choice { Wheel, BluetoothCall, Wireless };
void DrawChoice(fluent::Painter& p, const fluent::Palette& c, bool light, Choice kind, D2D1_RECT_F r, const std::wstring& label,
                const std::vector<std::wstring>& options, int selected, int hover = kNone, bool pressed = false,
                const std::vector<std::wstring>& details = {});
int ChoiceAt(D2D1_RECT_F r, int count, float x, float y);  // tile index or kNone
D2D1_RECT_F ChoiceRect(D2D1_RECT_F r, int count, int i);

// ---- switch row --------------------------------------------------------------------------------
// `r` is kSwitchHeight tall; the whole row is the hit area. `state` is the word beside the switch (On / Off).
void DrawSwitch(fluent::Painter& p, const fluent::Palette& c, bool light, D2D1_RECT_F r, const std::wstring& label,
                const std::wstring& state, bool on, bool hover = false, bool pressed = false);

}  // namespace headset_art
