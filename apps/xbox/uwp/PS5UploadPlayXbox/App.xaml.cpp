// SPDX-License-Identifier: GPL-3.0-or-later
#include "pch.h"
#include "App.xaml.h"
#include "MainPage.xaml.h"
using namespace winrt;
using namespace Windows::UI::Xaml;
namespace winrt::PS5UploadPlayXbox::implementation
{
App::App() { InitializeComponent(); }
void App::OnLaunched(LaunchActivatedEventArgs const &)
{
    Window window = Window::Current();
    if (!window.Content()) window.Content(make<MainPage>());
    window.Activate();
}
}
