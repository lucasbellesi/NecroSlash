#pragma once

#include "Button.h"
#include "Screen.h"

class ConfigScreen : public Screen {
public:
    explicit ConfigScreen(App& appInstance);

    void Update() override;
    void Draw() const override;

private:
    Button backButton;
    Rectangle sliderBounds{};
    bool isDragging = false;

    void UpdateLayout();
    void HandleSliderInput();
    void DrawSlider() const;
};
