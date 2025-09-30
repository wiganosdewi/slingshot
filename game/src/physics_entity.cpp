#include "physics_entity.hpp"

#include "game.hpp"
#include "tilemap.hpp"

#include <iostream>
#include <vector>

PhysicsEntity::PhysicsEntity(Game* game_ptr, Vector2 pos, Vector2 size): game(game_ptr), pos(pos), size(size) {
    velocity = { 0 };
}

Rectangle PhysicsEntity::rect() {
    return {pos.x, pos.y, size.x, size.y};
}

void PhysicsEntity::Update(Vector2 movement) {
    Vector2 frame_movement = {movement.x + velocity.x, movement.y + velocity.y};

    Vector2 adjust_pos = CheckCollision(frame_movement);
    pos.x += frame_movement.x + adjust_pos.x;
    pos.y += frame_movement.y + adjust_pos.y;

    if (adjust_pos.y != 0) {
        velocity.y = 0;
    }
    else {
        velocity.y = min(5.0f, velocity.y + 0.1f);
    }
}

Vector2 PhysicsEntity::CheckCollision(Vector2 movement) {
    if (!game) return { 0 };
    if (!game->tilemap) return { 0 };

    Rectangle entity_rec = rect();
    vector<Rectangle> recs_around = game->tilemap->tile_rects_around({entity_rec.x + entity_rec.width / 2, entity_rec.y + entity_rec.height / 2});

    Vector2 adjust_pos = { 0 };

    Rectangle physics_rec = rect();
    physics_rec.x += movement.x;

    for (const Rectangle& rec : recs_around) {
        if (CheckCollisionRecs(physics_rec, rec)) {
            float col_rec_width = GetCollisionRec(physics_rec, rec).width;
            adjust_pos.x = (movement.x > 0)? -col_rec_width : col_rec_width;
            if (movement.x > 0) {
                collisions["right"] = true;
            }
            else {
                collisions["left"] = true;
            }
            break;
        }
    }

    physics_rec = rect();
    physics_rec.y += movement.y;

    for (const Rectangle& rec : recs_around) {
        if (CheckCollisionRecs(physics_rec, rec)) {
            float col_rec_height = GetCollisionRec(physics_rec, rec).height;
            adjust_pos.y = (movement.y > 0)? -col_rec_height : col_rec_height;
            if (movement.y > 0) {
                collisions["down"] = true;
            }
            else {
                collisions["up"] = true;
            }
            break;
        }
    }
    return adjust_pos;
}

void PhysicsEntity::Draw(Vector2 offset) {
    DrawRectangleRec(rect(), WHITE);
}