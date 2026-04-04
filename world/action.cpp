#include "action.h"
#include "game_object.h"
#include "world.h"

void Key_Press::perform(World&, GameObject& obj) {
    obj.playing = true;
}

void Key_Release::perform(World&, GameObject& obj) {
    obj.playing = false;
}
