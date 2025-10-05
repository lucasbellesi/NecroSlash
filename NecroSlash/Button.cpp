#include "Button.h"

#include <utility>

namespace
{
    constexpr float kBorderThickness = 3.0f;
    constexpr float kTextSpacing = 1.0f;

    const Color kFillColor{93, 51, 27, 255};
    const Color kHoverColor{130, 74, 39, 255};
    const Color kBorderColor{54, 27, 13, 255};
    const Color kTextColor{255, 218, 161, 255};
}

Button::Button(Rectangle boundsValue, std::string textValue)
    : bounds(boundsValue),
      label(std::move(textValue))
{
}

void Button::SetBounds(Rectangle boundsValue)
{
    bounds = boundsValue;
}

void Button::SetText(const std::string& textValue)
{
    label = textValue;
}

bool Button::Update() const
{
    const Vector2 mouse = GetMousePosition();
    const bool isHovered = CheckCollisionPointRec(mouse, bounds);
    return isHovered && IsMouseButtonReleased(MOUSE_BUTTON_LEFT);
}

void Button::Draw() const
{
    const Vector2 mouse = GetMousePosition();
    const bool isHovered = CheckCollisionPointRec(mouse, bounds);

    DrawRectangleRec(bounds, isHovered ? kHoverColor : kFillColor);
    DrawRectangleLinesEx(bounds, kBorderThickness, kBorderColor);

    const Font font = GetFontDefault();
    const Vector2 textSize = MeasureTextEx(font, label.c_str(), fontSize, kTextSpacing);
    const Vector2 textPosition{
        bounds.x + (bounds.width - textSize.x) * 0.5f,
        bounds.y + (bounds.height - textSize.y) * 0.5f
    };

    DrawTextEx(font, label.c_str(), textPosition, fontSize, kTextSpacing, kTextColor);
}
