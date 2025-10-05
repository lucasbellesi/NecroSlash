#pragma once

#include <raylib.h>

class App;

class Screen {
public:
    explicit Screen(App& appInstance);
    virtual ~Screen() = default;

    virtual void Update() = 0;
    virtual void Draw() const = 0;

protected:
    App& app;

    Vector2 GetWindowCenter() const;
};
