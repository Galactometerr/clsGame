#include "keyboard_input.h"
#include "game_object.h"
#include "fsm.h"
#include "world.h"

void KeyboardInput::get_input() {
    const bool *keyboard_state = SDL_GetKeyboardState(NULL);
    const bool d_pressed = keyboard_state[SDL_SCANCODE_D];
    const bool f_pressed = keyboard_state[SDL_SCANCODE_F];
    const bool j_pressed = keyboard_state[SDL_SCANCODE_J];
    const bool k_pressed = keyboard_state[SDL_SCANCODE_K];

    const int key_mask =
        (d_pressed ? 0b1000 : 0) |
        (f_pressed ? 0b0100 : 0) |
        (j_pressed ? 0b0010 : 0) |
        (k_pressed ? 0b0001 : 0);

    switch (key_mask) {
        case 0b0000: next_action_type = ActionType::XXXX; break;
        case 0b0001: next_action_type = ActionType::XXXK; break;
        case 0b0010: next_action_type = ActionType::XXJX; break;
        case 0b0011: next_action_type = ActionType::XXJK; break;
        case 0b0100: next_action_type = ActionType::XFXX; break;
        case 0b0101: next_action_type = ActionType::XFXK; break;
        case 0b0110: next_action_type = ActionType::XFJX; break;
        case 0b0111: next_action_type = ActionType::XFJK; break;
        case 0b1000: next_action_type = ActionType::DXXX; break;
        case 0b1001: next_action_type = ActionType::DXXK; break;
        case 0b1010: next_action_type = ActionType::DXJX; break;
        case 0b1011: next_action_type = ActionType::DXJK; break;
        case 0b1100: next_action_type = ActionType::DFXX; break;
        case 0b1101: next_action_type = ActionType::DFXK; break;
        case 0b1110: next_action_type = ActionType::DFJX; break;
        case 0b1111: next_action_type = ActionType::DFJK; break;
        default: next_action_type = ActionType::XXXX; break;
    }
}

void KeyboardInput::handle_input(World& world, GameObject& obj) {
    Action* action = obj.fsm->current_state->input(world, obj, next_action_type);

    // Keep held-key state alive for every fixed-step update until get_input()
    // refreshes it on the next frame. Only discrete note hits are one-shot.
    if (action != nullptr) {
        action->perform(world, obj);
        delete action;
    }

    float hit_y = 7.0f;
    float half_width = 0.5f;
    float half_height = 1.0f;

    if (pending_hits & 0b1000) {
        world.try_hit_lane(7.0f, hit_y, half_width, half_height, obj);
    }
    if (pending_hits & 0b0100) {
        world.try_hit_lane(8.0f, hit_y, half_width, half_height, obj);
    }
    if (pending_hits & 0b0010) {
        world.try_hit_lane(10.0f, hit_y, half_width, half_height, obj);
    }
    if (pending_hits & 0b0001) {
        world.try_hit_lane(11.0f, hit_y, half_width, half_height, obj);
    }

    pending_hits = 0;
}

void KeyboardInput::collect_discrete_event(SDL_Event* event) {
    if (event->type != SDL_EVENT_KEY_DOWN || event->key.repeat) {
        return;
    }

    switch (event->key.scancode) {
        case SDL_SCANCODE_D: pending_hits |= 0b1000; break;
        case SDL_SCANCODE_F: pending_hits |= 0b0100; break;
        case SDL_SCANCODE_J: pending_hits |= 0b0010; break;
        case SDL_SCANCODE_K: pending_hits |= 0b0001; break;
        default: break;
    }
}
