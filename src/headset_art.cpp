#include "headset_art.h"

#include <algorithm>
#include <cmath>

namespace headset_art {
namespace {

using fluent::Painter;
using fluent::Palette;

constexpr float kPi = 3.14159265f;
constexpr float kHeadH = 18, kArtTop = 22;  // the heading line; where the art under it starts
constexpr float kOffW = 56, kOffGap = 8;    // sidetone's Off tile
constexpr float kTileGap = 6;               // between tiles of a row
constexpr float kMixEnd = 40;               // the icon at each end of the mix groove
constexpr float kResetW = 76;               // the Reset button in the equalizer's heading
constexpr float kDisabled = .45f;           // the fade of what cannot be changed, as the panel fades a disabled control

// Segoe Fluent Icons.
constexpr wchar_t kGlyphGame = 0xE7FC, kGlyphChat = 0xE8BD, kGlyphPower = 0xE7E8,
                  kGlyphBluetooth = 0xE702, kGlyphPhone = 0xE717, kGlyphUndo = 0xE7A7;

const wchar_t* const kFreqs[kBands] = { L"31", L"63", L"125", L"250", L"500", L"1k", L"2k", L"4k", L"8k", L"16k" };

bool In(const D2D1_RECT_F& r, float x, float y) { return x >= r.left && x < r.right && y >= r.top && y < r.bottom; }

D2D1_COLOR_F WithAlpha(D2D1_COLOR_F c, float a) { c.a = a; return c; }

// The fill of a track. The light theme's control colour is almost white and would vanish.
D2D1_COLOR_F Groove(const Palette& c, bool light) { return light ? c.divider : c.control; }

// The background of something selectable: selected is an accent tint with an accent outline.
// On the light theme the hover and pressed control colours are only a little less white than the resting
// one, which does not show on a tile this size: there the tile is shaded instead.
void Tile(Painter& p, const Palette& c, bool light, D2D1_RECT_F r, float radius, bool selected, bool hover, bool pressed) {
    if (selected) {
        p.Fill(r, radius, WithAlpha(c.accent, hover ? .24f : .18f));
        p.Stroke({ r.left + .5f, r.top + .5f, r.right - .5f, r.bottom - .5f }, radius, WithAlpha(c.accent, .9f), 1.2f);
    } else if (light) {
        p.Fill(r, radius, c.control);
        if (hover || pressed) p.Fill(r, radius, D2D1::ColorF(0, 0, 0, pressed ? .09f : .055f));
    } else {
        p.Fill(r, radius, pressed ? c.controlPressed : hover ? c.controlHover : c.control);
    }
}

void Heading(Painter& p, const Palette& c, D2D1_RECT_F r, const std::wstring& label, const std::wstring& value, float valueRoom = 120) {
    p.Text(label, fluent::kCaption, DWRITE_FONT_WEIGHT_SEMI_BOLD, { r.left, r.top, r.right - (value.empty() ? 0 : valueRoom + 4), r.top + kHeadH },
           c.textSecondary);
    if (!value.empty())
        p.Text(value, fluent::kCaption, DWRITE_FONT_WEIGHT_SEMI_BOLD, { r.right - valueRoom, r.top, r.right, r.top + kHeadH }, c.text, 2);
}

// The largest of a few sizes at which `s` fits in `room`; the smallest when none does.
float FitSize(Painter& p, const std::wstring& s, DWRITE_FONT_WEIGHT weight, float room) {
    for (float size : { fluent::kCaption, 11.f, 10.f })
        if (p.TextWidth(s, size, weight) <= room) return size;
    return 10;
}

// A row of `count` equal tiles between top and bottom of `row`.
D2D1_RECT_F RowTile(D2D1_RECT_F row, int count, int i) {
    if (count < 1) return {};
    float w = (row.right - row.left - kTileGap * (count - 1)) / count;
    float x = row.left + i * (w + kTileGap);
    return { x, row.top, x + w, row.bottom };
}

int RowAt(D2D1_RECT_F row, int count, float x, float y) {
    for (int i = 0; i < count; i++)
        if (In(RowTile(row, count, i), x, y)) return i;
    return kNone;
}

D2D1_RECT_F Under(D2D1_RECT_F r) { return { r.left, r.top + kArtTop, r.right, r.bottom }; }

// A smooth line through evenly spaced values: x runs from x0 to x1, a value v sits at y0 - v * perUnit.
void Curve(Painter& p, const int* v, int n, float x0, float x1, float y0, float perUnit, D2D1_COLOR_F col, float stroke) {
    constexpr int kSub = 8;
    std::vector<D2D1_POINT_2F> pts;
    auto at = [&](int i) { return (float)v[std::clamp(i, 0, n - 1)]; };
    float lo = y0 - kBandMax * perUnit, hi = y0 - kBandMin * perUnit;
    for (int i = 0; i < n - 1; i++)
        for (int s = 0; s < kSub; s++) {
            float t = (float)s / kSub, a = at(i - 1), b = at(i), d = at(i + 1), e = at(i + 2);
            // Catmull-Rom between b and d.
            float val = .5f * (2 * b + (d - a) * t + (2 * a - 5 * b + 4 * d - e) * t * t + (3 * b - a - 3 * d + e) * t * t * t);
            pts.push_back({ x0 + (x1 - x0) * (i + t) / (n - 1), std::clamp(y0 - val * perUnit, lo, hi) });
        }
    pts.push_back({ x1, y0 - at(n - 1) * perUnit });
    p.Polyline(pts.data(), pts.size(), col, stroke);
}

// Part of a ring around cx, cy from angle a0 to a1 (degrees, clockwise from the right).
void Ring(Painter& p, float cx, float cy, float radius, float a0, float a1, D2D1_COLOR_F col, float stroke) {
    constexpr int kSteps = 20;
    D2D1_POINT_2F pts[kSteps + 1];
    for (int i = 0; i <= kSteps; i++) {
        float a = (a0 + (a1 - a0) * i / kSteps) * kPi / 180;
        pts[i] = { cx + radius * std::cos(a), cy + radius * std::sin(a) };
    }
    p.Polyline(pts, kSteps + 1, col, stroke);
}

// ---- the small pictures --------------------------------------------------------------------------
// Each is drawn around a centre, about 22 wide and 16 tall.

// Game / chat mix: a lane with its middle notch and the knob pushed to one side.
void MixMark(Painter& p, float cx, float cy, D2D1_COLOR_F col) {
    D2D1_COLOR_F faint = WithAlpha(col, col.a * .5f);
    p.Fill({ cx - 12, cy - 1, cx + 12, cy + 1 }, 1, faint);
    p.Fill({ cx - 1, cy - 6, cx + 1, cy + 6 }, 1, faint);
    p.Fill({ cx, cy - 1.5f, cx + 7, cy + 1.5f }, 1.5f, col);
    p.Circle(cx + 7, cy, 4, col);
}

// Sidetone: the rising bars of its ramp.
void RampMark(Painter& p, float cx, float cy, D2D1_COLOR_F col) {
    for (int i = 0; i < 5; i++) {
        float x = cx - 11 + i * 4.8f, h = 4 + i * 3.2f;
        p.Fill({ x, cy + 8.5f - h, x + 3, cy + 8.5f }, 1.5f, i < 3 ? col : WithAlpha(col, col.a * .45f));
    }
}

// Footsteps: a pair of shoe prints, one ahead of the other.
void StepsMark(Painter& p, float cx, float cy, D2D1_COLOR_F col) {
    for (int i = 0; i < 2; i++) {
        float x = cx + (i ? 4.5f : -4.5f), y = cy + (i ? -3.f : 2.5f);
        p.Ellipse(x, y - 2.2f, 2.9f, 4.1f, col);   // the sole
        p.Ellipse(x, y + 4.6f, 2.2f, 1.9f, col);   // the heel
    }
}

// A level: a short bar filled up to `fraction`.
void LevelBar(Painter& p, float x, float cy, float w, float fraction, D2D1_COLOR_F groove, D2D1_COLOR_F fill) {
    p.Fill({ x, cy - 2, x + w, cy + 2 }, 2, groove);
    if (fraction > 0) p.Fill({ x, cy - 2, x + w * fraction, cy + 2 }, 2, fill);
}

// The wireless link: the dongle as a dot, and its waves. `arcs` waves reach out, the first `bold` of them strong.
void Waves(Painter& p, float x, float cy, int arcs, float step, D2D1_COLOR_F col) {
    p.Circle(x, cy, 2.4f, col);
    for (int i = 0; i < arcs; i++) Ring(p, x, cy, 6 + i * step, -38, 38, WithAlpha(col, col.a * (1 - i * .16f)), 1.6f);
}

struct SidetoneLay {
    D2D1_RECT_F track, off;
    float CellW() const { return (track.right - track.left) / kSidetoneMax; }
};
SidetoneLay LaySidetone(D2D1_RECT_F r) {
    float top = r.top + kArtTop;
    return { { r.left, top, r.right - kOffW - kOffGap, r.bottom }, { r.right - kOffW, top, r.right, r.bottom } };
}

// The equalizer's parts. Everything hangs off `r`, so a taller rectangle gives longer faders.
struct EqLay {
    D2D1_RECT_F reset, plot;          // plot: the card behind the faders
    float left, colW, yTop, yBottom;  // the faders' columns; where +6 and -6 sit
    float Y(float db) const { return yTop + (kBandMax - db) * (yBottom - yTop) / (kBandMax - kBandMin); }
    float X(int band) const { return left + (band + .5f) * colW; }
};
EqLay LayEq(D2D1_RECT_F r) {
    EqLay l;
    l.reset = { r.right - kResetW, r.top - 3, r.right, r.top + kHeadH + 1 };
    l.plot = { r.left, r.top + kArtTop, r.right, r.bottom };
    l.left = r.left + 30;
    l.colW = (r.right - 4 - l.left) / kBands;
    l.yTop = l.plot.top + 31;
    l.yBottom = l.plot.bottom - 29;
    return l;
}

}  // namespace

// ---- game / chat mix -----------------------------------------------------------------------------

D2D1_RECT_F MixLaneRect(D2D1_RECT_F r) { return { r.left + kMixEnd, r.top + kArtTop, r.right - kMixEnd, r.bottom }; }
D2D1_RECT_F MixTrackRect(D2D1_RECT_F r) {
    D2D1_RECT_F lane = MixLaneRect(r);
    return { lane.left - 10, lane.top, lane.right + 10, lane.bottom };
}

int MixAt(D2D1_RECT_F r, float x, float y, bool clamp) {
    D2D1_RECT_F lane = MixLaneRect(r);
    int v = (int)std::lround((x - lane.left) / (lane.right - lane.left) * kMixMax);
    if (clamp || In(MixTrackRect(r), x, y)) return std::clamp(v, 0, kMixMax);
    return kNone;
}

void DrawMix(Painter& p, const Palette& c, bool light, D2D1_RECT_F r, const std::wstring& label, const std::wstring& game,
             const std::wstring& chat, const std::wstring& balanced, int value, int hover, bool dragging) {
    value = std::clamp(value, 0, kMixMax);
    int lean = value - kMixCentre;
    std::wstring text = !lean ? balanced : (lean < 0 ? game : chat) + L" +" + std::to_wstring(std::abs(lean));
    Heading(p, c, r, label, text, 150);

    D2D1_RECT_F track = Under(r), lane = MixLaneRect(r);
    p.Fill(track, 8, Groove(c, light));
    float cy = (track.top + track.bottom) / 2, step = (lane.right - lane.left) / kMixMax;
    auto X = [&](int v) { return lane.left + v * step; };

    // The two ends: the favoured one is lit, the other fades as it is turned down.
    D2D1_COLOR_F gameInk = lean < 0 ? c.accent : lean > 0 ? WithAlpha(c.text, c.text.a * (1 - lean * .055f)) : c.text;
    D2D1_COLOR_F chatInk = lean > 0 ? c.accent : lean < 0 ? WithAlpha(c.text, c.text.a * (1 + lean * .055f)) : c.text;
    p.Glyph(kGlyphGame, 16, { track.left, track.top, lane.left - 6, track.bottom }, gameInk);
    p.Glyph(kGlyphChat, 16, { lane.right + 6, track.top, track.right, track.bottom }, chatInk);

    // The lane, a dot per step, and the notch where both are in full.
    D2D1_COLOR_F rail = WithAlpha(c.controlStrongStroke, c.controlStrongStroke.a * .55f);
    p.Fill({ lane.left - 2, cy - 2, lane.right + 2, cy + 2 }, 2, rail);
    p.Fill({ X(kMixCentre) - 1, cy - 13, X(kMixCentre) + 1, cy + 13 }, 1, c.controlStrongStroke);
    if (lean) p.Fill({ std::min(X(value), X(kMixCentre)), cy - 2, std::max(X(value), X(kMixCentre)), cy + 2 }, 2, c.accent);
    if (hover != kNone && hover != value && !dragging) p.Circle(X(std::clamp(hover, 0, kMixMax)), cy, 3, c.textSecondary);

    // The thumb, as Windows draws a slider's.
    bool over = hover == value;
    p.Circle(X(value), cy, 10, c.popup);
    p.Circle(X(value), cy, dragging ? 5.f : over ? 7.f : 6.f, c.accent);
}

// ---- sidetone ------------------------------------------------------------------------------------

D2D1_RECT_F SidetoneTrackRect(D2D1_RECT_F r) { return LaySidetone(r).track; }
D2D1_RECT_F SidetoneOffRect(D2D1_RECT_F r) { return LaySidetone(r).off; }

int SidetoneAt(D2D1_RECT_F r, float x, float y, bool clamp) {
    SidetoneLay l = LaySidetone(r);
    int cell = 1 + (int)std::floor((x - l.track.left) / l.CellW());
    if (clamp || In(l.track, x, y)) return std::clamp(cell, 1, kSidetoneMax);
    if (In(l.off, x, y)) return kOff;
    return kNone;
}

void DrawSidetone(Painter& p, const Palette& c, bool light, D2D1_RECT_F r, const std::wstring& label, const std::wstring& off, int value,
                  int hover, bool dragging) {
    SidetoneLay l = LaySidetone(r);
    value = std::clamp(value, 0, kSidetoneMax);
    Heading(p, c, r, label, value ? std::to_wstring(value) : off);
    p.Fill(l.track, 8, Groove(c, light));
    float w = l.CellW();
    // The bars up to the pointer show what a click would give.
    int preview = hover > 0 && !dragging ? hover : 0;
    for (int v = 1; v <= kSidetoneMax; v++) {
        float cx = l.track.left + (v - .5f) * w, h = 5 + (v - 1) * 1.25f;
        float bottom = l.track.bottom - 6;
        D2D1_COLOR_F ink = v <= value ? c.accent : v <= preview ? c.textSecondary : WithAlpha(c.textTertiary, c.textTertiary.a * .6f);
        p.Fill({ cx - 3, bottom - h, cx + 3, bottom }, 2, ink);
    }
    bool sel = value == 0;
    Tile(p, c, light, l.off, 8, sel, hover == kOff, false);
    DWRITE_FONT_WEIGHT weight = sel ? DWRITE_FONT_WEIGHT_SEMI_BOLD : DWRITE_FONT_WEIGHT_NORMAL;
    D2D1_COLOR_F ink = sel ? c.text : c.textSecondary;
    float room = kOffW - 8, size = FitSize(p, off, weight, room);
    if (p.TextWidth(off, size, weight) <= room) p.Text(off, size, weight, l.off, ink, 1);
    else p.Glyph(kGlyphPower, 14, l.off, ink);
}

// ---- equalizer -----------------------------------------------------------------------------------

D2D1_RECT_F EqResetRect(D2D1_RECT_F r) { return LayEq(r).reset; }

D2D1_RECT_F EqBandRect(D2D1_RECT_F r, int band) {
    EqLay l = LayEq(r);
    return { l.left + band * l.colW, l.plot.top, l.left + (band + 1) * l.colW, l.plot.bottom };
}

int EqBandValueAt(D2D1_RECT_F r, float y) {
    EqLay l = LayEq(r);
    float db = kBandMax - (y - l.yTop) / (l.yBottom - l.yTop) * (kBandMax - kBandMin);
    return std::clamp((int)std::lround(db), kBandMin, kBandMax);
}

int EqAt(D2D1_RECT_F r, float x, float y) {
    if (In(EqResetRect(r), x, y)) return kReset;
    for (int i = 0; i < kBands; i++)
        if (In(EqBandRect(r, i), x, y)) return i;
    return kNone;
}

void DrawEq(Painter& p, const Palette& c, bool light, D2D1_RECT_F r, const std::wstring& label, const std::wstring& reset,
            const int* bands, const wchar_t* const* freqs, int hover, int dragBand, bool pressed, bool canReset, bool enabled) {
    EqLay l = LayEq(r);
    if (!freqs) freqs = kFreqs;
    float keep = p.alpha;
    if (!enabled) {
        p.alpha *= kDisabled;
        canReset = false;
        hover = dragBand = kNone;
    }

    // The heading, with Reset (back to flat) at its right.
    Heading(p, c, { r.left, r.top, l.reset.left - 4, r.bottom }, label, L"");
    {
        bool hot = hover == kReset && canReset;
        if (hot) p.Fill(l.reset, 4, pressed ? c.subtlePressed : c.subtleHover);
        D2D1_COLOR_F ink = !canReset ? c.textDisabled : hot ? c.text : c.textSecondary;
        float tw = p.TextWidth(reset, fluent::kCaption, DWRITE_FONT_WEIGHT_NORMAL);
        if (tw <= kResetW - 34) {  // arrow and word, set against the right edge
            float x = l.reset.right - 8 - tw;
            p.Text(reset, fluent::kCaption, DWRITE_FONT_WEIGHT_NORMAL, { x, l.reset.top, l.reset.right - 8, l.reset.bottom }, ink);
            p.Glyph(kGlyphUndo, 12, { x - 20, l.reset.top, x - 2, l.reset.bottom }, ink);
        } else {
            p.Glyph(kGlyphUndo, 12, { l.reset.right - 28, l.reset.top, l.reset.right, l.reset.bottom }, ink);
        }
    }

    // The card, the dB grid and its scale.
    p.Fill(l.plot, 8, light ? c.card : c.cardSecondary);
    float gx0 = l.left, gx1 = l.left + kBands * l.colW;
    for (int db = kBandMin; db <= kBandMax; db += 3) {
        float y = l.Y((float)db);
        p.Line({ gx0, y }, { gx1, y }, db ? c.divider : WithAlpha(c.controlStrongStroke, c.controlStrongStroke.a * .6f), 1, db != 0);
        if (db % 6 == 0) {
            std::wstring s = db > 0 ? L"+" + std::to_wstring(db) : db < 0 ? L"\x2212" + std::to_wstring(-db) : L"0";
            p.Text(s, 11, DWRITE_FONT_WEIGHT_NORMAL, { r.left, y - 8, l.left - 6, y + 8 }, c.textTertiary, 2);
        }
    }
    p.Text(L"dB", 11, DWRITE_FONT_WEIGHT_NORMAL, { r.left, l.plot.top + 4, l.left - 6, l.plot.top + 20 }, c.textTertiary, 2);

    // The hovered or dragged fader's column.
    int hot = dragBand != kNone ? dragBand : hover >= 0 ? hover : kNone;
    if (hot != kNone) {
        D2D1_RECT_F col = EqBandRect(r, hot);
        p.Fill({ col.left + 1, col.top + 3, col.right - 1, col.bottom - 3 }, 6, c.subtleHover);
    }

    // The shape of the sound through the ten faders.
    Curve(p, bands, kBands, l.X(0), l.X(kBands - 1), l.Y(0), (l.yBottom - l.yTop) / (kBandMax - kBandMin), WithAlpha(c.accent, .45f), 1.6f);

    float zero = l.Y(0);
    for (int i = 0; i < kBands; i++) {
        int db = std::clamp(bands[i], kBandMin, kBandMax);
        float x = l.X(i), y = l.Y((float)db);
        bool on = i == hot;
        // Its slot, the part away from 0 filled, the thumb.
        p.Fill({ x - 2, l.yTop - 4, x + 2, l.yBottom + 4 }, 2, WithAlpha(c.controlStrongStroke, c.controlStrongStroke.a * .4f));
        if (db) p.Fill({ x - 2, std::min(y, zero), x + 2, std::max(y, zero) }, 2, c.accent);
        p.Circle(x, y, 7.5f, c.popup);
        p.Circle(x, y, i == dragBand ? 3.8f : on ? 5.2f : 4.3f, c.accent);
        // Its value above, its frequency below.
        std::wstring s = db > 0 ? L"+" + std::to_wstring(db) : db < 0 ? L"\x2212" + std::to_wstring(-db) : L"0";
        D2D1_RECT_F col = EqBandRect(r, i);
        DWRITE_FONT_WEIGHT weight = on ? DWRITE_FONT_WEIGHT_SEMI_BOLD : DWRITE_FONT_WEIGHT_NORMAL;
        p.Text(s, 11, weight, { col.left - 4, l.plot.top + 4, col.right + 4, l.plot.top + 20 }, on ? c.text : db ? c.textSecondary : c.textTertiary, 1);
        p.Text(freqs[i], 11, weight, { col.left - 4, l.plot.bottom - 20, col.right + 4, l.plot.bottom - 4 }, on ? c.text : c.textSecondary, 1);
    }
    p.Text(L"Hz", 11, DWRITE_FONT_WEIGHT_NORMAL, { r.left, l.plot.bottom - 20, l.left - 6, l.plot.bottom - 4 }, c.textTertiary, 2);
    p.alpha = keep;
}

// ---- choice tiles --------------------------------------------------------------------------------

D2D1_RECT_F ChoiceRect(D2D1_RECT_F r, int count, int i) { return RowTile(Under(r), count, i); }
int ChoiceAt(D2D1_RECT_F r, int count, float x, float y) { return RowAt(Under(r), count, x, y); }

void DrawChoice(Painter& p, const Palette& c, bool light, Choice kind, D2D1_RECT_F r, const std::wstring& label,
                const std::vector<std::wstring>& options, int selected, int hover, bool pressed, const std::vector<std::wstring>& details) {
    Heading(p, c, r, label, L"");
    int count = (int)options.size();
    for (int i = 0; i < count; i++) {
        D2D1_RECT_F t = ChoiceRect(r, count, i);
        bool sel = i == selected, hot = i == hover;
        Tile(p, c, light, t, 8, sel, hot, hot && pressed);
        D2D1_COLOR_F ink = sel ? c.accent : hot ? c.text : c.textSecondary;
        D2D1_COLOR_F word = sel ? c.text : c.textSecondary;
        DWRITE_FONT_WEIGHT weight = sel ? DWRITE_FONT_WEIGHT_SEMI_BOLD : DWRITE_FONT_WEIGHT_NORMAL;
        float cx = (t.left + t.right) / 2, h = t.bottom - t.top;
        const std::wstring& detail = i < (int)details.size() ? details[i] : std::wstring();
        // The words sit at the bottom: one line, or a title with a second line under it.
        float wordsH = detail.empty() ? 30.f : 40.f;
        float py = t.top + (h - wordsH) / 2 + 2;  // the picture's centre
        switch (kind) {
            case Choice::Wheel:
                if (i == 0) MixMark(p, cx, py, ink);
                else if (i == 1) RampMark(p, cx, py, ink);
                else if (i == 2) StepsMark(p, cx, py, ink);
                else p.Glyph(kGlyphBluetooth, 18, { cx - 12, py - 12, cx + 12, py + 12 }, ink);
                break;
            case Choice::BluetoothCall: {
                // Two levels: the game's (full, lowered, none) over the call's.
                float game = i == 0 ? 1.f : i == 1 ? .4f : 0.f, x = cx - 31;
                D2D1_COLOR_F groove = WithAlpha(c.controlStrongStroke, c.controlStrongStroke.a * .45f);
                D2D1_COLOR_F faded = WithAlpha(ink, ink.a * .45f);
                p.Glyph(kGlyphGame, 13, { x, py - 16, x + 18, py - 1 }, game > 0 ? ink : faded);
                LevelBar(p, x + 24, py - 8, 38, game, groove, ink);
                p.Glyph(kGlyphPhone, 13, { x, py + 1, x + 18, py + 16 }, ink);
                LevelBar(p, x + 24, py + 9, 38, 1, groove, ink);
                break;
            }
            case Choice::Wireless:
                // Range: waves that carry far. Low latency: a short hop, and quick.
                if (i == 0) Waves(p, cx - 15, py, 4, 6.5f, ink);
                else {
                    Waves(p, cx - 12, py, 1, 0, ink);
                    for (int k = 0; k < 2; k++) {  // a double chevron: fast
                        float x = cx + 4 + k * 7.f;
                        D2D1_POINT_2F pts[] = { { x, py - 5 }, { x + 5, py }, { x, py + 5 } };
                        p.Polyline(pts, 3, ink, 1.6f);
                    }
                }
                break;
        }
        if (detail.empty()) {
            // Up to two lines for a long translation.
            float size = FitSize(p, options[i], weight, t.right - t.left - 8);
            bool fits = p.TextWidth(options[i], size, weight) <= t.right - t.left - 8;
            p.Text(options[i], fits ? size : 10.5f, weight, { t.left + 4, t.bottom - (fits ? 26.f : 32.f), t.right - 4, t.bottom - (fits ? 6.f : 3.f) }, word, 1, !fits);
        } else {
            float size = FitSize(p, options[i], DWRITE_FONT_WEIGHT_SEMI_BOLD, t.right - t.left - 8);
            p.Text(options[i], size, DWRITE_FONT_WEIGHT_SEMI_BOLD, { t.left + 4, t.bottom - 42, t.right - 4, t.bottom - 24 }, word, 1);
            float detailSize = FitSize(p, detail, DWRITE_FONT_WEIGHT_NORMAL, t.right - t.left - 8);
            p.Text(detail, detailSize, DWRITE_FONT_WEIGHT_NORMAL, { t.left + 4, t.bottom - 25, t.right - 4, t.bottom - 7 },
                   sel ? c.textSecondary : c.textTertiary, 1);
        }
    }
}

// ---- switch row ----------------------------------------------------------------------------------

void DrawSwitch(Painter& p, const Palette& c, bool light, D2D1_RECT_F r, const std::wstring& label, const std::wstring& state, bool on,
                bool hover, bool pressed) {
    (void)light;
    if (hover) p.Fill({ r.left - 8, r.top, r.right + 8, r.bottom }, 4, pressed ? c.subtlePressed : c.subtleHover);
    float cy = (r.top + r.bottom) / 2;
    float sw = p.TextWidth(state, fluent::kCaption, DWRITE_FONT_WEIGHT_NORMAL);
    p.Text(label, fluent::kCaption, DWRITE_FONT_WEIGHT_SEMI_BOLD, { r.left, r.top, r.right - 56 - sw, r.bottom }, c.textSecondary);
    p.Text(state, fluent::kCaption, DWRITE_FONT_WEIGHT_NORMAL, { r.right - 52 - sw, r.top, r.right - 48, r.bottom }, c.text, 2);
    fluent::ToggleSwitch(p, c, r.right, cy, on, pressed ? fluent::Look::Press : hover ? fluent::Look::Hover : fluent::Look::Rest);
}

}  // namespace headset_art
