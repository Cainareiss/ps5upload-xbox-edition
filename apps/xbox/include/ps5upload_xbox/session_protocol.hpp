// PS5Upload Play Xbox - small, portable Play Room wire helpers.
// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

#include "../../../play/src/core/proto.hpp"

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace ps5upload::xbox::session
{
struct JoinRequest
{
    std::string code;
    std::string name;
    std::string version = "0.1.0";
    bool hevc = false;
    bool main10 = false;
};

// Produces the same guest hello shape as PS5Upload Play for a direct, code-based join.
// The first Xbox milestone deliberately uses direct LAN joins; hub lobby and WebRTC signalling are
// added by the transport milestone rather than silently falling back to a browser.
bool make_hello(const JoinRequest &request, std::string &out, std::string &error) noexcept;

// Serializes the exact Play Room controller binary frame:
// [0x01][sequence LE][buttons LE][lx ly rx ry l2 r2][touches]...
std::vector<std::uint8_t> make_pad_frame(std::uint32_t sequence, const play::proto::PadState &state) noexcept;

enum class PacketKind : std::uint8_t
{
    invalid,
    video_header,
    video,
    timed_video,
    audio_header,
    audio,
};

struct PacketView
{
    PacketKind kind = PacketKind::invalid;
    const std::uint8_t *payload = nullptr;
    std::size_t size = 0;
    std::uint16_t audio_index = 0;
    std::uint64_t engine_time_us = 0;
};

// Parses the media packets emitted by the existing Guest session. The caller owns `bytes` and
// keeps it alive while using the returned view.
PacketView parse_media_packet(const std::uint8_t *bytes, std::size_t size) noexcept;
} // namespace ps5upload::xbox::session
