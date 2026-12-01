// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

#include "ps5upload_xbox/input_bridge.hpp"
#include "ps5upload_xbox/media_queue.hpp"
#include "ps5upload_xbox/session_protocol.hpp"

#include <functional>
#include <string>

#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Networking.Sockets.h>

namespace PS5UploadPlayXbox
{
class RoomSession final
{
  public:
    using StatusHandler = std::function<void(std::wstring_view)>;

    void SetStatusHandler(StatusHandler handler) { status_ = std::move(handler); }
    bool Connected() const noexcept { return connected_; }
    ps5upload::xbox::media::Queue &Media() noexcept { return media_; }

    winrt::Windows::Foundation::IAsyncAction ConnectAsync(std::wstring host, uint16_t port,
                                                           ps5upload::xbox::session::JoinRequest request);
    winrt::Windows::Foundation::IAsyncAction SendPadAsync(const play::proto::PadState &state);
    void Disconnect() noexcept;

  private:
    void OnMessage(winrt::Windows::Networking::Sockets::MessageWebSocket const &sender,
                   winrt::Windows::Networking::Sockets::MessageWebSocketMessageReceivedEventArgs const &args);
    void Say(std::wstring_view text) const;

    winrt::Windows::Networking::Sockets::MessageWebSocket socket_{nullptr};
    winrt::Windows::Networking::Sockets::MessageWebSocket::MessageReceived_revoker receive_;
    ps5upload::xbox::media::Queue media_;
    StatusHandler status_;
    uint32_t sequence_ = 0;
    bool connected_ = false;
};
} // namespace PS5UploadPlayXbox
