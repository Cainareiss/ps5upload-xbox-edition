// PS5Upload Play Xbox - bounded low-latency media queues.
// SPDX-License-Identifier: GPL-3.0-or-later
#include "ps5upload_xbox/media_queue.hpp"

namespace ps5upload::xbox::media
{
void Queue::begin(bool hevc) noexcept
{
    hevc_ = hevc;
    needs_keyframe_ = true;
    video_.clear();
    audio_.clear();
    dropped_video_ = 0;
}

void Queue::end() noexcept
{
    video_.clear();
    audio_.clear();
    needs_keyframe_ = true;
}

void Queue::push(const session::PacketView &packet)
{
    if (!packet.payload && packet.size)
        return;
    if (packet.kind == session::PacketKind::video_header)
    {
        needs_keyframe_ = true;
        return;
    }
    if (packet.kind == session::PacketKind::video || packet.kind == session::PacketKind::timed_video)
    {
        // The decoder decides whether this access unit is a keyframe. Until it does, keep the
        // newest unit only; it avoids showing seconds-old frames after a network stall.
        if (video_.size() == 3)
        {
            video_.pop_front();
            ++dropped_video_;
        }
        video_.push_back({std::vector<std::uint8_t>(packet.payload, packet.payload + packet.size), packet.engine_time_us});
        return;
    }
    if (packet.kind == session::PacketKind::audio)
    {
        if (audio_.size() == 24)
            audio_.pop_front();
        audio_.emplace_back(packet.audio_index, std::vector<std::uint8_t>(packet.payload, packet.payload + packet.size));
    }
}

bool Queue::pop_video(VideoUnit &out)
{
    if (video_.empty())
        return false;
    out = std::move(video_.front());
    video_.pop_front();
    return true;
}

bool Queue::pop_audio(std::vector<std::uint8_t> &out, std::uint16_t &index)
{
    if (audio_.empty())
        return false;
    index = audio_.front().first;
    out = std::move(audio_.front().second);
    audio_.pop_front();
    return true;
}
} // namespace ps5upload::xbox::media
