#include "App.h"

#include <algorithm>
#include <memory>

#include "ConfigScreen.h"
#include "MainMenuScreen.h"
#include "MessageScreen.h"
#include "Screen.h"

namespace
{
    constexpr float kDefaultVolume = 0.5f;
    constexpr Color kBackgroundColor{30, 16, 24, 255};
}

App::App(int width, int height)
    : screenWidth(width),
      screenHeight(height),
      shouldClose(false),
      masterVolume(kDefaultVolume)
{
    InitWindow(screenWidth, screenHeight, "NecroSlash");
    InitAudioDevice();
    SetTargetFPS(60);
    SetMasterVolume(masterVolume);

    ShowMainMenu();
}

App::~App()
{
    currentScreen.reset();
    CloseAudioDevice();
    CloseWindow();
}

void App::Run()
{
    while (!WindowShouldClose() && !shouldClose)
    {
        ProcessFrame();
    }
}

void App::ShowMainMenu()
{
    ChangeScreen(std::make_unique<MainMenuScreen>(*this));
}

void App::ShowConfigScreen()
{
    ChangeScreen(std::make_unique<ConfigScreen>(*this));
}

void App::ShowMessageScreen(const std::string& title, const std::string& message)
{
    ChangeScreen(std::make_unique<MessageScreen>(*this, title, message));
}

Vector2 App::GetWindowSize() const
{
    return {static_cast<float>(GetScreenWidth()), static_cast<float>(GetScreenHeight())};
}

float App::GetVolume() const
{
    return masterVolume;
}

void App::SetVolume(float volume)
{
    // Manual clamp for C++14 compatibility
    if (volume < 0.0f)
        masterVolume = 0.0f;
    else if (volume > 1.0f)
        masterVolume = 1.0f;
    else
        masterVolume = volume;
    SetMasterVolume(masterVolume);
}

void App::RequestClose()
{
    shouldClose = true;
}

void App::ChangeScreen(std::unique_ptr<Screen> nextScreen)
{
    currentScreen = std::move(nextScreen);
}

void App::ProcessFrame()
{
    if (currentScreen != nullptr)
    {
        currentScreen->Update();
    }

    BeginDrawing();
    ClearBackground(kBackgroundColor);

    if (currentScreen != nullptr)
    {
        currentScreen->Draw();
    }

    EndDrawing();
}
