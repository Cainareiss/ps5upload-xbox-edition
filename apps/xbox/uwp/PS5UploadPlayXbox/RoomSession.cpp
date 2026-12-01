// SPDX-License-Identifier: GPL-3.0-or-later
#include "RoomSession.h"

#include <winrt/Windows.Networking.h>
#include <winrt/Windows.Storage.Streams.h>

using namespace winrt;
using namespace Windows::Foundation;
using namespace Windows::Networking;
using namespace Windows::Networking::Sockets;
using namespace Windows::Storage::Streams;

namespace PS5UploadPlayXbox
{
void RoomSession::Say(std::wstring_view text) const
{
    if (status_)
        status_(text);
}

IAsyncAction RoomSession::ConnectAsync(std::wstring host, uint16_t port, ps5upload::xbox::session::JoinRequest request)
{
    Disconnect();
    std::string hello, error;
    if (!ps5upload::xbox::session::make_hello(request, hello, error))
    {
        Say(to_hstring(error));
        co_return;
    }

    try
    {
        Say(L"Conectando à sala…");
        socket_ = MessageWebSocket{};
        receive_ = socket_.MessageReceived(auto_revoke, {this, &RoomSession::OnMessage});
        socket_.Control().MessageType(SocketMessageType::Utf8);
        const auto uri = Uri{L"ws://" + host + L":" + std::to_wstring(port) + L"/api/join/ws"};
        co_await socket_.ConnectAsync(uri);

        DataWriter writer{socket_.OutputStream()};
        writer.WriteString(to_hstring(hello));
        co_await writer.StoreAsync();
        writer.DetachStream();
        connected_ = true;
        Say(L"Pedido enviado. Aguardando o anfitrião…");
    }
    catch (hresult_error const &failure)
    {
        Disconnect();
        Say(L"Não foi possível conectar: " + failure.message());
    }
}

IAsyncAction RoomSession::SendPadAsync(const play::proto::PadState &state)
{
    if (!connected_ || !socket_)
        co_return;
    try
    {
        const auto frame = ps5upload::xbox::session::make_pad_frame(sequence_++, state);
        socket_.Control().MessageType(SocketMessageType::Binary);
        DataWriter writer{socket_.OutputStream()};
        writer.WriteBytes(array_view<uint8_t const>{frame});
        co_await writer.StoreAsync();
        writer.DetachStream();
    }
    catch (hresult_error const &)
    {
        Disconnect();
        Say(L"A conexão da sala foi perdida.");
    }
}

void RoomSession::OnMessage(MessageWebSocket const &, MessageWebSocketMessageReceivedEventArgs const &args)
{
    const auto reader = args.GetDataReader();
    if (args.MessageType() == SocketMessageType::Utf8)
    {
        const auto text = reader.ReadString(reader.UnconsumedBufferLength());
        if (text.find(L"\"stage\":\"joined\"") != std::wstring::npos)
            Say(L"Conectado. Escolha seu jogador na tela do PS5.");
        else if (text.find(L"\"stage\":\"asking\"") != std::wstring::npos)
            Say(L"Aguardando aprovação do anfitrião…");
        else if (text.find(L"\"stage\":\"refused\"") != std::wstring::npos)
            Say(L"O anfitrião recusou a entrada.");
        return;
    }

    std::vector<uint8_t> bytes(reader.UnconsumedBufferLength());
    reader.ReadBytes(bytes);
    const auto packet = ps5upload::xbox::session::parse_media_packet(bytes.data(), bytes.size());
    if (packet.kind == ps5upload::xbox::session::PacketKind::video_header)
        media_.begin(false); // The decoder refines codec after parsing its parameter sets.
    media_.push(packet);
}

void RoomSession::Disconnect() noexcept
{
    connected_ = false;
    media_.end();
    receive_.revoke();
    if (socket_)
        socket_.Close();
    socket_ = nullptr;
}
} // namespace PS5UploadPlayXbox
