#include "mouse_art.h"

#include <algorithm>
#include <cmath>

namespace mouse_art {
namespace {

using fluent::Painter;
using fluent::Palette;

constexpr float kPi = 3.14159265f;
constexpr float kHeadH = 18, kArtTop = 22;  // the heading line; where the row of positions starts
constexpr float kOffW = 56, kOffGap = 8;    // the Off tile at the right of rapid trigger and haptics
constexpr float kTileGap = 8;               // between the two button tiles
constexpr wchar_t kGlyphPower = 0xE7E8;     // Segoe Fluent Icons

using Kind = Control;

// Where a control's parts are. The draw and the ...At() functions both go through this.
struct Layout {
    D2D1_RECT_F track{}, off{};
    int cells = 0;
    bool hasOff = false;
    float CellW() const { return (track.right - track.left) / cells; }
    D2D1_RECT_F Cell(int value) const {  // value 1..cells
        float w = CellW();
        return { track.left + (value - 1) * w, track.top, track.left + value * w, track.bottom };
    }
};

Layout Lay(Kind k, D2D1_RECT_F r) {
    Layout l;
    l.hasOff = k != Kind::Actuation;
    l.cells = k == Kind::Actuation ? kActuationMax : k == Kind::Rapid ? kRapidMax : kHapticsMax;
    float top = r.top + kArtTop;
    l.track = { r.left, top, l.hasOff ? r.right - kOffW - kOffGap : r.right, r.bottom };
    if (l.hasOff) l.off = { r.right - kOffW, top, r.right, r.bottom };
    return l;
}

bool In(const D2D1_RECT_F& r, float x, float y) { return x >= r.left && x < r.right && y >= r.top && y < r.bottom; }

int At(Kind k, D2D1_RECT_F r, float x, float y, bool clamp) {
    Layout l = Lay(k, r);
    int cell = 1 + (int)std::floor((x - l.track.left) / l.CellW());
    if (clamp) return std::clamp(cell, 1, l.cells);
    if (In(l.track, x, y)) return std::clamp(cell, 1, l.cells);
    if (l.hasOff && In(l.off, x, y)) return kOff;
    return kNone;
}

D2D1_COLOR_F WithAlpha(D2D1_COLOR_F c, float a) { c.a = a; return c; }

// The fill of a track. The light theme's control colour is almost white and would vanish.
D2D1_COLOR_F Groove(const Palette& c, bool light) { return light ? c.divider : c.control; }

// The background of something selectable: selected is an accent tint with an accent outline.
void Tile(Painter& p, const Palette& c, D2D1_RECT_F r, float radius, bool selected, bool hover, bool pressed) {
    if (selected) {
        p.Fill(r, radius, WithAlpha(c.accent, hover ? .24f : .18f));
        p.Stroke({ r.left + .5f, r.top + .5f, r.right - .5f, r.bottom - .5f }, radius, WithAlpha(c.accent, .9f), 1.2f);
    } else {
        p.Fill(r, radius, pressed ? c.controlPressed : hover ? c.controlHover : c.control);
    }
}

// ---- the pictures ------------------------------------------------------------------------------
// One family of line drawings: a button seen from the side (a cap, narrower at the top), an arrow for the
// way it moves, and flat rings for the buzz spreading from the click.

constexpr float kMark = 18;  // the small ones are kMark x kMark, top left at x, y

// An arrow from `from` to `tip` (down when tip is below). One stroke, so a translucent colour does not
// double up where the head meets the shaft.
void Arrow(Painter& p, float cx, float from, float tip, float wing, D2D1_COLOR_F col, float stroke) {
    float back = tip > from ? tip - wing : tip + wing;
    D2D1_POINT_2F pts[] = { { cx, from }, { cx, tip }, { cx - wing, back }, { cx, tip }, { cx + wing, back } };
    p.Polyline(pts, 5, col, stroke);
}

void Bar(Painter& p, float cx, float y, float half, D2D1_COLOR_F col, float stroke) {
    D2D1_POINT_2F pts[] = { { cx - half, y }, { cx + half, y } };
    p.Polyline(pts, 2, col, stroke);
}

// Part of a flat ring around cx, cy, from angle a0 to a1 (degrees, clockwise from the right).
void Ring(Painter& p, float cx, float cy, float rx, float ry, float a0, float a1, D2D1_COLOR_F col, float stroke) {
    constexpr int kSteps = 28;
    D2D1_POINT_2F pts[kSteps + 1];
    for (int i = 0; i <= kSteps; i++) {
        float a = (a0 + (a1 - a0) * i / kSteps) * kPi / 180;
        pts[i] = { cx + rx * std::cos(a), cy + ry * std::sin(a) };
    }
    p.Polyline(pts, kSteps + 1, col, stroke);
}

// The button's cap from the side.
void Cap(Painter& p, float x, float y, D2D1_COLOR_F col, float stroke) {
    D2D1_POINT_2F pts[] = { { x + 5, y + 2 }, { x + 13, y + 2 }, { x + 16.5f, y + 16 }, { x + 1.5f, y + 16 }, { x + 5, y + 2 }, { x + 13, y + 2 } };
    p.Polyline(pts, 6, col, stroke);
}

constexpr float kMarkStroke = 1.4f;

// Actuation: the cap with an arrow pressing down onto a line.
void PressMark(Painter& p, float x, float y, D2D1_COLOR_F col) {
    Cap(p, x, y, col, kMarkStroke);
    Arrow(p, x + 9, y + 5, y + 10.5f, 2.6f, col, kMarkStroke);
    Bar(p, x + 9, y + 13, 2.6f, col, kMarkStroke);
}

// Rapid trigger: the cap with an arrow coming back up.
void ReleaseMark(Painter& p, float x, float y, D2D1_COLOR_F col) {
    Cap(p, x, y, col, kMarkStroke);
    Arrow(p, x + 9, y + 13, y + 5.5f, 2.6f, col, kMarkStroke);
}

// Haptics: an arrow landing on a dot, and the buzz spreading under it.
void BuzzMark(Painter& p, float x, float y, D2D1_COLOR_F col) {
    Arrow(p, x + 9, y + 1.5f, y + 7, 2.6f, col, kMarkStroke);
    p.Circle(x + 9, y + 10.5f, 1.7f, col);
    Ring(p, x + 9, y + 10.5f, 4.6f, 2.8f, 20, 160, col, kMarkStroke);
    Ring(p, x + 9, y + 10.5f, 7.6f, 5.6f, 28, 152, col, kMarkStroke);
}

void Mark(Painter& p, Kind k, float x, float y, D2D1_COLOR_F col) {
    switch (k) {
        case Kind::Actuation: PressMark(p, x, y, col); break;
        case Kind::Rapid: ReleaseMark(p, x, y, col); break;
        case Kind::Haptics: BuzzMark(p, x, y, col); break;
    }
}

std::wstring ValueText(int value, const std::wstring& off) { return value <= 0 ? off : std::to_wstring(value); }

void Heading(Painter& p, const Palette& c, Kind k, D2D1_RECT_F r, const std::wstring& label, const std::wstring& value) {
    Mark(p, k, r.left, r.top, c.text);
    p.Text(label, fluent::kCaption, DWRITE_FONT_WEIGHT_SEMI_BOLD, { r.left + 24, r.top, r.right - 96, r.top + kHeadH }, c.textSecondary);
    p.Text(value, fluent::kCaption, DWRITE_FONT_WEIGHT_SEMI_BOLD, { r.right - 92, r.top, r.right, r.top + kHeadH }, c.text, 2);
}

// The state of one position of a control.
struct CellLook {
    bool selected, hover;
};

// The colour of a position's picture.
D2D1_COLOR_F Ink(const Palette& c, CellLook s) { return s.selected ? c.accent : s.hover ? c.text : c.textTertiary; }

// The track, the highlight of the chosen and the hovered position, and the Off tile.
void Frame(Painter& p, const Palette& c, bool light, const Layout& l, const std::wstring& off, int value, int hover, bool dragging) {
    p.Fill(l.track, 8, Groove(c, light));
    for (int v = 1; v <= l.cells; v++) {
        D2D1_RECT_F cell = l.Cell(v);
        D2D1_RECT_F in{ cell.left + 2, cell.top + 2, cell.right - 2, cell.bottom - 2 };
        if (v == value) Tile(p, c, in, 6, true, hover == v || dragging, false);
        else if (v == hover) p.Fill(in, 6, c.controlHover);
    }
    if (l.hasOff) {
        bool sel = value <= 0;
        Tile(p, c, l.off, 8, sel, hover == kOff, false);
        DWRITE_FONT_WEIGHT weight = sel ? DWRITE_FONT_WEIGHT_SEMI_BOLD : DWRITE_FONT_WEIGHT_NORMAL;
        D2D1_COLOR_F ink = sel ? c.text : c.textSecondary;
        // A long translation is set smaller; one that still does not fit gives way to the power symbol
        // (the heading spells the word out once Off is chosen).
        float room = kOffW - 8, size = p.TextWidth(off, fluent::kCaption, weight) <= room ? fluent::kCaption : 10;
        if (p.TextWidth(off, size, weight) <= room) p.Text(off, size, weight, l.off, ink, 1);
        else p.Glyph(kGlyphPower, 14, l.off, ink);
    }
}

// One value on a button tile: its picture and the number. Returns the width it took.
float Stat(Painter& p, const Palette& c, Kind k, float x, float y, int value, const std::wstring& off, bool selected) {
    bool isOff = value <= 0;
    std::wstring text = isOff ? off : std::to_wstring(value);
    D2D1_COLOR_F ink = selected ? c.text : c.textSecondary;
    Mark(p, k, x, y, isOff ? c.textTertiary : selected ? c.accent : c.textSecondary);
    p.Text(text, fluent::kCaption, selected ? DWRITE_FONT_WEIGHT_SEMI_BOLD : DWRITE_FONT_WEIGHT_NORMAL, { x + 21, y, x + 46, y + 18 },
           isOff ? c.textTertiary : ink);
    return 46;
}

}  // namespace

D2D1_RECT_F TrackRect(Control k, D2D1_RECT_F r) { return Lay(k, r).track; }
D2D1_RECT_F OffRect(Control k, D2D1_RECT_F r) { return Lay(k, r).off; }

// ---- which button --------------------------------------------------------------------------------

int SelectorAt(D2D1_RECT_F r, float x, float y) {
    if (!In(r, x, y)) return kNone;
    float w = (r.right - r.left - kTileGap) / 2;
    if (x < r.left + w) return 0;
    if (x >= r.right - w) return 1;
    return kNone;
}

void DrawSelector(Painter& p, const Palette& c, bool light, D2D1_RECT_F r, const std::wstring& leftLabel, const std::wstring& rightLabel,
                  const std::wstring& off, const Click& left, const Click& right, int selected, int hover, bool pressed) {
    (void)light;
    float w = (r.right - r.left - kTileGap) / 2;
    // A long word for "off" would not fit beside the pictures.
    std::wstring shortOff = p.TextWidth(off, fluent::kCaption, DWRITE_FONT_WEIGHT_SEMI_BOLD) <= 24 ? off : L"–";
    for (int i = 0; i < 2; i++) {
        D2D1_RECT_F tile{ r.left + i * (w + kTileGap), r.top, r.left + i * (w + kTileGap) + w, r.bottom };
        bool sel = i == selected;
        const Click& v = i ? right : left;
        Tile(p, c, tile, 8, sel, hover == i, hover == i && pressed);
        p.Text(i ? rightLabel : leftLabel, fluent::kBody, DWRITE_FONT_WEIGHT_SEMI_BOLD,
               { tile.left + 14, tile.top + 9, tile.right - 8, tile.top + 29 }, sel ? c.text : c.textSecondary);
        float x = tile.left + 13, y = tile.top + 35;
        x += Stat(p, c, Kind::Actuation, x, y, v.actuation, shortOff, sel);
        x += Stat(p, c, Kind::Rapid, x, y, v.rapid, shortOff, sel);
        Stat(p, c, Kind::Haptics, x, y, v.haptics, shortOff, sel);
    }
}

// ---- actuation point -----------------------------------------------------------------------------
// The track is the button's travel seen from the side: its top edge is the button at rest, its bottom the
// end of the press. Every position is an arrow pressing down to the line where the click registers; the
// line sits a step lower each time.

int ActuationAt(D2D1_RECT_F r, float x, float y, bool clamp) { return At(Kind::Actuation, r, x, y, clamp); }

void DrawActuation(Painter& p, const Palette& c, bool light, D2D1_RECT_F r, const std::wstring& label, int value, int hover,
                   bool dragging) {
    Layout l = Lay(Kind::Actuation, r);
    value = std::clamp(value, 1, kActuationMax);
    Heading(p, c, Kind::Actuation, r, label, std::to_wstring(value));
    Frame(p, c, light, l, L"", value, hover, dragging);
    for (int v = 1; v <= l.cells; v++) {
        D2D1_RECT_F cell = l.Cell(v);
        CellLook s{ v == value, v == hover };
        float cx = (cell.left + cell.right) / 2;
        float depth = cell.top + 12.5f + (v - 1) * 1.7f;  // where the click registers
        D2D1_COLOR_F ink = Ink(c, s);
        float w = s.selected ? 1.8f : 1.5f;
        Arrow(p, cx, cell.top + 6, depth - 3, 3.5f, ink, w);
        Bar(p, cx, depth, 6, ink, w);
    }
}

// ---- rapid trigger -------------------------------------------------------------------------------
// The mirror of the actuation row: the line at the bottom is the pressed button, and the arrow is how far
// it must come back up before it can click again. A short arrow is a short release.

int RapidAt(D2D1_RECT_F r, float x, float y, bool clamp) { return At(Kind::Rapid, r, x, y, clamp); }

void DrawRapid(Painter& p, const Palette& c, bool light, D2D1_RECT_F r, const std::wstring& label, const std::wstring& off, int value,
               int hover, bool dragging) {
    Layout l = Lay(Kind::Rapid, r);
    value = std::clamp(value, 0, kRapidMax);
    Heading(p, c, Kind::Rapid, r, label, ValueText(value, off));
    Frame(p, c, light, l, off, value, hover, dragging);
    for (int v = 1; v <= l.cells; v++) {
        D2D1_RECT_F cell = l.Cell(v);
        CellLook s{ v == value, v == hover };
        float cx = (cell.left + cell.right) / 2, base = cell.bottom - 7;
        D2D1_COLOR_F ink = Ink(c, s);
        float w = s.selected ? 1.8f : 1.5f;
        Bar(p, cx, base, 6, ink, w);
        Arrow(p, cx, base - 3, base - 7 - (v - 1) * 3.4f, 3.5f, ink, w);
    }
}

// ---- click haptics -------------------------------------------------------------------------------
// The click as a dot, and the buzz as flat rings spreading under it, as in the heading's mark: one for
// the faintest, five for the strongest.

int HapticsAt(D2D1_RECT_F r, float x, float y, bool clamp) { return At(Kind::Haptics, r, x, y, clamp); }

void DrawHaptics(Painter& p, const Palette& c, bool light, D2D1_RECT_F r, const std::wstring& label, const std::wstring& off, int value,
                 int hover, bool dragging) {
    Layout l = Lay(Kind::Haptics, r);
    value = std::clamp(value, 0, kHapticsMax);
    Heading(p, c, Kind::Haptics, r, label, ValueText(value, off));
    Frame(p, c, light, l, off, value, hover, dragging);
    for (int v = 1; v <= l.cells; v++) {
        D2D1_RECT_F cell = l.Cell(v);
        CellLook s{ v == value, v == hover };
        constexpr float kFirst = 5.5f, kStep = 3.6f, kFlat = .7f;
        // The dot and its rings together are centred in the cell.
        float cx = (cell.left + cell.right) / 2, reach = (kFirst + (v - 1) * kStep) * kFlat;
        float cy = (cell.top + cell.bottom) / 2 - (reach - 2.2f) / 2;
        D2D1_COLOR_F ink = Ink(c, s);
        p.Circle(cx, cy, 2.2f, ink);
        for (int i = 0; i < v; i++) {
            float rx = kFirst + i * kStep;
            Ring(p, cx, cy, rx, rx * kFlat, 24, 156, ink, 1.5f);
        }
    }
}

}  // namespace mouse_art
