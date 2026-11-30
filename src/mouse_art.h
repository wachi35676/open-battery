#pragma once
// The pictures of a mouse's "Clicks" tab (analog main buttons): which button is edited, and its three
// settings, each drawn as what it physically does rather than as one more slider.
//
//   Actuation point  an arrow pressing down onto a line: the lower the line, the further the press before the click.
//   Rapid trigger    an arrow coming back up off a line: the shorter it is, the sooner the button can click again.
//   Click haptics    a dot with rings spreading under it: more rings = a stronger buzz.
//
// The headings and the button tiles carry the same three ideas as small marks: a button cap seen from the
// side with a down arrow, the cap with an up arrow, and an arrow landing on a dot that sends out rings.
//
// Layout, in DIPs, for a panel whose content is 328 wide. Stack the blocks with kGap after each one:
//
//   selector    kSelectorHeight (64) + kGap (12)
//   actuation   kControlHeight  (56) + kGap
//   rapid       kControlHeight  (56) + kGap
//   haptics     kControlHeight  (56) + kGap          total kTotalHeight = 280
//
// Nothing here keeps state, reads the pointer or animates: the caller passes the value to show (the dragged
// one while dragging) and what the pointer is over, and fades a disabled tab with paint.alpha.
#include <string>
#include "fluent.h"

namespace mouse_art {

constexpr float kSelectorHeight = 64, kControlHeight = 56, kGap = 12;
constexpr float kTotalHeight = kSelectorHeight + kGap + 3 * (kControlHeight + kGap);  // 280

constexpr int kNone = -1;  // "no value": the pointer is over nothing
constexpr int kOff = 0;    // rapid trigger and haptics
constexpr int kActuationMax = 10, kRapidMax = 5, kHapticsMax = 5;

// One button's settings: actuation 1..10, rapid trigger 0 (off) or 1..5, haptics 0 (off) or 1..5.
struct Click {
    int actuation = 1, rapid = 0, haptics = 0;
};

// ---- which button ------------------------------------------------------------------------------
// Two tiles in `r` (kSelectorHeight tall), each with the button's name and its three values at a glance,
// marked with the same small pictures as the headings below. `off` is the word for 0 (a dash is drawn
// instead when the word is too long to sit beside a picture). hover: the tile under the pointer (0, 1 or kNone); pressed: the mouse
// button is down on it.
void DrawSelector(fluent::Painter& p, const fluent::Palette& c, bool light, D2D1_RECT_F r, const std::wstring& leftLabel,
                  const std::wstring& rightLabel, const std::wstring& off, const Click& left, const Click& right, int selected,
                  int hover = kNone, bool pressed = false);
// The tile at a point: 0 left, 1 right, kNone.
int SelectorAt(D2D1_RECT_F r, float x, float y);

// ---- the three settings ------------------------------------------------------------------------
// Each draws a heading (picture, label, value) and its row of positions into `r` (kControlHeight tall).
// value: what to show as chosen. hover: the value under the pointer from the matching ...At(), or kNone.
// dragging: the pointer is held down on this control.
void DrawActuation(fluent::Painter& p, const fluent::Palette& c, bool light, D2D1_RECT_F r, const std::wstring& label, int value,
                   int hover = kNone, bool dragging = false);
void DrawRapid(fluent::Painter& p, const fluent::Palette& c, bool light, D2D1_RECT_F r, const std::wstring& label,
               const std::wstring& off, int value, int hover = kNone, bool dragging = false);
void DrawHaptics(fluent::Painter& p, const fluent::Palette& c, bool light, D2D1_RECT_F r, const std::wstring& label,
                 const std::wstring& off, int value, int hover = kNone, bool dragging = false);

// The value under a point, for the same `r` as the draw call.
//   clamp = false (hover, and the press that may start a drag): 1..max over a position, kOff over the Off
//           tile (rapid, haptics), kNone anywhere else, the heading included.
//   clamp = true (while dragging): always 1..max, the position nearest to x, however far the pointer strays.
//           A drag never lands on Off: Off is its own tile and is chosen by a click.
int ActuationAt(D2D1_RECT_F r, float x, float y, bool clamp = false);
int RapidAt(D2D1_RECT_F r, float x, float y, bool clamp = false);
int HapticsAt(D2D1_RECT_F r, float x, float y, bool clamp = false);

// For a caller that keeps its own list of hit rectangles: the row of positions (the drag area) and the
// Off tile (empty for Actuation) inside a control's `r`. The ...At() functions use the same rectangles.
enum class Control { Actuation, Rapid, Haptics };
D2D1_RECT_F TrackRect(Control k, D2D1_RECT_F r);
D2D1_RECT_F OffRect(Control k, D2D1_RECT_F r);

}  // namespace mouse_art
