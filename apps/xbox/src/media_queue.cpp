// PS5Upload Play Xbox - bounded low-latency media queues.
// SPDX-License-Identifier: GPL-3.0-or-later
#include "ps5upload_xbox/media_queue.hpp"

namespace ps5upload::xbox::media
{
// Inspect Annex B access units using the same random-access NAL types as Play.
static bool random_access(const session::PacketView &packet, bool hevc)
{
    const auto *data = packet.payload;
    for (std::size_t i = 3; i < packet.size; ++i)
    {
        if (data[i - 3] || data[i - 2] || data[i - 1] != 1)
            continue;
        if (!hevc && (data[i] & 31) == 5)
            return true;
        const auto type = (data[i] >> 1) & 63;
        if (hevc && type >= 16 && type <= 21)
            return true;
    }
    return false;
}

void Queue::begin(bool hevc) noexcept
{
    hevc_ = hevc;
    needs_keyframe_ = true;
    video_.clear();
    audio_.clear();
    dropped_video_ = 0;
    video_header_.clear();
}

void Queue::end() noexcept
{
    video_header_.clear();
    video_.clear();
    audio_.clear();
    needs_keyframe_ = true;
}

void Queue::push(const session::PacketView &packet)
{
    if (!packet.payload || !packet.size)
        return;
    if (packet.kind == session::PacketKind::video_header)
    {
        video_header_.assign(packet.payload, packet.payload + packet.size);
        video_.clear();
        needs_keyframe_ = true;
        return;
    }
    if (packet.kind == session::PacketKind::video || packet.kind == session::PacketKind::timed_video)
    {
        if (video_.size() == 3)
        {
            dropped_video_ += video_.size();
            video_.clear();
            needs_keyframe_ = true;
        }
        if (needs_keyframe_ && !random_access(packet, hevc_))
        {
            ++dropped_video_;
            return;
        }
        VideoUnit unit{{}, packet.engine_time_us};
        if (needs_keyframe_)
            unit.bytes = video_header_;
        unit.bytes.insert(unit.bytes.end(), packet.payload, packet.payload + packet.size);
        video_.push_back(std::move(unit));
        needs_keyframe_ = false;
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
