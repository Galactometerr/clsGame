#include "game_object.h"

#include <iostream>

#include "world.h"
#include "physics.h"
#include "fsm.h"
#include "action.h"
#include "input.h"
#include <stdexcept>

GameObject::GameObject(std::string name, FSM* fsm, Input* input, Color color)
    : obj_name{name}, fsm{fsm}, input{input}, color{color} {
}

GameObject::~GameObject() {
    delete fsm;
    delete input;
}

void GameObject::update(World &world, double dt) {
    if (this == world.player) {
        // std::cout << world.player->points << "\n";
    }
    fsm->current_state->update(world, *this, dt);
    if (sprite_name.empty()) {
        set_sprite("----");
    }

    auto current_sprite = sprites.find(sprite_name);
    if (current_sprite == sprites.end()) {
        throw std::runtime_error("Cannot update missing sprite '" + sprite_name + "' for object '" + obj_name);
    }

    current_sprite->second.update(dt);
    current_sprite->second.flip(physics.acceleration.x < 0);
    sprite = current_sprite->second.get_sprite();
}

std::pair<Vec<float>, Color> GameObject::get_sprite() const {
    return {physics.position, color};
}

void GameObject::set_sprite(const std::string& next_sprite) {
    // if the next sprite is a new sprite, reset current sprite
    if (next_sprite != sprite_name) {
        auto current_sprite = sprites.find(sprite_name);
        if (current_sprite != sprites.end()) {
            current_sprite->second.reset();
        }

        auto itr = sprites.find(next_sprite);
        if (itr != sprites.end()) {
            sprite_name = next_sprite;
        }
        else {
            auto idle_sprite = sprites.find("idle");
            if (idle_sprite == sprites.end()) {
                throw std::runtime_error("Cannot find sprite '" + next_sprite + "' or fallback sprite 'idle' for object '" + obj_name + "'");
            }
            sprite_name = "idle";
        }
    }

    auto current_sprite = sprites.find(sprite_name);
    if (current_sprite == sprites.end()) {
        throw std::runtime_error("Cannot find current sprite '" + sprite_name + "' for object '" + obj_name + "'");
    }

    sprite = current_sprite->second.get_sprite();
}
