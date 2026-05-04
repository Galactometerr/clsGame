#pragma once
#include "world.h"
#include "camera.h"
#include "game_object.h"
#include "graphics.h"
#include "audio.h"
#include "events.h"

class Game {
public:
    Game(std::string title, int width, int height);
    ~Game();
    void handle_event(SDL_Event* event);
    void input();
    void update();
    void render();

    Audio audio;

    bool scene_playing{true};
    std::vector<std::string> frame_paths;
    float elapsed{0.0f};
    float fps{30.0f};
    Uint64 start_counter{0};
    size_t loaded_frame_index{static_cast<size_t>(-1)};
    size_t frame_index{0};
    SDL_Texture* current_texture{nullptr};
    void load_scene(std::string file_path);

private:
    static constexpr size_t LEVEL_2_RETRY_FRAME = 4379;
    static constexpr size_t LEVEL_3_RETRY_FRAME = 610;
    static constexpr size_t LEVEL_3_SUCCESS_FRAME = 9700;

    static constexpr size_t LEVEL_2_FAILURE_FRAME = 5250;
    static constexpr size_t LEVEL_3_TRANSITION_FRAME = 569;
    static constexpr size_t LEVEL_3_CHAIR_QTE_TRIGGER_FRAME = 4739;
    static constexpr float LEVEL_3_CHAIR_QTE_WINDOW_SECONDS = 0.8f;

    Graphics graphics;
    std::unique_ptr<GameObject> player;
    World* world = nullptr;
    Camera camera;
    bool show_ui;
    bool level_2_failure{false};
    bool level_2_success{false};
    bool level_3_started{false};
    bool level_3_chair_qte_active{false};
    bool level_3_chair_qte_resolved{false};
    bool level_3_failure_sequence{false};
    bool level_3_success{false};
    Uint64 level_3_chair_qte_deadline_counter{0};
    Uint64 scene_pause_started_counter{0};
    float scene_paused_elapsed{0.0f};
    SDL_Texture* level_3_chair_qte_prompt{nullptr};
    SDL_Texture* game_over_screen{nullptr};

    // timing
    float dt;
    Uint64 performance_frequency;
    Uint64 prev_counter;
    float lag;

    // events
    Events events;
    void get_events();

    // level help
    void create_player();
    int current_level{0};
    void load_level();
    void sync_simulation_clock();
    void clear_notes();
    void trigger_level_two_success();
    void trigger_level_three_intro();
    void begin_level_three_chair_qte();
    void succeed_level_three_chair_qte();
    void trigger_level_three_failure();
    void trigger_qte_failure();
    void trigger_level_three_success();
    void trigger_level_two_failure();
    void retry_level();
};
