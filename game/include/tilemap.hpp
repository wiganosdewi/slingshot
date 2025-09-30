#pragma once

#include "raylib.h"

#include <map>
#include <nlohmann/json.hpp>
#include <string>
#include <tuple>
#include <unordered_map>
#include <vector>

using namespace std;
using json = nlohmann::json;

class Game;

struct Tile {
    string type;
    int variant;
    Vector2 pos;
};

inline void from_json(const json& j, Tile& tile);

class Tilemap {
    public:
    Game* game;

    unordered_map<string, vector<Texture>> tile_textures;

    int tile_size;
    map<const string, Tile> tilemap;
    vector<Tile> offgrid_tiles;

    Tilemap(Game* game_ptr, int size = 16);

    vector<Tile> extract(vector<tuple<string, int>> value_pair, bool keep);

    void render_grid_tiles(Vector2 offset, Color color);
    void render_offgrid_tiles(Vector2 offset, Color color);

    vector<Tile> tiles_around(Vector2 pos);
    vector<Rectangle> tile_rects_around(Vector2 pos);

    bool solid_check(Vector2 pos);

    void auto_tile();

    void insert_tile(Vector2 global_pos, string tile_type, int variant);
    void insert_offgrid_tile(Vector2 global_pos, string tile_type, int variant);

    bool find_offgrid_tile(Tile tile);

    void remove_tile(Vector2 global_pos);
    void remove_offgrid_tile(Vector2 global_pos);

    void save_tilemap(string path);
    void load_tilemap(string path);
    void load_textures(string path);

    private:
    const unordered_map<string, int> TILE_CASES = {
        {"1;0", 0},
        {"", 1},
        {"0;1", 1},
        {"-1;0,1;0", 1},
        {"-1;0,1;0,0;1", 1},
        {"-1;0", 2},
        {"-1;0,0;-1,0;1", 3},
        {"-1;0,0;-1", 4},
        {"-1;0,1;0,0;-1", 5},
        {"1;0,0;-1", 6},
        {"1;0,0;-1,0;1", 7},
        {"-1;0,1;0,0;-1,0;1", 8},
    };

    const Vector2 TILE_OFFSETS[9] = {{0, 0}, {0, 1}, {1, 0}, {0, -1}, 
        {-1, 0}, {1, 1}, {-1, -1}, {1, -1}, {-1, 1}};

    const string PHYSICS_TILES[3] = {"test", "grass", "stone"};
    const string TILEABLE_TILES[2] = {"grass", "stone"};
};