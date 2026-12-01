// SPDX-License-Identifier: GPL-3.0-or-later
#include "pch.h"
#include "MainPage.xaml.h"

#include "GamepadAdapter.h"

using namespace winrt;
using namespace Windows::UI::Xaml;

namespace winrt::PS5UploadPlayXbox::implementation
{
MainPage::MainPage()
{
    InitializeComponent();
    session_.SetStatusHandler([this](std::wstring_view status) { StatusText().Text(hstring{status}); });
}

void MainPage::Connect_Click(Windows::Foundation::IInspectable const &, RoutedEventArgs const &)
{
    uint16_t port = 19113;
    try { port = static_cast<uint16_t>(std::stoi(std::wstring{PortBox().Text()})); }
    catch (...) { StatusText().Text(L"A porta precisa ser um número entre 1 e 65535."); return; }
    if (port == 0) { StatusText().Text(L"A porta precisa ser um número entre 1 e 65535."); return; }

    ps5upload::xbox::session::JoinRequest request;
    request.code = to_string(CodeBox().Text());
    request.name = to_string(NameBox().Text());
    (void)session_.ConnectAsync(std::wstring{HostBox().Text().c_str()}, port, std::move(request));
}
} // namespace winrt::PS5UploadPlayXbox::implementation
