// PS5Upload Play Xbox - Xbox controller to Play Room input bridge.
// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

#include "../../../play/src/core/proto.hpp"

#include <cstdint>

namespace ps5upload::xbox
{
// This is the platform-neutral subset of Windows.Gaming.Input::GamepadReading.
// Keeping it independent of WinRT makes the controller mapping testable on a host machine.
struct GamepadReading
{
    std::uint64_t buttons = 0;
    double left_trigger = 0;
    double right_trigger = 0;
    double left_x = 0;
    double left_y = 0;
    double right_x = 0;
    double right_y = 0;
};

// Values intentionally match Windows.Gaming.Input.GamepadButtons. The UWP adapter casts its
// reading directly to this enum, while tests can construct a reading without Windows headers.
enum class GamepadButton : std::uint64_t
{
    menu = 0x00000001,
    view = 0x00000002,
    a = 0x00000004,
    b = 0x00000008,
    x = 0x00000010,
    y = 0x00000020,
    dpad_up = 0x00000040,
    dpad_down = 0x00000080,
    dpad_left = 0x00000100,
    dpad_right = 0x00000200,
    left_shoulder = 0x00000400,
    right_shoulder = 0x00000800,
    left_thumbstick = 0x00001000,
    right_thumbstick = 0x00002000,
};

bool pressed(const GamepadReading &reading, GamepadButton button) noexcept;

// Maps the physical positions on an Xbox controller to the corresponding DualSense buttons.
// Xbox A/B/X/Y become Cross/Circle/Square/Triangle. View and Menu map to Create and Options.
play::proto::PadState to_pad_state(const GamepadReading &reading) noexcept;

// A console-level Xbox button is reserved by the OS. Holding View + Menu is the reliable PS
// shortcut in this app; it is consumed and never sent as Create + Options to the game.
bool wants_ps_button(const GamepadReading &reading) noexcept;

// A UWP Gamepad accepts motor values in [0, 1]. This preserves the Play Room's two rumble motors.
struct Vibration
{
    double left_motor = 0;
    double right_motor = 0;
};
Vibration to_vibration(std::uint8_t left, std::uint8_t right) noexcept;
} // namespace ps5upload::xbox
