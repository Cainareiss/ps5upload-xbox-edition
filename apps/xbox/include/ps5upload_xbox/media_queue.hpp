// PS5Upload Play Xbox - bounded low-latency media queues.
// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

#include "session_protocol.hpp"

#include <cstddef>
#include <cstdint>
#include <deque>
#include <vector>

namespace ps5upload::xbox::media
{
struct VideoUnit
{
    std::vector<std::uint8_t> bytes;
    std::uint64_t engine_time_us = 0;
};

// Keeps latency bounded. Before a decoder has a clean keyframe, all delta frames are dropped and
// `needs_keyframe()` tells the transport to request one at its normal one-second rate limit.
class Queue
{
  public:
    void begin(bool hevc) noexcept;
    void end() noexcept;
    void push(const session::PacketView &packet);
    bool pop_video(VideoUnit &out);
    bool pop_audio(std::vector<std::uint8_t> &out, std::uint16_t &index);
    bool needs_keyframe() const noexcept { return needs_keyframe_; }
    bool hevc() const noexcept { return hevc_; }
    std::size_t dropped_video() const noexcept { return dropped_video_; }

  private:
    bool hevc_ = false, needs_keyframe_ = true;
    std::deque<VideoUnit> video_;
    std::vector<std::uint8_t> video_header_;
    std::deque<std::pair<std::uint16_t, std::vector<std::uint8_t>>> audio_;
    std::size_t dropped_video_ = 0;
};
} // namespace ps5upload::xbox::media
