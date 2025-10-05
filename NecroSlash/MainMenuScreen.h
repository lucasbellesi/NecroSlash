#pragma once

#include <array>
#include <raylib.h>

#include "Button.h"
#include "Screen.h"

class MainMenuScreen : public Screen {
public:
    explicit MainMenuScreen(App& appInstance);
    ~MainMenuScreen() override;

    void Update() override;
    void Draw() const override;

private:
    std::array<Button, 4> buttons{};
    Texture2D backgroundTexture{};
    Music backgroundMusic{};
    bool hasBackgroundTexture = false;
    bool hasBackgroundMusic = false;

    void UpdateLayout();
};