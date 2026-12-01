// SPDX-License-Identifier: GPL-3.0-or-later
#include "GamepadAdapter.h"

#include <winrt/Windows.Gaming.Input.h>

namespace PS5UploadPlayXbox
{
ps5upload::xbox::GamepadReading GamepadAdapter::Read()
{
    using namespace winrt::Windows::Gaming::Input;
    const auto pads = Gamepad::Gamepads();
    if (pads.Size() == 0)
        return {};
    const auto state = pads.GetAt(0).GetCurrentReading();
    return {static_cast<std::uint64_t>(state.Buttons()), state.LeftTrigger(), state.RightTrigger(),
            state.LeftThumbstickX(), state.LeftThumbstickY(), state.RightThumbstickX(), state.RightThumbstickY()};
}

void GamepadAdapter::SetVibration(const ps5upload::xbox::Vibration &vibration)
{
    using namespace winrt::Windows::Gaming::Input;
    const auto pads = Gamepad::Gamepads();
    if (pads.Size() == 0)
        return;
    GamepadVibration out{};
    out.LeftMotor = vibration.left_motor;
    out.RightMotor = vibration.right_motor;
    pads.GetAt(0).Vibration(out);
}
} // namespace PS5UploadPlayXbox
