#pragma once
#include "raylib.h"

#include <string>
#include <unordered_map>

using namespace std;

class Tilemap;
class PhysicsEntity;

class Game {
    public:
    unordered_map<string, Texture> assets;
    Camera2D camera;
    Vector2 screen_size, offset, render_offset;

    Tilemap* tilemap;

    PhysicsEntity* player;

    Game(Vector2 screen_size);

    void update();
    void draw();
};