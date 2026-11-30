#pragma once
// The controls the click panel and the desktop widget show for an opened device.
#include <string>
#include <vector>
#include "devices.h"
#include "flyout.h"

namespace controls {

constexpr int kHistory = 1;  // "Battery history": handled by the app

std::vector<flyout::Control> Build(const DeviceStatus& device, const std::wstring& displayName);

// A device was opened: ask it for anything that has to come from the hardware.
void Opened(const DeviceStatus& device);

// Applies a changed control. `preview`: a slider still being dragged. Returns true if the controls should be
// read again.
bool Apply(const DeviceStatus& device, const std::wstring& displayName, int id, float value, bool preview);

}  // namespace controls
