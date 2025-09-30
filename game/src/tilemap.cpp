#include "tilemap.hpp"

#include "game.hpp"

#include <algorithm>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <iostream>

namespace fs = std::filesystem;


inline void from_json(const json& j, Tile& tile) {
    try {
        tile.type = j.at("type").get<string>();
        tile.variant = j.at("variant").get<int>();
        tile.pos = {j.at("pos")[0], j.at("pos")[1]};
    }
    catch (const exception& e) {
        cout << "invalid json format\nwhat(): " << e.what() << "\n";
    }
}

Tilemap::Tilemap(Game* game_ptr, int size) {
    game = game_ptr;
    tile_size = size;

    for (int i = 0; i < 10; i++) {
        tilemap[to_string(i) + ";5"] = Tile{"test", 0, {(float)i, 5}};
    }
}

vector<Tile> Tilemap::extract(vector<tuple<string, int>> value_pair, bool keep) {
    vector<Tile> matches;
    for (const auto& tile : value_pair) {
        for (auto it = tilemap.begin(); it != tilemap.end();) {
            if (it->second.type == get<0>(tile) && it->second.variant == get<1>(tile)) {
                Vector2 pos = {it->second.pos.x * tile_size, it->second.pos.y * tile_size};
                matches.emplace_back(Tile{it->second.type, it->second.variant, pos});
                if (!keep) {
                    it = tilemap.erase(it);
                    continue;
                }
            }
            it++;
        }
        for (auto it = offgrid_tiles.begin(); it != offgrid_tiles.end();) {
            if (it->type == get<0>(tile) && it->variant == get<1>(tile)) {
                matches.emplace_back(Tile{it->type, it->variant, it->pos});
                if (!keep) {
                    it = offgrid_tiles.erase(it);
                    continue;
                }
            }
            it++;
        }
    }
    return matches;
}

void Tilemap::render_grid_tiles(Vector2 offset, Color color) {
    if (!game) {
        return;
    }

    for (int x = floor(offset.x / tile_size); x < (offset.x + game->screen_size.x) / tile_size + 1; x++) {
        for (int y = floor(offset.y / tile_size); y < (offset.y + game->screen_size.y) / tile_size + 1; y++) {
            string coord = to_string(x) + ";" + to_string(y);
            if (tilemap.count(coord) > 0) {
                Tile tile = tilemap[coord];

                if (tile_textures[tile.type].size() > tile.variant) {
                    DrawTexture(tile_textures[tile.type][tile.variant], round(tile.pos.x * tile_size - offset.x), round(tile.pos.y * tile_size - offset.y), color);
                }
                else {
                    cout << "ingrid variant not found in assets\n";
                }
            }
        }
    }
}

void Tilemap::render_offgrid_tiles(Vector2 offset, Color color) {
    for (const auto& tile : offgrid_tiles) {
        if (tile.pos.x < offset.x - tile_textures[tile.type][tile.variant].width || tile.pos.x > offset.x + game->screen_size.x) {
            continue;
        }
        if (tile.pos.y < offset.y - tile_textures[tile.type][tile.variant].height || tile.pos.y > offset.y + game->screen_size.y) {
            continue;
        }


        if (tile_textures[tile.type].size() > tile.variant) {
            DrawTexture(tile_textures[tile.type][tile.variant], tile.pos.x - offset.x, tile.pos.y - offset.y, color);
        }
        else {
            cout << "offgrid variant not found in assets\n";
        }
    }
}

vector<Tile> Tilemap::tiles_around(Vector2 pos) {
    Vector2 tile_pos = {floor(pos.x / tile_size), floor(pos.y / tile_size)};
    vector<Tile> tiles_around;

    for (auto offset : TILE_OFFSETS) {
        string tile = to_string((int)tile_pos.x + (int)offset.x) + ";" + 
            to_string((int)tile_pos.y + (int)offset.y);

        if (tilemap.find(tile) != tilemap.end()) {
            tiles_around.emplace_back(tilemap[tile]);
        }
    }
    return tiles_around;
}

vector<Rectangle> Tilemap::tile_rects_around(Vector2 pos) {
    vector<Rectangle> rects;
    vector<Tile> tiles = tiles_around(pos);
    
    for (const auto &tile : tiles) {
        Vector2 rect_pos = {tile.pos.x * tile_size, tile.pos.y * tile_size};
        if (find(begin(PHYSICS_TILES), end(PHYSICS_TILES), tile.type) != end(PHYSICS_TILES)) {
            Rectangle rect = {rect_pos.x, rect_pos.y, (float)tile_size, (float)tile_size};
            rects.emplace_back(rect);
        }
    }
    return rects;
}

bool Tilemap::solid_check(Vector2 pos) {
    Vector2 ingrid_pos = {floor(pos.x / tile_size), floor(pos.y / tile_size)};

    string tile_str = to_string(int(ingrid_pos.x)) + ";" + to_string(int(ingrid_pos.y));
    if (tilemap.find(tile_str) != tilemap.end()) {
        if (find(begin(PHYSICS_TILES), end(PHYSICS_TILES), tilemap[tile_str].type) != end(PHYSICS_TILES)) {
            return true;
        }
    }
    return false;
}

