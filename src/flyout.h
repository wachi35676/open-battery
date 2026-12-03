#pragma once
// The panel that opens when the taskbar strip (or a tray icon) is left-clicked: an isometric desk with the
// connected devices on it (headset on its stand, mouse, keyboard, phone, controller), each with a leader
// line to its battery level, any further devices in a short list, and a Windows 11 footer with refresh
// and settings. Drawn with Direct2D on the Mica / Acrylic / Clear glass backdrop; follows light and dark.
#include <windows.h>
#include <functional>
#include <string>
#include <vector>
#include "devices.h"
#include "fluent.h"

namespace flyout {
struct Device {
    std::wstring key, name, state;  // state: "LIGHTSPEED receiver", "Charging", "Asleep, last known level"...
    DeviceKind kind = DeviceKind::Other;
    bool bluetooth = false;
    int percent = -1;                // -1: unknown
    std::wstring levelText;          // shown instead of the number for coarse levels
    bool charging = false, full = false, dim = false, low = false;
};
struct Labels {
    std::wstring summary, emptyTitle, emptyBody;
    std::wstring headset, mouse, keyboard, phone, gamepad;  // names under the levels on the desk
};
// One block of the controls shown under the desk for the device the user opened. What the fields mean by kind:
//   Tabs     options, selected
//   MouseSides  the two main buttons as tiles: options (their names), text (the word for off), clicks (each
//              button's actuation, rapid trigger and haptics), selected
//   MouseDial  one setting of a button, drawn by mouse_art: art (0 actuation, 1 rapid trigger, 2 haptics),
//              label, text (the word for off), value (0 = off), min, max
//   HeadsetMix       game / chat balance (headset_art): label, options (the words for game, chat and balanced),
//                    value 0..20; dragged like a slider over min..max
//   HeadsetSidetone  label, text (the word for off), value (0 = off), min 1, max 15
//   HeadsetChoice    picture tiles: art (0 wheel, 1 Bluetooth call, 2 wireless mode), label, options, details, selected
//   HeadsetEq        a 10-band equalizer: label, text (Reset's word), bands[0] (the 10 bands), other (Reset's id,
//                    0 when there is nothing to reset), enabled; band n drags up and down as id + n
//   Switch   label, text (the state word), on
//   Track    label, options, selected
//   Stepper  - value +: text (the big value), label (under it), value, min, max, step
//   Level    a mute button and a level slider: label, text, glyph, on (muted), toggle (the button's id), value
//   Action   label, glyph
//   Note     text
//   Space    value: its height
struct Control {
    enum class Kind { Tabs, MouseSides, MouseDial, Track, Stepper, Level, Action, Note, Space, HeadsetMix, HeadsetSidetone,
                      HeadsetChoice, HeadsetEq, Switch };
    Kind kind = Kind::Note;
    int id = 0;
    int toggle = 0;
    std::wstring label;
    std::wstring text;
    std::function<std::wstring(float)> format;  // the text for a value while it is dragged
    wchar_t glyph = 0;
    bool on = false;
    float value = 0, min = 0, max = 1, step = 0;
    std::vector<std::wstring> options;
    int art = 0;                    // MouseDial
    int clicks[2][3] = {};          // MouseSides
    std::vector<std::wstring> details;       // HeadsetChoice
    std::vector<std::vector<int>> bands;     // HeadsetEq
    int other = 0;                           // HeadsetEq: Reset's id
    int selected = -1;
    bool enabled = true;
};

struct Model {
    // The device whose controls are shown (empty: none) and those controls.
    std::wstring expanded;
    std::vector<Control> controls;
    std::vector<Device> devices;  // in the user's order
    Labels text;
    bool light = false;           // follows the taskbar theme
    fluent::Backdrop backdrop = fluent::Backdrop::Mica;
};
// Expand: a device was opened or closed (send controls for Expanded() with Update). Control: a control was
// changed (`id`, `value`: toggle 0/1, the new value, or the option index). Preview: something is being dragged.
enum class Command { Refresh, Settings, History, DesktopSettings, Expand, Control, Preview };
// `key` is the device concerned.
using Handler = std::function<void(Command cmd, const std::wstring& key, int id, float value)>;

// Shows the panel next to `anchor` (the clicked strip or the cursor), on that monitor.
// Returns false where the backdrop is not available (before Windows 11 22H2).
bool Show(HINSTANCE inst, const RECT& anchor, const Model& model, Handler handler);
void Update(const Model& model);  // new readings or settings while it is open
void Hide();
bool Visible();
std::wstring Expanded();        // the device whose controls the panel shows
std::wstring WidgetExpanded();  // the same for the desktop widget
// True for a short moment after the panel closed because it lost focus: a click on the strip that
// caused it should not reopen it.
bool JustClosed();

// ---- the desktop widget -----------------------------------------------------------------------
// The same panel as a window that stays on the desktop: drag it anywhere, pick one of a few fixed sizes.
// It never takes focus, so Mica cannot be used (Windows draws it flat grey for a window that is not
// active); model.backdrop should be Glass, Frosted or Solid. A right click sends Command::DesktopSettings.
constexpr int kWidgetSizes = 5;  // Small, Medium, Large, Extra large, Huge: 75%, 100%, 125%, 150%, 200%
struct WidgetOptions {
    bool hasPosition = false;  // false: put it on the second monitor (or in the corner of the only one)
    int x = 0, y = 0;          // screen position of its top-left corner
    int size = 1;              // 0 .. kWidgetSizes - 1
    bool onTop = false;        // above other windows; otherwise it is an ordinary window that stays where it is
    bool locked = false;       // cannot be dragged
    std::function<void(int x, int y)> moved;  // after the user dropped it
};
bool ShowWidget(HINSTANCE inst, const Model& model, Handler handler, const WidgetOptions& options);
void UpdateWidget(const Model& model, const WidgetOptions& options);  // readings, theme, size, position
void HideWidget();
bool WidgetVisible();
}
