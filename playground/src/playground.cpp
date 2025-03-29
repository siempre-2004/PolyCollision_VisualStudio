// playground.cpp

#include "application.hpp"
#include "raylib.h"

int main() {
    const int screenWidth = 800;
    const int screenHeight = 600;
    InitWindow(screenWidth, screenHeight, "Polygon Collision Detection");

    SetTargetFPS(60);

    Application app;
    app.Init(30);  

    while (!WindowShouldClose()) {
        float deltaTime = GetFrameTime();
        app.Update(deltaTime);
        BeginDrawing();
        ClearBackground(RAYWHITE);
        app.Render();
        DrawFPS(10, 10);

        EndDrawing();
    }

    CloseWindow();

    return 0;
}

