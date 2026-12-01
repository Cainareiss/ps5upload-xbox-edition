// SPDX-License-Identifier: GPL-3.0-or-later
#include "ps5upload_xbox/input_bridge.hpp"

#include <cassert>
#include <cmath>

using ps5upload::xbox::GamepadButton;
using ps5upload::xbox::GamepadReading;

constexpr std::uint64_t b(GamepadButton button)
{
    return static_cast<std::uint64_t>(button);
}

int main()
{
    GamepadReading reading;
    reading.buttons = b(GamepadButton::a) | b(GamepadButton::x) | b(GamepadButton::view);
    reading.left_x = -1.0;
    reading.left_y = 1.0;
    reading.right_x = 1.0;
    reading.right_y = -1.0;
    reading.left_trigger = 0.5;
    reading.right_trigger = 1.0;
    const auto pad = ps5upload::xbox::to_pad_state(reading);
    using namespace play::proto::pad;
    assert((pad.buttons & kCross) != 0);
    assert((pad.buttons & kSquare) != 0);
    assert((pad.buttons & kCreate) != 0);
    assert(pad.lx == 0 && pad.ly == 0 && pad.rx == 255 && pad.ry == 255);
    assert(pad.l2 == 128 && pad.r2 == 255);

    reading.buttons = b(GamepadButton::view) | b(GamepadButton::menu);
    assert(ps5upload::xbox::wants_ps_button(reading));
    const auto shortcut = ps5upload::xbox::to_pad_state(reading);
    assert((shortcut.buttons & (kCreate | kOptions)) == 0);

    const auto vibration = ps5upload::xbox::to_vibration(128, 255);
    assert(std::abs(vibration.left_motor - 128.0 / 255.0) < 0.0001);
    assert(vibration.right_motor == 1.0);
}