void Tilemap::auto_tile() {
    const int ARR_SIZE = 4;
    const Vector2 TILEABLE_OFFSET[ARR_SIZE] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
    Vector2 check_tile = {0, 0};
    string search_string = "";
    for (auto& tile : tilemap) {
        if (find(begin(TILEABLE_TILES), end(TILEABLE_TILES), tile.second.type) == end(TILEABLE_TILES)) {
            continue;
        }
        for (int i = 0; i < ARR_SIZE; i++) {
            check_tile.x = tile.second.pos.x + TILEABLE_OFFSET[i].x;
            check_tile.y = tile.second.pos.y + TILEABLE_OFFSET[i].y;
            string check_str = to_string(int(check_tile.x)) + ";" + to_string(int(check_tile.y));
            if (tilemap.find(check_str) != tilemap.end()) {
                if (tile.second.type == tilemap[check_str].type) {
                    if (search_string == "") {
                        search_string = to_string(int(TILEABLE_OFFSET[i].x)) + ";" + to_string(int(TILEABLE_OFFSET[i].y));
                    }
                    else {
                        search_string += "," + to_string(int(TILEABLE_OFFSET[i].x)) + ";" + to_string(int(TILEABLE_OFFSET[i].y));
                    }
                }
            }
        }
        if (TILE_CASES.find(search_string) != TILE_CASES.end()) {
            tile.second.variant = TILE_CASES.at(search_string);
        }
        // cout << search_string << "\n";
        search_string = "";
    }
}

void Tilemap::insert_tile(Vector2 global_pos, string tile_type, int variant) {
    Vector2 tilemap_pos = {truncf(global_pos.x / tile_size), truncf(global_pos.y / tile_size)};
    string tile_coords = to_string((int)tilemap_pos.x) + ";" + to_string((int)tilemap_pos.y);

    tilemap[tile_coords] = Tile{tile_type, variant, tilemap_pos};
}

void Tilemap::insert_offgrid_tile(Vector2 global_pos, string tile_type, int variant) {
    if (find_offgrid_tile({tile_type, variant, global_pos}) == false) {
        offgrid_tiles.emplace_back(Tile{tile_type, variant, global_pos});
    }
}

bool Tilemap::find_offgrid_tile(Tile tile) {
    for (auto& item : offgrid_tiles) {
        if (item.type == tile.type && item.variant == tile.variant && item.pos.x == tile.pos.x && item.pos.y == tile.pos.y) {
            return true;
        }
    }
    return false;
}

void Tilemap::remove_tile(Vector2 global_pos) {
    Vector2 tilemap_pos = {truncf(global_pos.x / tile_size), truncf(global_pos.y / tile_size)};
    string tile_coords = to_string((int)tilemap_pos.x) + ";" + to_string((int)tilemap_pos.y);

    tilemap.erase(tile_coords);
}

void Tilemap::remove_offgrid_tile(Vector2 global_pos) {
    for (auto it = offgrid_tiles.begin(); it != offgrid_tiles.end(); ++it) {
        Tile tile = *it;
        Texture& tile_texture = tile_textures[tile.type][tile.variant];
        Rectangle tile_rect = Rectangle{tile.pos.x, tile.pos.y, (float)tile_texture.width, (float)tile_texture.height};
        if (global_pos.x < tile_rect.x || global_pos.x > tile_rect.x + tile_rect.width) {
            cout << "not in x\n";
            continue;
        }
        if (global_pos.y < tile_rect.y || global_pos.y > tile_rect.y + tile_rect.height) {
            cout << "not in y\n";
            continue;
        }

        offgrid_tiles.erase(it);
        break;
    }
}

void Tilemap::save_tilemap(string path) {
    string full_path = path;
    if (full_path.find("data/maps/") == string::npos) {
        full_path = string("data/maps/") + path;
    }
    ofstream output_file(full_path);
    json j_tilemap;
    if (output_file.is_open()) {
        for (auto item : tilemap) {
            j_tilemap["tilemap"][item.first] = {
                {"type", item.second.type}, 
                {"variant", item.second.variant},
                {"pos", {item.second.pos.x, item.second.pos.y}}
            };
        }
        j_tilemap["tile_size"] = tile_size;
        j_tilemap["offgrid"] = json::array();
        
        if (offgrid_tiles.empty() == false) {
            for (int i = 0; i < offgrid_tiles.size() - 1; i++) {
                j_tilemap["offgrid"].push_back({
                    {"type", offgrid_tiles[i].type}, 
                    {"variant", offgrid_tiles[i].variant},
                    {"pos", {offgrid_tiles[i].pos.x, offgrid_tiles[i].pos.y}}
                });
            }
        }

        output_file << j_tilemap.dump(4);
    }
    else {
        cout << "something went wrong\n";
    }
    output_file.close();
}

void Tilemap::load_tilemap(string path) {
    string full_path = path;
    if (full_path.find("data/maps/") == string::npos) {
        full_path = "data/maps/" + path;
    }

    ifstream read_file(full_path);
    string line;
    string json_string;
    if (read_file.is_open()) {
        while (getline(read_file, line)) {
            json_string += line;
        }
        json j_tilemap = json::parse(json_string);
        tilemap = j_tilemap.at("tilemap");
        tile_size = j_tilemap.at("tile_size");
        offgrid_tiles = j_tilemap.at("offgrid");
    }
    else {
        cout << "file does not exist\n";
    }
    read_file.close();
}

void Tilemap::load_textures(string path) {
    for (const auto& directory : fs::directory_iterator(path)) {
        if (!directory.is_directory()) {
            continue;
        }
        for (const auto& file : fs::directory_iterator(directory.path())) {
            if (file.path().extension().string() != ".png") {
                continue;
            }
            const auto& file_path = file.path();
            tile_textures[directory.path().filename().string()].emplace_back(LoadTexture(file_path.string().c_str()));
        }
    }
}