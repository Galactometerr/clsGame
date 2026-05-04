#pragma once

#include <memory>
#include "tilemap.h"
#include "vec.h"
#include "level.h"
#include "events.h"

class GameObject;
class Level;
class Audio;
class Event;
class Tilemap;

class World {
public:
    World(const Level& level, Audio& audio, GameObject* player, Events events);
    ~World();

    bool try_hit_lane(float lane_x, float lane_y, float half_width, float half_height, GameObject& player);

    void add_platform(float x, float y, float width, float height);
    bool collides(const Vec<float>& position) const;
    void move_to(Vec<float>& position, const Vec<int>& size, Vec<float>& velocity);
    void update(float dt);
    void load_level(const Level& level);

    Tilemap tilemap;
    bool end_level{false};

    GameObject* player;
    Audio* audio;
    Events events;
    std::vector<GameObject*> game_objects;
    void touch_tiles(GameObject& obj);
};