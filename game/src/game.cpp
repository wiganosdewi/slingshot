#include "game.hpp"
#include "tilemap.hpp"
#include "physics_entity.hpp"

#include <iostream>

Game::Game(Vector2 screen_size): screen_size(screen_size) {
    assets = {};

    camera.offset = { 0 };
    camera.target = { 0 };
    camera.zoom = 2.0f;

    tilemap = new Tilemap(this, 16);
    player = new PhysicsEntity(this, {50, 10}, {8, 15});
    tilemap->load_textures("data/tiles/");
}

void Game::update() {
    Vector2 movement = { 0 };

    if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT)) {
        movement.x -= 1;
    }
    if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) {
        movement.x += 1;
    }
    if (IsKeyPressed(KEY_Z)) {
        player->velocity.y = -3.0f;
    }

    player->Update(movement);

    if (player->pos.y > 300) {
        player->pos.y = -player->rect().height;
    }
    else if (player->pos.y < 0 - player->rect().height) {
        player->pos.y = 300;
    }
}

void Game::draw() {
    ClearBackground(BLACK);

    BeginMode2D(camera);
    if (tilemap) {
        tilemap->render_grid_tiles({0, 0}, WHITE);
    }
    if (player) {
        player->Draw();
    }
    EndMode2D();
}