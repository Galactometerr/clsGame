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

class World {
public:
    World(const Level& level, Audio& audio, Events events);

    void add_platform(float x, float y, float width, float height);
    bool collides(const Vec<float>& position) const;
    GameObject* create_player(Level level);
    void move_to(Vec<float>& position, const Vec<int>& size, Vec<float>& velocity);
    void update(float dt);
    void load_level(const Level& level);

    Tilemap tilemap;
    bool end_level{false};

private:
    GameObject* player;
    Audio* audio;
    Events events;

    void touch_tiles(GameObject& obj);
};