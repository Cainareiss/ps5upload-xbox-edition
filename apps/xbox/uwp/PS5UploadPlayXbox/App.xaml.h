// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
#include "App.g.h"
namespace winrt::PS5UploadPlayXbox::implementation
{
struct App : AppT<App>
{
    App();
    void OnLaunched(winrt::Windows::UI::Xaml::LaunchActivatedEventArgs const &);
};
}
namespace winrt::PS5UploadPlayXbox::factory_implementation
{
struct App : AppT<App, implementation::App> {};
}
