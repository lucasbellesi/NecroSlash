#include "App.h"

int main()
{
    constexpr int screenWidth = 1152;
    constexpr int screenHeight = 768;

    App app(screenWidth, screenHeight);
    app.Run();

    return 0;
}
