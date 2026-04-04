#include "game.h"
#include <iostream>
#include "asset_manager.h"
#include "fsm.h"
#include "input.h"
#include "keyboard_input.h"
#include "states.h"

Game::Game(std::string title, int width, int height)
    : audio{}, graphics{title, width, height}, camera{graphics, 64}, dt{1.0 / 60.0}, lag{0.0},
      performance_frequency{SDL_GetPerformanceFrequency()}, prev_counter{SDL_GetPerformanceCounter()} {

    // load events
    get_events();

    Level level{"level_1"};
    AssetManager::get_level_details(graphics, level);
    create_player();
    player->physics.position = {static_cast<float>(level.player_spawn_location.x), static_cast<float>(level.player_spawn_location.y)};
    world = new World(level, audio, player.get(), events);

    AssetManager::get_game_object_details("player", graphics, *player);
    player->fsm->current_state->on_enter(*world, *player);

    camera.set_location(player->physics.position);
    audio.play_sounds("whiplash.wav", true);
}

Game::~Game() {
    delete world;
    for (auto [_, event]: events) {
        delete event;
    }
}

void Game::handle_event(SDL_Event* event) {
    player->input->collect_discrete_event(event);
}

void Game::input() {
    player->input->get_input();
    camera.handle_input();
}

void Game::update() {
    Uint64 now = SDL_GetPerformanceCounter();
    lag += (now - prev_counter) / (float)performance_frequency;
    prev_counter = now;
    while (lag >= dt) {
        player->input->handle_input(*world, *player);
        player->update(*world, dt);
        world->update(dt);
        // put the camera slightly ahead of the player
        float L = length(player->physics.velocity);
        Vec displacement = 8.0f * player->physics.velocity / (1.0f + L);
        camera.update(player->physics.position + displacement, dt);
        lag -= dt;
        if (world->end_level) {
            std::cout << "BYE BRO";
            this->load_level();
        }
    }
}

void Game::render() {
    // clear
    graphics.clear();

    // draw the world
    camera.render(world->tilemap);

    // draw the player
    camera.render(*player);

    // enemies
    for (auto& obj : world->game_objects) {
        camera.render(obj);
    }

    // update
    graphics.update();
}

void Game::get_events() {
    events["next_level"] = new NextLevel;
}

void Game::load_level() {
    std::string level_name = "level_" + std::to_string(++current_level);
    Level level{level_name};
    AssetManager::get_level_details(graphics, level);

    // create the world
    delete world;
    world = new World(level, audio, player.get(), events);

    // assets for objects
    for (auto& obj : world->game_objects) {
        AssetManager::get_game_object_details(obj.obj_name + "-enemy", graphics, obj);
    }

    player->physics.position = {static_cast<float>(level.player_spawn_location.x), static_cast<float>(level.player_spawn_location.y)};
    camera.set_location(player->physics.position);
    audio.play_sounds("whiplash.wav", true);
}

void Game::create_player() {
    // Create FSM
    Transitions transitions = {
        {{StateType::Silent, Transition::Key_Press}, StateType::Playing},
        {{StateType::Playing, Transition::Key_Release}, StateType::Silent},
    };
    States states = {
        {StateType::Silent, new Silent()},
        {StateType::Playing, new Playing()},
    };
    FSM* fsm = new FSM{transitions, states, StateType::Silent};

    // player input
    KeyboardInput* input = new KeyboardInput();

    player = std::make_unique<GameObject>("player", fsm, input, Color{255, 0, 255, 255});
}
