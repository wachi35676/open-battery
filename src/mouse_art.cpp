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
// The small ones (14 x 14, top left at x, y) mark the headings and the values on the button tiles.

// An arrow pointing down from `top` to `tip`. One stroke, so a translucent colour does not double up
// where the head meets the shaft.
void Arrow(Painter& p, float cx, float top, float tip, float wing, D2D1_COLOR_F col, float stroke) {
    D2D1_POINT_2F pts[] = { { cx, top }, { cx, tip }, { cx - wing, tip - wing }, { cx, tip }, { cx + wing, tip - wing } };
    p.Polyline(pts, 5, col, stroke);
}

// Actuation: an arrow pressing down onto a line.
void PressMark(Painter& p, float x, float y, D2D1_COLOR_F col) {
    float cx = x + 7;
    D2D1_POINT_2F stop[] = { { x + 2, y + 12 }, { x + 12, y + 12 } };
    Arrow(p, cx, y + 1.5f, y + 8.5f, 3, col, 1.4f);
    p.Polyline(stop, 2, col, 1.4f);
}

// `count` hops side by side, `w` wide in all and `h` high, standing on `base`.
void Hops(Painter& p, float left, float base, float w, float h, int count, D2D1_COLOR_F col, float stroke) {
    constexpr int kSteps = 10;
    D2D1_POINT_2F pts[8 * kSteps + 1];
    count = std::clamp(count, 1, 8);
    float each = w / count;
    int n = 0;
    for (int i = 0; i < count; i++)
        for (int s = (i ? 1 : 0); s <= kSteps; s++) {
            float t = (float)s / kSteps;
            pts[n++] = { left + (i + t) * each, base - h * std::sin(t * kPi) };
        }
    p.Polyline(pts, n, col, stroke);
}

// Rapid trigger: two quick hops.
void HopMark(Painter& p, float x, float y, D2D1_COLOR_F col) {
    Hops(p, x + 1, y + 9, 12, 6, 2, col, 1.4f);
    D2D1_POINT_2F floor[] = { { x + 1, y + 12 }, { x + 13, y + 12 } };
    p.Polyline(floor, 2, WithAlpha(col, col.a * .55f), 1.4f);
}

// A dot with `count` ripples on each side, `gap` apart; the far ones fade a little.
void Ripples(Painter& p, float cx, float cy, int count, float dot, float first, float gap, D2D1_COLOR_F col, float stroke) {
    p.Circle(cx, cy, dot, col);
    for (int i = 0; i < count; i++) {
        float radius = first + i * gap, a = (40 - i * 3) * kPi / 180;
        float dx = radius * std::cos(a), dy = radius * std::sin(a);
        D2D1_COLOR_F k = WithAlpha(col, col.a * (1 - .1f * i));
        p.Arc({ cx + dx, cy - dy }, { cx + dx, cy + dy }, radius, k, stroke);
        p.Arc({ cx - dx, cy + dy }, { cx - dx, cy - dy }, radius, k, stroke);
    }
}

// Haptics: a dot with one ripple.
void BuzzMark(Painter& p, float x, float y, D2D1_COLOR_F col) { Ripples(p, x + 7, y + 7, 1, 1.8f, 5.2f, 0, col, 1.4f); }

void Mark(Painter& p, Kind k, float x, float y, D2D1_COLOR_F col) {
    switch (k) {
        case Kind::Actuation: PressMark(p, x, y, col); break;
        case Kind::Rapid: HopMark(p, x, y, col); break;
        case Kind::Haptics: BuzzMark(p, x, y, col); break;
    }
}

std::wstring ValueText(int value, const std::wstring& off) { return value <= 0 ? off : std::to_wstring(value); }

void Heading(Painter& p, const Palette& c, Kind k, D2D1_RECT_F r, const std::wstring& label, const std::wstring& value) {
    Mark(p, k, r.left, r.top + 2, c.textSecondary);
    p.Text(label, fluent::kCaption, DWRITE_FONT_WEIGHT_SEMI_BOLD, { r.left + 20, r.top, r.right - 96, r.top + kHeadH }, c.textSecondary);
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
    Mark(p, k, x, y + 2, isOff ? c.textTertiary : selected ? c.accent : c.textSecondary);
    p.Text(text, fluent::kCaption, selected ? DWRITE_FONT_WEIGHT_SEMI_BOLD : DWRITE_FONT_WEIGHT_NORMAL, { x + 17, y, x + 46, y + 18 },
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
        float x = tile.left + 14, y = tile.top + 35;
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
        D2D1_POINT_2F stop[] = { { cx - 8, depth }, { cx + 8, depth } };
        Arrow(p, cx, cell.top + 6, depth - 3, 3.5f, ink, w);
        p.Polyline(stop, 2, ink, w);
    }
}

// ---- rapid trigger -------------------------------------------------------------------------------
// The finger hopping on the button: the hop is how far it must lift before the next click. Low hops fit
// many to the row (fast), high ones few.

int RapidAt(D2D1_RECT_F r, float x, float y, bool clamp) { return At(Kind::Rapid, r, x, y, clamp); }

void DrawRapid(Painter& p, const Palette& c, bool light, D2D1_RECT_F r, const std::wstring& label, const std::wstring& off, int value,
               int hover, bool dragging) {
    Layout l = Lay(Kind::Rapid, r);
    value = std::clamp(value, 0, kRapidMax);
    Heading(p, c, Kind::Rapid, r, label, ValueText(value, off));
    Frame(p, c, light, l, off, value, hover, dragging);
    static const int kCount[] = { 7, 5, 4, 3, 2 };
    for (int v = 1; v <= l.cells; v++) {
        D2D1_RECT_F cell = l.Cell(v);
        CellLook s{ v == value, v == hover };
        float cx = (cell.left + cell.right) / 2, base = cell.bottom - 10.5f, w = 36;
        float h = w / kCount[v - 1] * .86f;
        D2D1_COLOR_F ink = Ink(c, s);
        Hops(p, cx - w / 2, base, w, h, kCount[v - 1], ink, s.selected ? 1.8f : 1.5f);
        p.Fill({ cx - w / 2 - 2, base + 3, cx + w / 2 + 2, base + 4.5f }, .75f, WithAlpha(ink, ink.a * .45f));  // the button
    }
}

// ---- click haptics -------------------------------------------------------------------------------
// The click as a dot, and the buzz as ripples leaving it: one for the faintest, five for the strongest.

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
        float cx = (cell.left + cell.right) / 2, cy = (cell.top + cell.bottom) / 2;
        Ripples(p, cx, cy, v, 2.2f, 5.5f, 3.7f, Ink(c, s), 1.5f);
    }
}

}  // namespace mouse_art
