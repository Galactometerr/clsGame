#include "game.h"
#include <array>
#include <iostream>
#include "asset_manager.h"
#include "fsm.h"
#include "input.h"
#include "keyboard_input.h"
#include "states.h"
#include <algorithm>
#include <filesystem>
#include <string>

Game::Game(std::string title, int width, int height)
    : audio{}, graphics{title, width, height}, camera{graphics, 64}, dt{1.0 / 60.0}, lag{0.0},
      performance_frequency{SDL_GetPerformanceFrequency()}, prev_counter{SDL_GetPerformanceCounter()} {

    show_ui = true;
    load_scene("C:\\Users\\creep\\CLionProjects\\persGame\\assets\\intro_frames");

    audio.load_sounds({
    {"intro_audio", "whiplash_intro.wav"},
    {"level_music", "whiplash.wav"},
    {"fail_sound", "whiplash_fail_sound.wav"},
    {"level_2_fail_timestamp", "whiplash_fail_clip.wav"},
        {"level_2_retry_audio", "whiplash_retry_level_2.wav"},
        {"level_2_success", "level_2_win_sequence.wav"},
        {"level_3_audio", "level_3_video.wav"},
        {"level_3_fail_audio", "level_3_fail_sequence.wav"},
        {"qte_tone", "qte_sound.wav"},
        {"level_3_audio_resumption", "level_3_audio_resumption.wav"},
        {"chair_death", "blood_explosion.wav"},
        {"level_3_retry_audio", "level_3_retry_audio.wav"},
        {"level_4_audio", "level_4_audio.mp3"}
    });

    level_3_chair_qte_prompt = graphics.load_texture("C:\\Users\\creep\\CLionProjects\\persGame\\assets\\qte_s_key.png");

    get_events();
    create_player();

    AssetManager::get_game_object_details("player", graphics, *player);
    player->set_sprite("----");

    load_level();

    start_counter = SDL_GetPerformanceCounter();
    audio.play_background("intro_audio", false);
    sync_simulation_clock();
}

Game::~Game() {
    delete world;
    graphics.destroy_texture(current_texture);
    graphics.destroy_texture(level_3_chair_qte_prompt);
    graphics.destroy_texture(game_over_screen);
    for (auto [_, event]: events) {
        delete event;
    }
}

void Game::handle_event(SDL_Event* event) {
    if (event->type == SDL_EVENT_KEY_DOWN &&
        !event->key.repeat &&
        event->key.scancode == SDL_SCANCODE_R &&
        game_over_screen != nullptr) {
        retry_level();
        return;
    }

    if (event->type == SDL_EVENT_KEY_DOWN &&
        !event->key.repeat &&
        event->key.scancode == SDL_SCANCODE_S &&
        level_3_chair_qte_active) {
        succeed_level_three_chair_qte();
        return;
    }

    player->input->collect_discrete_event(event);
}

void Game::input() {
    player->input->get_input();
    camera.handle_input();
}

void Game::update() {
    for (auto it = world->game_objects.begin(); it != world->game_objects.end();) {
        GameObject* obj = *it;

        if (obj == world->player || obj->obj_name != "note") {
            ++it;
            continue;
        }

        if (obj->physics.position.y < world->player->physics.position.y) {
            delete obj;
            it = world->game_objects.erase(it);
            // world->player->points -= 50;

            // if (current_level == 2) { ACTIVATE THIS TO MAKE LEVEL 2 HARDER
            //     trigger_level_failure();
            //     break;
            // }
        } else {
            ++it;
        }
    }

    if (current_level == 2 &&
        !level_2_failure &&
        !level_2_success &&
        world->player->points >= 500) {
        trigger_level_two_success();
    } else if (frame_index >= 5300) {
        trigger_level_two_failure();
    }

    if (scene_playing) {
        Uint64 now = SDL_GetPerformanceCounter();
        if (level_3_chair_qte_active) {
            elapsed = scene_paused_elapsed;
        } else {
            elapsed = static_cast<float>(now - start_counter) / performance_frequency;
            frame_index = static_cast<size_t>(elapsed * fps);
        }


        if (current_level == 2 &&
            level_2_success &&
            frame_index >= LEVEL_3_TRANSITION_FRAME && !level_3_started) {
            trigger_level_three_intro();
        }

        if (current_level == 3 && !level_3_failure_sequence) {
            if (!level_3_chair_qte_active &&
                !level_3_chair_qte_resolved &&
                frame_index >= LEVEL_3_CHAIR_QTE_TRIGGER_FRAME) {
                audio.stop_background();
                audio.play_sounds("qte_tone");
                begin_level_three_chair_qte();
            }

            if (level_3_chair_qte_active &&
                now >= level_3_chair_qte_deadline_counter) {
                trigger_qte_failure();
            }
        }

        if (current_level == 3 && frame_index >= 6252) {
            if (world->player->points <= 0) {
                trigger_level_three_failure();
            }
        }

        if (current_level == 3 && world->player->points > 0 && frame_index >= LEVEL_3_SUCCESS_FRAME) {
            trigger_level_three_success();
        }

        if (frame_index >= frame_paths.size()) {
            graphics.destroy_texture(current_texture);
            current_texture = nullptr;
            loaded_frame_index = static_cast<size_t>(-1);
            scene_playing = false;

            audio.stop_background();
        }
    }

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

    std::cout << frame_index << "     " << world->player->points << "\n";
}

