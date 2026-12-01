// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

#include "MainPage.g.h"
#include "RoomSession.h"

namespace winrt::PS5UploadPlayXbox::implementation
{
struct MainPage : MainPageT<MainPage>
{
    MainPage();
    void Connect_Click(winrt::Windows::Foundation::IInspectable const &,
                       winrt::Windows::UI::Xaml::RoutedEventArgs const &);

  private:
    RoomSession session_;
};
} // namespace winrt::PS5UploadPlayXbox::implementation

namespace winrt::PS5UploadPlayXbox::factory_implementation
{
struct MainPage : MainPageT<MainPage, implementation::MainPage> {};
}
