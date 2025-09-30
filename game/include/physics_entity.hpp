#pragma once
#include "raylib.h"

#include <unordered_map>
#include <string>

using namespace std;

class Game;

class PhysicsEntity {
    public:
    Game* game;

    string type;

    Vector2 pos, velocity, size;

    unordered_map<string, bool> collisions = {
        {"left", false},
        {"right", false},
        {"up", false},
        {"down", false},
    };

    PhysicsEntity(Game* game_ptr, Vector2 e_pos, Vector2 e_size);

    Rectangle rect();

    void Update(Vector2 movement);
    Vector2 CheckCollision(Vector2 movement);

    void Draw(Vector2 offset = { 0 });
};