void Game::render() {
    graphics.clear();

    if (!level_3_chair_qte_active) {
        frame_index = std::min(
            static_cast<size_t>(elapsed * fps),
            frame_paths.size() - 1
        );
    }

    Vec<float> intro_overlay_offset{graphics.width * 0.35f, 300.0f};

    if (scene_playing) {
        if (level_2_failure && frame_index > 5830) {
            if (game_over_screen == nullptr) {
                game_over_screen = graphics.load_texture("C:\\Users\\creep\\CLionProjects\\persGame\\assets\\level_2_fail.png");
            }
            graphics.draw_fullscreen_texture(game_over_screen);
        } else if (frame_index != loaded_frame_index) {
            graphics.destroy_texture(current_texture);
            current_texture = graphics.load_texture(frame_paths[frame_index]);
            loaded_frame_index = frame_index;
            graphics.draw_fullscreen_texture(current_texture);
        } else {
            graphics.draw_fullscreen_texture(current_texture);
        }

        if (current_level == 1 && frame_index >= 1129 && frame_index <= 1200) {
            show_ui = false;
        }

        if (current_level == 1 && frame_index >= 4380 && frame_index <= 4500) {
            show_ui = true;
            if (current_level == 1) {
                load_level();
                world->player->points = 300;
            }
        }

        if (level_2_success && current_level == 2 && frame_index >= LEVEL_3_RETRY_FRAME) {
            load_level();
            show_ui = true;
        }

        if (current_level == 3 && frame_index > 4710) {
            show_ui = false;
        }

        if (current_level == 3 && frame_index > 6252) {
            show_ui = true;
        }

        if (level_3_failure_sequence && game_over_screen == nullptr && frame_index >= 118) {
            game_over_screen = graphics.load_texture("C:\\Users\\creep\\CLionProjects\\persGame\\assets\\profoundly_disappointing.png");
        }

    } else if (game_over_screen != nullptr) {
        graphics.draw_fullscreen_texture(game_over_screen);
    }

    if (show_ui) {
        // draw the world
        camera.render(world->tilemap);

        // draw the player
        camera.render(*player, intro_overlay_offset);

        // enemies
        for (auto& obj : world->game_objects) {
            if (obj != world->player) {camera.render(*obj, intro_overlay_offset);}
        }
    }

    if (level_3_chair_qte_active && level_3_chair_qte_prompt != nullptr) {
        float prompt_width = 0.0f;
        float prompt_height = 0.0f;
        if (!SDL_GetTextureSize(level_3_chair_qte_prompt, &prompt_width, &prompt_height) ||
            prompt_width <= 0.0f || prompt_height <= 0.0f) {
            prompt_width = 64.0f;
            prompt_height = 64.0f;
        }

        float target_height = std::min(graphics.height * 0.18f, 180.0f);
        float scale = target_height / prompt_height;
        SDL_FRect prompt_rect{
            graphics.width * 0.5f - (prompt_width * scale) / 2.0f,
            graphics.height * 0.78f - (prompt_height * scale) / 2.0f,
            prompt_width * scale,
            prompt_height * scale
        };
        graphics.draw_texture(level_3_chair_qte_prompt, prompt_rect);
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
    level_2_failure = false;
    level_2_success = false;
    level_3_chair_qte_active = false;
    level_3_chair_qte_resolved = false;
    level_3_failure_sequence = false;
    level_3_chair_qte_deadline_counter = 0;
    scene_pause_started_counter = 0;
    scene_paused_elapsed = 0.0f;
    graphics.destroy_texture(game_over_screen);
    game_over_screen = nullptr;

    // create the world
    delete world;
    world = new World(level, audio, player.get(), events);

    // assets for objects
    for (auto& obj : world->game_objects) {
        if (obj == world->player) continue;
        AssetManager::get_game_object_details(obj->obj_name + "-enemy", graphics, *obj);
        obj->set_sprite("active");
    }

    player->physics.position = {static_cast<float>(level.player_spawn_location.x), static_cast<float>(level.player_spawn_location.y)};
    camera.set_location(player->physics.position);
    sync_simulation_clock();
}

void Game::create_player() {
    using StateTransitionPair = std::pair<StateType, Transition>;
    constexpr std::array<StateTransitionPair, 16> state_transition_pairs{{
        {StateType::sXXXX, Transition::tXXXX},
        {StateType::sDXXX, Transition::tDXXX},
        {StateType::sDFXX, Transition::tDFXX},
        {StateType::sDFJX, Transition::tDFJX},
        {StateType::sDFJK, Transition::tDFJK},
        {StateType::sDFXK, Transition::tDFXK},
        {StateType::sDXJX, Transition::tDXJX},
        {StateType::sDXJK, Transition::tDXJK},
        {StateType::sDXXK, Transition::tDXXK},
        {StateType::sXFXX, Transition::tXFXX},
        {StateType::sXFJX, Transition::tXFJX},
        {StateType::sXFJK, Transition::tXFJK},
        {StateType::sXFXK, Transition::tXFXK},
        {StateType::sXXJX, Transition::tXXJX},
        {StateType::sXXJK, Transition::tXXJK},
        {StateType::sXXXK, Transition::tXXXK},
    }};

    Transitions transitions;
    for (const auto& current_state : state_transition_pairs) {
        for (const auto& next_state : state_transition_pairs) {
            if (current_state.first == next_state.first) {
                continue;
            }
            transitions[{current_state.first, next_state.second}] = next_state.first;
        }
    }

    States states = {
        {StateType::sXXXX, new sXXXX()},
        {StateType::sDXXX, new sDXXX()},
        {StateType::sDFXX, new sDFXX()},
        {StateType::sDFJX, new sDFJX()},
        {StateType::sDFJK, new sDFJK()},
        {StateType::sDFXK, new sDFXK()},
        {StateType::sDXJX, new sDXJX()},
        {StateType::sDXJK, new sDXJK()},
        {StateType::sDXXK, new sDXXK()},
        {StateType::sXFXX, new sXFXX()},
        {StateType::sXFJX, new sXFJX()},
        {StateType::sXFJK, new sXFJK()},
        {StateType::sXFXK, new sXFXK()},
        {StateType::sXXJX, new sXXJX()},
        {StateType::sXXJK, new sXXJK()},
        {StateType::sXXXK, new sXXXK()},
    };

    FSM* fsm = new FSM{transitions, states, StateType::sXXXX};

    // player input
    KeyboardInput* input = new KeyboardInput();

    player = std::make_unique<GameObject>("player", fsm, input, Color{255, 0, 255, 255});
}

void Game::load_scene(std::string file_path) {
    frame_paths = {};
    scene_playing = true;
    elapsed = 0.0f;
    frame_index = 0;
    start_counter = SDL_GetPerformanceCounter();
    loaded_frame_index = static_cast<size_t>(-1);
    level_3_chair_qte_deadline_counter = 0;
    scene_pause_started_counter = 0;
    scene_paused_elapsed = 0.0f;
    graphics.destroy_texture(current_texture);
    current_texture = nullptr;
    for (const auto& frame : std::filesystem::directory_iterator(file_path)) {
        if (frame.is_regular_file() && frame.path().extension() == ".png") {
            frame_paths.push_back(frame.path().string());
        }
    }
    std::sort(frame_paths.begin(), frame_paths.end());
    sync_simulation_clock();
}

void Game::sync_simulation_clock() {
    // Ignore time spent loading assets/levels so the next update doesn't
    // fast-forward the simulation through hundreds of fixed steps.
    prev_counter = SDL_GetPerformanceCounter();
}

void Game::clear_notes() {
    for (auto it = world->game_objects.begin(); it != world->game_objects.end();) {
        GameObject* obj = *it;
        if (obj == world->player || obj->obj_name != "note") {
            ++it;
            continue;
        }

        delete obj;
        it = world->game_objects.erase(it);
    }
}

void Game::trigger_level_two_success() {
    level_2_success = true;
    show_ui = false;
    clear_notes();
    load_scene("C:\\Users\\creep\\CLionProjects\\persGame\\assets\\level_2_win_frames");
    audio.stop_background();
    audio.play_background("level_2_success", false);
}

void Game::trigger_level_three_intro() {
    load_scene("C:\\Users\\creep\\CLionProjects\\persGame\\assets\\level_3_frames");
    world->player->points = 0;
    show_ui = false;
    level_3_started = true;
    audio.stop_background();
    audio.play_background("level_3_audio", false);
}

void Game::begin_level_three_chair_qte() {
    level_3_chair_qte_active = true;
    scene_paused_elapsed = elapsed;
    scene_pause_started_counter = SDL_GetPerformanceCounter();
    level_3_chair_qte_deadline_counter = scene_pause_started_counter +
        static_cast<Uint64>(LEVEL_3_CHAIR_QTE_WINDOW_SECONDS * performance_frequency);
}

void Game::succeed_level_three_chair_qte() {
    Uint64 now = SDL_GetPerformanceCounter();
    start_counter += now - scene_pause_started_counter;
    elapsed = scene_paused_elapsed;
    frame_index = static_cast<size_t>(elapsed * fps);
    level_3_chair_qte_active = false;
    level_3_chair_qte_resolved = true;
    level_3_chair_qte_deadline_counter = 0;
    scene_pause_started_counter = 0;
    world->player->points = 500;
    audio.play_background("level_3_audio_resumption", false);
}

void Game::trigger_qte_failure() {
    level_3_chair_qte_active = false;
    level_3_chair_qte_resolved = true;
    level_3_chair_qte_deadline_counter = 0;
    scene_pause_started_counter = 0;
    scene_playing = false;
    audio.play_background("chair_death", false);
    if (game_over_screen == nullptr) {
        game_over_screen = graphics.load_texture("C:\\Users\\creep\\CLionProjects\\persGame\\assets\\killed_in_action.png");
    }
}


void Game::trigger_level_three_failure() {
    audio.play_sounds("fail_sound");
    level_3_chair_qte_active = false;
    level_3_chair_qte_resolved = true;
    level_3_failure_sequence = true;
    show_ui = false;
    clear_notes();
    load_scene("C:\\Users\\creep\\CLionProjects\\persGame\\assets\\level_3_failure_frames");
    audio.stop_background();
    audio.play_background("level_3_fail_audio", false);
}

void Game::trigger_level_two_failure() {
    if (level_2_failure) {
        return;
    }

    level_2_failure = true;
    show_ui = false;
    clear_notes();
    audio.play_sounds("fail_sound", false);

    if (!scene_playing) {
        return;
    }

    Uint64 now = SDL_GetPerformanceCounter();
    double failure_elapsed = static_cast<double>(LEVEL_2_FAILURE_FRAME) / fps;
    start_counter = now - static_cast<Uint64>(failure_elapsed * performance_frequency);
    elapsed = static_cast<float>(failure_elapsed);
    loaded_frame_index = static_cast<size_t>(-1);
    graphics.destroy_texture(current_texture);
    current_texture = nullptr;

    audio.stop_background();
    if (current_level == 2) {
        audio.play_background("level_2_fail_timestamp", false);
    }
}

void Game::trigger_level_three_success() {
    level_3_success = true;
    show_ui = false;
    audio.stop_background();
    if (game_over_screen == nullptr) {
        game_over_screen = graphics.load_texture("C:\\Users\\creep\\CLionProjects\\persGame\\assets\\game_win.png");
    }
}

void Game::retry_level() {
    if (game_over_screen == nullptr) {
        return;
    }

    if (current_level == 2) {
        audio.stop_background();
        graphics.destroy_texture(game_over_screen);
        game_over_screen = nullptr;
        level_2_failure = false;
        show_ui = false;

        current_level = 1;

        if (!scene_playing) {
            scene_playing = true;
        }

        double retry_elapsed = static_cast<double>(LEVEL_2_RETRY_FRAME) / fps;
        Uint64 now = SDL_GetPerformanceCounter();
        start_counter = now - static_cast<Uint64>(retry_elapsed * performance_frequency);
        elapsed = static_cast<float>(retry_elapsed);
        loaded_frame_index = static_cast<size_t>(-1);
        graphics.destroy_texture(current_texture);
        current_texture = nullptr;
        audio.play_background("level_2_retry_audio", false);
    } else if (current_level == 3) {
        audio.stop_background();
        graphics.destroy_texture(game_over_screen);
        game_over_screen = nullptr;
        level_2_failure = false;
        show_ui = true;

        current_level = 2;
        load_level();
        world->player->points = 0;

        load_scene("C:\\Users\\creep\\CLionProjects\\persGame\\assets\\level_3_frames");

        double retry_elapsed = static_cast<double>(LEVEL_3_RETRY_FRAME) / fps;
        Uint64 now = SDL_GetPerformanceCounter();
        start_counter = now - static_cast<Uint64>(retry_elapsed * performance_frequency);
        elapsed = static_cast<float>(retry_elapsed);
        frame_index = LEVEL_3_RETRY_FRAME;
        audio.play_background("level_3_retry_audio", false);
    }
}
