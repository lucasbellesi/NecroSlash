#include "MessageScreen.h"

#include <utility>

#include "App.h"

namespace
{
    constexpr float kTitleFontSize = 42.0f;
    constexpr float kTitleSpacing = 2.0f;
    constexpr float kMessageFontSize = 26.0f;
    constexpr float kMessageSpacing = 1.0f;

    constexpr float kBackButtonWidth = 200.0f;
    constexpr float kBackButtonHeight = 52.0f;

    const Color kTitleColor{255, 232, 179, 255};
    const Color kMessageColor{230, 215, 200, 255};
}

MessageScreen::MessageScreen(App& appInstance, std::string titleText, std::string messageText)
    : Screen(appInstance),
      title(std::move(titleText)),
      message(std::move(messageText)),
      backButton({}, "VOLVER")
{
}

void MessageScreen::Update()
{
    UpdateLayout();

    if (backButton.Update())
    {
        app.ShowMainMenu();
    }
}

void MessageScreen::Draw() const
{
    const Font font = GetFontDefault();
    const Vector2 size = app.GetWindowSize();

    const Vector2 titleSize = MeasureTextEx(font, title.c_str(), kTitleFontSize, kTitleSpacing);
    const Vector2 titlePosition{
        size.x * 0.5f - titleSize.x * 0.5f,
        size.y * 0.18f - titleSize.y * 0.5f
    };
    DrawTextEx(font, title.c_str(), titlePosition, kTitleFontSize, kTitleSpacing, kTitleColor);

    const Rectangle textBounds{
        size.x * 0.5f - (size.x * 0.6f) * 0.5f,
        size.y * 0.35f,
        size.x * 0.6f,
        size.y * 0.3f
    };
    DrawTextEx(font, message.c_str(), {textBounds.x, textBounds.y}, kMessageFontSize, kMessageSpacing, kMessageColor);

    backButton.Draw();
}

void MessageScreen::UpdateLayout()
{
    const Vector2 size = app.GetWindowSize();
    const float backX = size.x * 0.5f - kBackButtonWidth * 0.5f;
    const float backY = size.y - kBackButtonHeight - 40.0f;
    backButton.SetBounds({backX, backY, kBackButtonWidth, kBackButtonHeight});
}
