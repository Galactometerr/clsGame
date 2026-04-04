#include "states.h"
#include "action.h"
#include "game_object.h"

// Helper function
bool on_platform(World& world ,GameObject& obj) {
    constexpr float epsilon = 1e-4;
    Vec<float> left_foot{obj.physics.position.x + epsilon, obj.physics.position.y - epsilon};
    Vec<float> right_foot{obj.physics.position.x + obj.size.x - epsilon, obj.physics.position.y - epsilon};
    return world.collides(left_foot) || world.collides(right_foot);
}

// Standing
void Silent::on_enter(World&, GameObject& obj) {
    obj.color = {255, 0, 0, 255};
    obj.set_sprite("idle");
}

Action* Silent::input(World& world, GameObject& obj, ActionType action_type) {
    if (action_type == ActionType::Key_Press) {
        obj.fsm->transition(Transition::Key_Press, world, obj);
        return new Key_Press();
    }
    return nullptr;
}

void Playing::on_enter(World&, GameObject& obj) {
    obj.color = {255, 255, 0, 255};
    obj.set_sprite("walking");
}

Action* Playing::input(World& world, GameObject& obj, ActionType action_type) {
    if (action_type == ActionType::Key_Release) {
        obj.fsm->transition(Transition::Key_Release, world, obj);
    }
    return nullptr;
}






