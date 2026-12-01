// PS5Upload Play Xbox - small, portable Play Room wire helpers.
// SPDX-License-Identifier: GPL-3.0-or-later
#include "ps5upload_xbox/session_protocol.hpp"

#include <cctype>
#include <cstring>

namespace ps5upload::xbox::session
{
namespace
{
constexpr char kCodeAlphabet[] = "ABCDEFGHJKMNPQRSTUVWXYZ23456789";

bool valid_code(const std::string &input, char out[7]) noexcept
{
    int written = 0;
    for (const unsigned char raw : input)
    {
        if (raw == '-' || raw == ' ')
            continue;
        const char c = static_cast<char>(std::toupper(raw));
        if (!std::strchr(kCodeAlphabet, c) || written == 6)
            return false;
        out[written++] = c;
    }
    out[written] = 0;
    return written == 6;
}

bool json_string(const std::string &input, std::string &out) noexcept
{
    for (const unsigned char c : input)
    {
        if (c < 0x20)
            return false;
        switch (c)
        {
        case '\\': out += "\\\\"; break;
        case '\"': out += "\\\""; break;
        default: out.push_back(static_cast<char>(c)); break;
        }
    }
    return true;
}

void put_le16(std::vector<std::uint8_t> &out, std::uint16_t value)
{
    out.push_back(static_cast<std::uint8_t>(value));
    out.push_back(static_cast<std::uint8_t>(value >> 8));
}

void put_le32(std::vector<std::uint8_t> &out, std::uint32_t value)
{
    for (int i = 0; i < 4; ++i)
        out.push_back(static_cast<std::uint8_t>(value >> (i * 8)));
}
} // namespace

bool make_hello(const JoinRequest &request, std::string &out, std::string &error) noexcept
{
    char code[7];
    if (!valid_code(request.code, code))
    {
        error = "O código da sala precisa ter seis caracteres.";
        return false;
    }
    if (request.name.empty() || request.name.size() > 40 || request.version.empty() || request.version.size() > 24)
    {
        error = "Nome ou versão inválidos.";
        return false;
    }
    std::string name, version;
    if (!json_string(request.name, name) || !json_string(request.version, version))
    {
        error = "O nome contém um caractere não aceito.";
        return false;
    }
    out = "{\"hello\":{\"code\":\"" + std::string(code) + "\",\"name\":\"" + name +
          "\",\"remember\":true,\"client\":{\"kind\":\"xbox\",\"app\":\"play\",\"v\":\"" + version +
          "\",\"caps\":{\"hevc\":" + (request.hevc ? "true" : "false") + ",\"main10\":" +
          (request.main10 ? "true" : "false") + ",\"raw_pad\":true,\"timing\":true}}}}";
    error.clear();
    return true;
}

std::vector<std::uint8_t> make_pad_frame(std::uint32_t sequence, const play::proto::PadState &state) noexcept
{
    const std::uint8_t touches = state.touches > 2 ? 2 : state.touches;
    std::vector<std::uint8_t> out;
    out.reserve(16 + static_cast<std::size_t>(touches) * 5);
    out.push_back(0x01);
    put_le32(out, sequence);
    put_le32(out, state.buttons & ~play::proto::pad::kIntercepted);
    out.insert(out.end(), {state.lx, state.ly, state.rx, state.ry, state.l2, state.r2, touches});
    for (std::uint8_t i = 0; i < touches; ++i)
    {
        out.push_back(state.touch[i].id);
        put_le16(out, state.touch[i].x);
        put_le16(out, state.touch[i].y);
    }
    return out;
}

PacketView parse_media_packet(const std::uint8_t *bytes, std::size_t size) noexcept
{
    if (!bytes || size == 0)
        return {};
    PacketView result;
    switch (bytes[0])
    {
    case 0: result.kind = PacketKind::video_header; result.payload = bytes + 1; result.size = size - 1; break;
    case 1: result.kind = PacketKind::video; result.payload = bytes + 1; result.size = size - 1; break;
    case 3: result.kind = PacketKind::audio_header; result.payload = bytes + 1; result.size = size - 1; break;
    case 4:
        if (size < 4) return {};
        result.kind = PacketKind::audio;
        result.audio_index = static_cast<std::uint16_t>(bytes[1] << 8 | bytes[2]);
        result.payload = bytes + 3;
        result.size = size - 3;
        break;
    case 7:
        if (size < 10) return {};
        result.kind = PacketKind::timed_video;
        for (int i = 0; i < 8; ++i)
            result.engine_time_us = result.engine_time_us << 8 | bytes[1 + i];
        result.payload = bytes + 9;
        result.size = size - 9;
        break;
    default: return {};
    }
    return result;
}
} // namespace ps5upload::xbox::session
