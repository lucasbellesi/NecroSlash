#include "MainMenuScreen.h"

#include "App.h"

namespace
{
    constexpr float kButtonWidth = 260.0f;
    constexpr float kButtonHeight = 58.0f;
    constexpr float kButtonSpacing = 22.0f;
    constexpr float kTitleFontSize = 54.0f;
    constexpr float kTitleSpacing = 2.0f;
    const Color kTitleColor{255, 232, 179, 255};
    const Color kFallbackBackgroundColor{30, 16, 24, 255};
    const char* kTitleText = "NECROSLASH";
    const char* kBackgroundTexturePath = "assets/menu_background.png";
    const char* kBackgroundMusicPath = "assets/menu_music_loop.wav";
}

MainMenuScreen::MainMenuScreen(App& appInstance)
    : Screen(appInstance)
{
    buttons[0] = Button({}, "NEW GAME");
    buttons[1] = Button({}, "CONFIG");
    buttons[2] = Button({}, "INFO");
    buttons[3] = Button({}, "EXIT");

    if (FileExists(kBackgroundTexturePath))
    {
        backgroundTexture = LoadTexture(kBackgroundTexturePath);
        hasBackgroundTexture = backgroundTexture.id != 0;

        if (!hasBackgroundTexture)
        {
            TraceLog(LOG_WARNING, "Failed to load menu background texture: %s", kBackgroundTexturePath);
        }
    }
    else
    {
        TraceLog(LOG_WARNING, "Menu background texture not found: %s", kBackgroundTexturePath);
    }

    if (FileExists(kBackgroundMusicPath))
    {
        backgroundMusic = LoadMusicStream(kBackgroundMusicPath);
        hasBackgroundMusic = backgroundMusic.ctxData != nullptr || backgroundMusic.stream.buffer != nullptr;

        if (hasBackgroundMusic)
        {
            backgroundMusic.looping = true;
            PlayMusicStream(backgroundMusic);
        }
        else
        {
            TraceLog(LOG_WARNING, "Failed to load menu music stream: %s", kBackgroundMusicPath);
        }
    }
    else
    {
        TraceLog(LOG_WARNING, "Menu music file not found: %s", kBackgroundMusicPath);
    }
}

MainMenuScreen::~MainMenuScreen()
{
    if (hasBackgroundTexture)
    {
        UnloadTexture(backgroundTexture);
    }

    if (hasBackgroundMusic)
    {
        StopMusicStream(backgroundMusic);
        UnloadMusicStream(backgroundMusic);
    }
}

void MainMenuScreen::Update()
{
    if (hasBackgroundMusic)
    {
        UpdateMusicStream(backgroundMusic);
    }

    UpdateLayout();

    if (buttons[0].Update())
    {
        app.ShowMessageScreen("NEW GAME", "WIP");
        return;
    }

    if (buttons[1].Update())
    {
        app.ShowConfigScreen();
        return;
    }

    if (buttons[2].Update())
    {
        app.ShowMessageScreen("INFO", "PROGRAMADO POR EL EQUIPO 24 DE PROGRAMACION 2 DE LA UTN FRGP");
        return;
    }

    if (buttons[3].Update())
    {
        app.RequestClose();
    }
}

void MainMenuScreen::Draw() const
{
    const Vector2 windowSize = app.GetWindowSize();

    if (hasBackgroundTexture)
    {
        const Rectangle source{0.0f, 0.0f, static_cast<float>(backgroundTexture.width), static_cast<float>(backgroundTexture.height)};
        const Rectangle destination{0.0f, 0.0f, windowSize.x, windowSize.y};
        DrawTexturePro(backgroundTexture, source, destination, {0.0f, 0.0f}, 0.0f, WHITE);
    }
    else
    {
        DrawRectangle(0, 0, static_cast<int>(windowSize.x), static_cast<int>(windowSize.y), kFallbackBackgroundColor);
    }

    const Font font = GetFontDefault();
    const Vector2 titleSize = MeasureTextEx(font, kTitleText, kTitleFontSize, kTitleSpacing);
    const Vector2 titlePosition{
        windowSize.x * 0.5f - titleSize.x * 0.5f,
        windowSize.y * 0.22f - titleSize.y * 0.5f
    };

    DrawTextEx(font, kTitleText, titlePosition, kTitleFontSize, kTitleSpacing, kTitleColor);

    for (const Button& button : buttons)
    {
        button.Draw();
    }
}

void MainMenuScreen::UpdateLayout()
{
    const Vector2 size = app.GetWindowSize();

    const float totalHeight = kButtonHeight * buttons.size() + kButtonSpacing * (buttons.size() - 1);
    const float startX = size.x * 0.5f - kButtonWidth * 0.5f;
    float startY = size.y * 0.5f - totalHeight * 0.5f;

    for (Button& button : buttons)
    {
        Rectangle bounds{startX, startY, kButtonWidth, kButtonHeight};
        button.SetBounds(bounds);
        startY += kButtonHeight + kButtonSpacing;
    }
}