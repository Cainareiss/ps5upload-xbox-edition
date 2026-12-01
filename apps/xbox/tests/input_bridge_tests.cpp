// SPDX-License-Identifier: GPL-3.0-or-later
#include "ps5upload_xbox/input_bridge.hpp"
#include "ps5upload_xbox/media_queue.hpp"
#include "ps5upload_xbox/session_protocol.hpp"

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

    std::string hello, error;
    // Five non-separator characters must not open a session.
    assert(!ps5upload::xbox::session::make_hello({"ab c-23", "Cainã"}, hello, error));
    assert(ps5upload::xbox::session::make_hello({"ab c-234", "Cainã"}, hello, error));
    assert(hello.find("\"kind\":\"xbox\"") != std::string::npos);

    const auto frame = ps5upload::xbox::session::make_pad_frame(0x11223344, pad);
    assert(frame.size() == 16 && frame[0] == 1);
    assert(frame[1] == 0x44 && frame[4] == 0x11);
    const std::uint8_t packet[] = {7, 0, 0, 0, 0, 0, 0, 0, 42, 9, 8};
    const auto parsed = ps5upload::xbox::session::parse_media_packet(packet, sizeof packet);
    assert(parsed.kind == ps5upload::xbox::session::PacketKind::timed_video);
    assert(parsed.engine_time_us == 42 && parsed.size == 2 && parsed.payload[0] == 9);

    ps5upload::xbox::media::Queue queue;
    queue.begin(true);
    queue.push(parsed);
    ps5upload::xbox::media::VideoUnit video;
    assert(!queue.pop_video(video));
    using namespace ps5upload::xbox::session;
    for (bool hevc : {false, true})
    {
        queue.begin(hevc);
        const std::uint8_t header[] = {0, 0, 1, 0x67};
        const std::uint8_t key[] = {0, 0, 0, 1, static_cast<std::uint8_t>(hevc ? 38 : 0x65)};
        queue.push({PacketKind::video_header, header, sizeof header});
        queue.push({PacketKind::timed_video, key, sizeof key, 0, 42});
        assert(queue.pop_video(video) && video.engine_time_us == 42);
        assert(video.bytes.size() == sizeof header + sizeof key && video.bytes[3] == header[3]);
        for (int i = 0; i < 4; ++i)
            queue.push(parsed);
        assert(queue.needs_keyframe() && !queue.pop_video(video));
        queue.push({PacketKind::video, key, sizeof key});
        assert(queue.pop_video(video) && !queue.needs_keyframe());
    }
}
