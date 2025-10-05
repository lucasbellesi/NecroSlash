#include "Screen.h"

#include "App.h"

Screen::Screen(App& appInstance)
    : app(appInstance)
{
}

Vector2 Screen::GetWindowCenter() const
{
    const Vector2 size = app.GetWindowSize();
    return {size.x * 0.5f, size.y * 0.5f};
}
