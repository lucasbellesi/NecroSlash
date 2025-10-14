#pragma once

#include <memory>
#include <string>
#include <raylib.h>

class Screen;

class App {
public:
    App(int width, int height);
    ~App();

    void Run();

    void ShowMainMenu();
    void ShowConfigScreen();
    void ShowMessageScreen(const std::string& title, const std::string& message);

    Vector2 GetWindowSize() const;

    float GetVolume() const;
    void SetVolume(float volume);

    void RequestClose();

private:
    void 
        ChangeScreen(std::unique_ptr<Screen> nextScreen);
    void ProcessFrame();

    int screenWidth;
    int screenHeight;
    bool shouldClose;
    float masterVolume;
    std::unique_ptr<Screen> currentScreen;
};
