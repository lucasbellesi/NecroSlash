#include "ConfigScreen.h"

#include <algorithm>
#include <cmath>
#include <string>

#include "App.h"

namespace
{
    constexpr float kTitleFontSize = 42.0f;
    constexpr float kTitleSpacing = 2.0f;
    constexpr float kLabelFontSize = 24.0f;
    constexpr float kLabelSpacing = 1.0f;

    constexpr float kSliderWidth = 360.0f;
    constexpr float kSliderHeight = 12.0f;
    constexpr float kSliderPadding = 12.0f;
    constexpr float kKnobRadius = 14.0f;

    constexpr float kBackButtonWidth = 200.0f;
    constexpr float kBackButtonHeight = 52.0f;

    const Color kTitleColor{255, 232, 179, 255};
    const Color kTextColor{230, 215, 200, 255};
    const Color kSliderTrack{64, 36, 20, 255};
    const Color kSliderFill{138, 78, 44, 255};
    const Color kKnobColor{255, 218, 161, 255};
}

ConfigScreen::ConfigScreen(App& appInstance)
    : Screen(appInstance),
      backButton({}, "BACK")
{
}

void ConfigScreen::Update()
{
    UpdateLayout();

    if (backButton.Update())
    {
        app.ShowMainMenu();
        return;
    }

    HandleSliderInput();
}

void ConfigScreen::Draw() const
{
    const Font font = GetFontDefault();
    const Vector2 windowSize = app.GetWindowSize();

    const char* title = "CONFIG";
    const Vector2 titleSize = MeasureTextEx(font, title, kTitleFontSize, kTitleSpacing);
    const Vector2 titlePosition{
        windowSize.x * 0.5f - titleSize.x * 0.5f,
        windowSize.y * 0.2f - titleSize.y * 0.5f
    };
    DrawTextEx(font, title, titlePosition, kTitleFontSize, kTitleSpacing, kTitleColor);

    DrawSlider();

    const float volumePercent = std::round(app.GetVolume() * 100.0f);
    const std::string valueLabel = "VOLUMEN: " + std::to_string(static_cast<int>(volumePercent)) + "%";
    const Vector2 valueSize = MeasureTextEx(font, valueLabel.c_str(), kLabelFontSize, kLabelSpacing);
    const Vector2 valuePosition{
        windowSize.x * 0.5f - valueSize.x * 0.5f,
        sliderBounds.y - kSliderPadding - valueSize.y
    };
    DrawTextEx(font, valueLabel.c_str(), valuePosition, kLabelFontSize, kLabelSpacing, kTextColor);

    backButton.Draw();

    const char* hintText = "Arrastra el deslizador o usa las flechas IZQ / DER";
    const Vector2 hintSize = MeasureTextEx(font, hintText, 20.0f, 1.0f);
    const Vector2 hintPosition{
        windowSize.x * 0.5f - hintSize.x * 0.5f,
        sliderBounds.y + sliderBounds.height + kSliderPadding * 3.0f
    };
    DrawTextEx(font, hintText, hintPosition, 20.0f, 1.0f, kTextColor);
}

void ConfigScreen::UpdateLayout()
{
    const Vector2 size = app.GetWindowSize();

    const float sliderX = size.x * 0.5f - kSliderWidth * 0.5f;
    const float sliderY = size.y * 0.5f;
    sliderBounds = {sliderX, sliderY, kSliderWidth, kSliderHeight};

    const float backX = size.x * 0.5f - kBackButtonWidth * 0.5f;
    const float backY = size.y - kBackButtonHeight - 40.0f;
    backButton.SetBounds({backX, backY, kBackButtonWidth, kBackButtonHeight});
}

void ConfigScreen::HandleSliderInput()
{
    const Vector2 mouse = GetMousePosition();
    const bool isHovered = CheckCollisionPointRec(mouse, sliderBounds);

    if (isHovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        isDragging = true;
    }

    if (!IsMouseButtonDown(MOUSE_BUTTON_LEFT))
    {
        isDragging = false;
    }

    if (isDragging)
    {
        const float ratio = std::min(std::max((mouse.x - sliderBounds.x) / sliderBounds.width, 0.0f), 1.0f);
        app.SetVolume(ratio);
    }

    if (IsKeyPressed(KEY_LEFT))
    {
        app.SetVolume(app.GetVolume() - 0.05f);
    }

    if (IsKeyPressed(KEY_RIGHT))
    {
        app.SetVolume(app.GetVolume() + 0.05f);
    }
}

void ConfigScreen::DrawSlider() const
{
    const float fillWidth = sliderBounds.width * app.GetVolume();

    DrawRectangleRec(sliderBounds, kSliderTrack);
    DrawRectangleRec({sliderBounds.x, sliderBounds.y, fillWidth, sliderBounds.height}, kSliderFill);

    const float knobX = sliderBounds.x + fillWidth;
    const Vector2 knobCenter{knobX, sliderBounds.y + sliderBounds.height * 0.5f};
    DrawCircleV(knobCenter, kKnobRadius, kKnobColor);
}
