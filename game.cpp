#include "game.h"

#include "asset_manager.h"
#include "fsm.h"
#include "input.h"

Game::Game(std::string title, int width, int height)
    : audio{}, graphics{title, width, height}, camera{graphics, 64}, dt{1.0 / 60.0}, lag{0.0},
      performance_frequency{SDL_GetPerformanceFrequency()}, prev_counter{SDL_GetPerformanceCounter()} {

    // load events
    get_events();

    Level level{"level_1"};
    AssetManager::get_level_details(graphics, level);
    world = new World(level, audio, events);
    player = std::unique_ptr<GameObject>(world->create_player(level));

    AssetManager::get_game_object_details("player", graphics, *player);
    player->fsm->current_state->on_enter(*world, *player);

    camera.set_location(player->physics.position);
    // audio.play_sounds("whiplash.mp3", true);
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
    }
}

void Game::render() {
    // clear
    graphics.clear();

    // draw the world
    camera.render(world->tilemap);

    // draw the player
    camera.render(*player);

    // update
    graphics.update();
}

void Game::get_events() {
    events["next_level"] = new NextLevel;
}
