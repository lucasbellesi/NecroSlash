#pragma once

#include <string>

#include "Button.h"
#include "Screen.h"

class MessageScreen : public Screen {
public:
    MessageScreen(App& appInstance, std::string titleText, std::string messageText);

    void Update() override;
    void Draw() const override;

private:
    std::string title;
    std::string message;
    Button backButton;

    void UpdateLayout();
};
