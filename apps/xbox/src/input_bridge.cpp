// PS5Upload Play Xbox - Xbox controller to Play Room input bridge.
// SPDX-License-Identifier: GPL-3.0-or-later
#include "ps5upload_xbox/input_bridge.hpp"

#include <algorithm>
#include <cmath>

namespace ps5upload::xbox
{
namespace
{
constexpr std::uint64_t bit(GamepadButton button) noexcept
{
    return static_cast<std::uint64_t>(button);
}

std::uint8_t axis(double value, bool invert = false) noexcept
{
    value = std::clamp(value, -1.0, 1.0);
    if (invert)
        value = -value;
    return static_cast<std::uint8_t>(std::lround((value + 1.0) * 127.5));
}

std::uint8_t trigger(double value) noexcept
{
    return static_cast<std::uint8_t>(std::lround(std::clamp(value, 0.0, 1.0) * 255.0));
}
} // namespace

bool pressed(const GamepadReading &reading, GamepadButton button) noexcept
{
    return (reading.buttons & bit(button)) != 0;
}

bool wants_ps_button(const GamepadReading &reading) noexcept
{
    return pressed(reading, GamepadButton::view) && pressed(reading, GamepadButton::menu);
}

play::proto::PadState to_pad_state(const GamepadReading &reading) noexcept
{
    using namespace play::proto::pad;
    play::proto::PadState state;

    if (pressed(reading, GamepadButton::a)) state.buttons |= kCross;
    if (pressed(reading, GamepadButton::b)) state.buttons |= kCircle;
    if (pressed(reading, GamepadButton::x)) state.buttons |= kSquare;
    if (pressed(reading, GamepadButton::y)) state.buttons |= kTriangle;
    if (pressed(reading, GamepadButton::dpad_up)) state.buttons |= kUp;
    if (pressed(reading, GamepadButton::dpad_down)) state.buttons |= kDown;
    if (pressed(reading, GamepadButton::dpad_left)) state.buttons |= kLeft;
    if (pressed(reading, GamepadButton::dpad_right)) state.buttons |= kRight;
    if (pressed(reading, GamepadButton::left_shoulder)) state.buttons |= kL1;
    if (pressed(reading, GamepadButton::right_shoulder)) state.buttons |= kR1;
    if (pressed(reading, GamepadButton::left_thumbstick)) state.buttons |= kL3;
    if (pressed(reading, GamepadButton::right_thumbstick)) state.buttons |= kR3;

    if (!wants_ps_button(reading))
    {
        if (pressed(reading, GamepadButton::view)) state.buttons |= kCreate;
        if (pressed(reading, GamepadButton::menu)) state.buttons |= kOptions;
    }
    state.lx = axis(reading.left_x);
    state.ly = axis(reading.left_y, true);
    state.rx = axis(reading.right_x);
    state.ry = axis(reading.right_y, true);
    state.l2 = trigger(reading.left_trigger);
    state.r2 = trigger(reading.right_trigger);
    return state;
}

Vibration to_vibration(std::uint8_t left, std::uint8_t right) noexcept
{
    return {static_cast<double>(left) / 255.0, static_cast<double>(right) / 255.0};
}
} // namespace ps5upload::xbox
