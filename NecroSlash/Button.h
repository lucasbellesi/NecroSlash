#pragma once

#include <string>
#include <raylib.h>

class Button {
public:
    Button() = default;
    Button(Rectangle bounds, std::string text);

    void SetBounds(Rectangle bounds);
    void SetText(const std::string& text);

    bool Update() const;
    void Draw() const;

private:
    Rectangle bounds{};
    std::string label;
    float fontSize = 28.0f;
};
