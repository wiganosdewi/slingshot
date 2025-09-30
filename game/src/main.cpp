#include "raylib.h"

#include "game.hpp"

int main() {
    Vector2 screen_size = {800, 600};
    InitWindow(screen_size.x, screen_size.y, "Base file project");

    SetTargetFPS(60);

    Game game(screen_size);

    while (!WindowShouldClose()) {
        game.update();

        BeginDrawing();
            game.draw();
        EndDrawing();
    }
}