// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

#include "ps5upload_xbox/input_bridge.hpp"

namespace PS5UploadPlayXbox
{
// The UWP layer is deliberately thin: all protocol mapping stays in input_bridge, which is tested
// on Linux and reused by the native Xbox executable.
class GamepadAdapter final
{
  public:
    static ps5upload::xbox::GamepadReading Read();
    static void SetVibration(const ps5upload::xbox::Vibration &vibration);
};
} // namespace PS5UploadPlayXbox
