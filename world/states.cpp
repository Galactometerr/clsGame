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

void sXXXX::on_enter(World&, GameObject& obj) {
    obj.color = {255, 0, 0, 255};
    obj.set_sprite("----");
}

Action* sXXXX::input(World& world, GameObject& obj, ActionType action_type) {
    if (action_type == ActionType::DXXX) {
        obj.fsm->transition(Transition::tDXXX, world, obj);
        return new DXXX();
    }
    if (action_type == ActionType::DFXX) {
        obj.fsm->transition(Transition::tDFXX, world, obj);
        return new DFXX();
    }
    if (action_type == ActionType::DFJX) {
        obj.fsm->transition(Transition::tDFJX, world, obj);
        return new DFJX();
    }
    if (action_type == ActionType::DFJK) {
        obj.fsm->transition(Transition::tDFJK, world, obj);
        return new DFJK();
    }
    if (action_type == ActionType::DFXK) {
        obj.fsm->transition(Transition::tDFXK, world, obj);
        return new DFXK();
    }
    if (action_type == ActionType::DXJX) {
        obj.fsm->transition(Transition::tDXJX, world, obj);
        return new DXJX();
    }
    if (action_type == ActionType::DXJK) {
        obj.fsm->transition(Transition::tDXJK, world, obj);
        return new DXJK();
    }
    if (action_type == ActionType::DXXK) {
        obj.fsm->transition(Transition::tDXXK, world, obj);
        return new DXXK();
    }
    if (action_type == ActionType::XFXX) {
        obj.fsm->transition(Transition::tXFXX, world, obj);
        return new XFXX();
    }
    if (action_type == ActionType::XFJX) {
        obj.fsm->transition(Transition::tXFJX, world, obj);
        return new XFJX();
    }
    if (action_type == ActionType::XFJK) {
        obj.fsm->transition(Transition::tXFJK, world, obj);
        return new XFJK();
    }
    if (action_type == ActionType::XFXK) {
        obj.fsm->transition(Transition::tXFXK, world, obj);
        return new XFXK();
    }
    if (action_type == ActionType::XXJX) {
        obj.fsm->transition(Transition::tXXJX, world, obj);
        return new XXJX();
    }
    if (action_type == ActionType::XXJK) {
        obj.fsm->transition(Transition::tXXJK, world, obj);
        return new XXJK();
    }
    if (action_type == ActionType::XXXK) {
        obj.fsm->transition(Transition::tXXXK, world, obj);
        return new XXXK();
    }
    return nullptr;
}

void sDXXX::on_enter(World&, GameObject& obj) {
    obj.color = {255, 0, 0, 255};
    obj.set_sprite("D---");
}

Action* sDXXX::input(World& world, GameObject& obj, ActionType action_type) {
    if (action_type == ActionType::XXXX) {
        obj.fsm->transition(Transition::tXXXX, world, obj);
        return new XXXX();
    }
    if (action_type == ActionType::DFXX) {
        obj.fsm->transition(Transition::tDFXX, world, obj);
        return new DFXX();
    }
    if (action_type == ActionType::DFJX) {
        obj.fsm->transition(Transition::tDFJX, world, obj);
        return new DFJX();
    }
    if (action_type == ActionType::DFJK) {
        obj.fsm->transition(Transition::tDFJK, world, obj);
        return new DFJK();
    }
    if (action_type == ActionType::DFXK) {
        obj.fsm->transition(Transition::tDFXK, world, obj);
        return new DFXK();
    }
    if (action_type == ActionType::DXJX) {
        obj.fsm->transition(Transition::tDXJX, world, obj);
        return new DXJX();
    }
    if (action_type == ActionType::DXJK) {
        obj.fsm->transition(Transition::tDXJK, world, obj);
        return new DXJK();
    }
    if (action_type == ActionType::DXXK) {
        obj.fsm->transition(Transition::tDXXK, world, obj);
        return new DXXK();
    }
    if (action_type == ActionType::XFXX) {
        obj.fsm->transition(Transition::tXFXX, world, obj);
        return new XFXX();
    }
    if (action_type == ActionType::XFJX) {
        obj.fsm->transition(Transition::tXFJX, world, obj);
        return new XFJX();
    }
    if (action_type == ActionType::XFJK) {
        obj.fsm->transition(Transition::tXFJK, world, obj);
        return new XFJK();
    }
    if (action_type == ActionType::XFXK) {
        obj.fsm->transition(Transition::tXFXK, world, obj);
        return new XFXK();
    }
    if (action_type == ActionType::XXJX) {
        obj.fsm->transition(Transition::tXXJX, world, obj);
        return new XXJX();
    }
    if (action_type == ActionType::XXJK) {
        obj.fsm->transition(Transition::tXXJK, world, obj);
        return new XXJK();
    }
    if (action_type == ActionType::XXXK) {
        obj.fsm->transition(Transition::tXXXK, world, obj);
        return new XXXK();
    }
    return nullptr;
}

void sDFXX::on_enter(World&, GameObject& obj) {
    obj.color = {255, 0, 0, 255};
    obj.set_sprite("DF--");
}

Action* sDFXX::input(World& world, GameObject& obj, ActionType action_type) {
    if (action_type == ActionType::XXXX) {
        obj.fsm->transition(Transition::tXXXX, world, obj);
        return new XXXX();
    }
    if (action_type == ActionType::DXXX) {
        obj.fsm->transition(Transition::tDXXX, world, obj);
        return new DXXX();
    }
    if (action_type == ActionType::DFJX) {
        obj.fsm->transition(Transition::tDFJX, world, obj);
        return new DFJX();
    }
    if (action_type == ActionType::DFJK) {
        obj.fsm->transition(Transition::tDFJK, world, obj);
        return new DFJK();
    }
    if (action_type == ActionType::DFXK) {
        obj.fsm->transition(Transition::tDFXK, world, obj);
        return new DFXK();
    }
    if (action_type == ActionType::DXJX) {
        obj.fsm->transition(Transition::tDXJX, world, obj);
        return new DXJX();
    }
    if (action_type == ActionType::DXJK) {
        obj.fsm->transition(Transition::tDXJK, world, obj);
        return new DXJK();
    }
    if (action_type == ActionType::DXXK) {
        obj.fsm->transition(Transition::tDXXK, world, obj);
        return new DXXK();
    }
    if (action_type == ActionType::XFXX) {
        obj.fsm->transition(Transition::tXFXX, world, obj);
        return new XFXX();
    }
    if (action_type == ActionType::XFJX) {
        obj.fsm->transition(Transition::tXFJX, world, obj);
        return new XFJX();
    }
    if (action_type == ActionType::XFJK) {
        obj.fsm->transition(Transition::tXFJK, world, obj);
        return new XFJK();
    }
    if (action_type == ActionType::XFXK) {
        obj.fsm->transition(Transition::tXFXK, world, obj);
        return new XFXK();
    }
    if (action_type == ActionType::XXJX) {
        obj.fsm->transition(Transition::tXXJX, world, obj);
        return new XXJX();
    }
    if (action_type == ActionType::XXJK) {
        obj.fsm->transition(Transition::tXXJK, world, obj);
        return new XXJK();
    }
    if (action_type == ActionType::XXXK) {
        obj.fsm->transition(Transition::tXXXK, world, obj);
        return new XXXK();
    }
    return nullptr;
}

void sDFJX::on_enter(World&, GameObject& obj) {
    obj.color = {255, 0, 0, 255};
    obj.set_sprite("DFJ-");
}

Action* sDFJX::input(World& world, GameObject& obj, ActionType action_type) {
    if (action_type == ActionType::XXXX) {
        obj.fsm->transition(Transition::tXXXX, world, obj);
        return new XXXX();
    }
    if (action_type == ActionType::DXXX) {
        obj.fsm->transition(Transition::tDXXX, world, obj);
        return new DXXX();
    }
    if (action_type == ActionType::DFXX) {
        obj.fsm->transition(Transition::tDFXX, world, obj);
        return new DFXX();
    }
    if (action_type == ActionType::DFJK) {
        obj.fsm->transition(Transition::tDFJK, world, obj);
        return new DFJK();
    }
    if (action_type == ActionType::DFXK) {
        obj.fsm->transition(Transition::tDFXK, world, obj);
        return new DFXK();
    }
    if (action_type == ActionType::DXJX) {
        obj.fsm->transition(Transition::tDXJX, world, obj);
        return new DXJX();
    }
    if (action_type == ActionType::DXJK) {
        obj.fsm->transition(Transition::tDXJK, world, obj);
        return new DXJK();
    }
    if (action_type == ActionType::DXXK) {
        obj.fsm->transition(Transition::tDXXK, world, obj);
        return new DXXK();
    }
    if (action_type == ActionType::XFXX) {
        obj.fsm->transition(Transition::tXFXX, world, obj);
        return new XFXX();
    }
    if (action_type == ActionType::XFJX) {
        obj.fsm->transition(Transition::tXFJX, world, obj);
        return new XFJX();
    }
    if (action_type == ActionType::XFJK) {
        obj.fsm->transition(Transition::tXFJK, world, obj);
        return new XFJK();
    }
    if (action_type == ActionType::XFXK) {
        obj.fsm->transition(Transition::tXFXK, world, obj);
        return new XFXK();
    }
    if (action_type == ActionType::XXJX) {
        obj.fsm->transition(Transition::tXXJX, world, obj);
        return new XXJX();
    }
    if (action_type == ActionType::XXJK) {
        obj.fsm->transition(Transition::tXXJK, world, obj);
        return new XXJK();
    }
    if (action_type == ActionType::XXXK) {
        obj.fsm->transition(Transition::tXXXK, world, obj);
        return new XXXK();
    }
    return nullptr;
}

void sDFJK::on_enter(World&, GameObject& obj) {
    obj.color = {255, 0, 0, 255};
    obj.set_sprite("DFJK");
}

Action* sDFJK::input(World& world, GameObject& obj, ActionType action_type) {
    if (action_type == ActionType::XXXX) {
        obj.fsm->transition(Transition::tXXXX, world, obj);
        return new XXXX();
    }
    if (action_type == ActionType::DXXX) {
        obj.fsm->transition(Transition::tDXXX, world, obj);
        return new DXXX();
    }
    if (action_type == ActionType::DFXX) {
        obj.fsm->transition(Transition::tDFXX, world, obj);
        return new DFXX();
    }
    if (action_type == ActionType::DFJX) {
        obj.fsm->transition(Transition::tDFJX, world, obj);
        return new DFJX();
    }
    if (action_type == ActionType::DFXK) {
        obj.fsm->transition(Transition::tDFXK, world, obj);
        return new DFXK();
    }
    if (action_type == ActionType::DXJX) {
        obj.fsm->transition(Transition::tDXJX, world, obj);
        return new DXJX();
    }
    if (action_type == ActionType::DXJK) {
        obj.fsm->transition(Transition::tDXJK, world, obj);
        return new DXJK();
    }
    if (action_type == ActionType::DXXK) {
        obj.fsm->transition(Transition::tDXXK, world, obj);
        return new DXXK();
    }
    if (action_type == ActionType::XFXX) {
        obj.fsm->transition(Transition::tXFXX, world, obj);
        return new XFXX();
    }
    if (action_type == ActionType::XFJX) {
        obj.fsm->transition(Transition::tXFJX, world, obj);
        return new XFJX();
    }
    if (action_type == ActionType::XFJK) {
        obj.fsm->transition(Transition::tXFJK, world, obj);
        return new XFJK();
    }
    if (action_type == ActionType::XFXK) {
        obj.fsm->transition(Transition::tXFXK, world, obj);
        return new XFXK();
    }
    if (action_type == ActionType::XXJX) {
        obj.fsm->transition(Transition::tXXJX, world, obj);
        return new XXJX();
    }
    if (action_type == ActionType::XXJK) {
        obj.fsm->transition(Transition::tXXJK, world, obj);
        return new XXJK();
    }
    if (action_type == ActionType::XXXK) {
        obj.fsm->transition(Transition::tXXXK, world, obj);
        return new XXXK();
    }
    return nullptr;
}

void sDFXK::on_enter(World&, GameObject& obj) {
    obj.color = {255, 0, 0, 255};
    obj.set_sprite("DF-K");
}

Action* sDFXK::input(World& world, GameObject& obj, ActionType action_type) {
    if (action_type == ActionType::XXXX) {
        obj.fsm->transition(Transition::tXXXX, world, obj);
        return new XXXX();
    }
    if (action_type == ActionType::DXXX) {
        obj.fsm->transition(Transition::tDXXX, world, obj);
        return new DXXX();
    }
    if (action_type == ActionType::DFXX) {
        obj.fsm->transition(Transition::tDFXX, world, obj);
        return new DFXX();
    }
    if (action_type == ActionType::DFJX) {
        obj.fsm->transition(Transition::tDFJX, world, obj);
        return new DFJX();
    }
    if (action_type == ActionType::DFJK) {
        obj.fsm->transition(Transition::tDFJK, world, obj);
        return new DFJK();
    }
    if (action_type == ActionType::DFXK) {
        obj.fsm->transition(Transition::tDFXK, world, obj);
        return new DFXK();
    }
    if (action_type == ActionType::DXJX) {
        obj.fsm->transition(Transition::tDXJX, world, obj);
        return new DXJX();
    }
    if (action_type == ActionType::DXJK) {
        obj.fsm->transition(Transition::tDXJK, world, obj);
        return new DXJK();
    }
    if (action_type == ActionType::DXXK) {
        obj.fsm->transition(Transition::tDXXK, world, obj);
        return new DXXK();
    }
    if (action_type == ActionType::XFXX) {
        obj.fsm->transition(Transition::tXFXX, world, obj);
        return new XFXX();
    }
    if (action_type == ActionType::XFJX) {
        obj.fsm->transition(Transition::tXFJX, world, obj);
        return new XFJX();
    }
    if (action_type == ActionType::XFJK) {
        obj.fsm->transition(Transition::tXFJK, world, obj);
        return new XFJK();
    }
    if (action_type == ActionType::XFXK) {
        obj.fsm->transition(Transition::tXFXK, world, obj);
        return new XFXK();
    }
    if (action_type == ActionType::XXJX) {
        obj.fsm->transition(Transition::tXXJX, world, obj);
        return new XXJX();
    }
    if (action_type == ActionType::XXJK) {
        obj.fsm->transition(Transition::tXXJK, world, obj);
        return new XXJK();
    }
    if (action_type == ActionType::XXXK) {
        obj.fsm->transition(Transition::tXXXK, world, obj);
        return new XXXK();
    }
    return nullptr;
}

void sDXJX::on_enter(World&, GameObject& obj) {
    obj.color = {255, 0, 0, 255};
    obj.set_sprite("D-J-");
}

Action* sDXJX::input(World& world, GameObject& obj, ActionType action_type) {
    if (action_type == ActionType::XXXX) {
        obj.fsm->transition(Transition::tXXXX, world, obj);
        return new XXXX();
    }
    if (action_type == ActionType::DXXX) {
        obj.fsm->transition(Transition::tDXXX, world, obj);
        return new DXXX();
    }
    if (action_type == ActionType::DFXX) {
        obj.fsm->transition(Transition::tDFXX, world, obj);
        return new DFXX();
    }
    if (action_type == ActionType::DFJX) {
        obj.fsm->transition(Transition::tDFJX, world, obj);
        return new DFJX();
    }
    if (action_type == ActionType::DFJK) {
        obj.fsm->transition(Transition::tDFJK, world, obj);
        return new DFJK();
    }
    if (action_type == ActionType::DFXK) {
        obj.fsm->transition(Transition::tDFXK, world, obj);
        return new DFXK();
    }
    if (action_type == ActionType::DXJK) {
        obj.fsm->transition(Transition::tDXJK, world, obj);
        return new DXJK();
    }
    if (action_type == ActionType::DXXK) {
        obj.fsm->transition(Transition::tDXXK, world, obj);
        return new DXXK();
    }
    if (action_type == ActionType::XFXX) {
        obj.fsm->transition(Transition::tXFXX, world, obj);
        return new XFXX();
    }
    if (action_type == ActionType::XFJX) {
        obj.fsm->transition(Transition::tXFJX, world, obj);
        return new XFJX();
    }
    if (action_type == ActionType::XFJK) {
        obj.fsm->transition(Transition::tXFJK, world, obj);
        return new XFJK();
    }
    if (action_type == ActionType::XFXK) {
        obj.fsm->transition(Transition::tXFXK, world, obj);
        return new XFXK();
    }
    if (action_type == ActionType::XXJX) {
        obj.fsm->transition(Transition::tXXJX, world, obj);
        return new XXJX();
    }
    if (action_type == ActionType::XXJK) {
        obj.fsm->transition(Transition::tXXJK, world, obj);
        return new XXJK();
    }
    if (action_type == ActionType::XXXK) {
        obj.fsm->transition(Transition::tXXXK, world, obj);
        return new XXXK();
    }
    return nullptr;
}

void sDXJK::on_enter(World&, GameObject& obj) {
    obj.color = {255, 0, 0, 255};
    obj.set_sprite("D-JK");
}

Action* sDXJK::input(World& world, GameObject& obj, ActionType action_type) {
    if (action_type == ActionType::XXXX) {
        obj.fsm->transition(Transition::tXXXX, world, obj);
        return new XXXX();
    }
    if (action_type == ActionType::DXXX) {
        obj.fsm->transition(Transition::tDXXX, world, obj);
        return new DXXX();
    }
    if (action_type == ActionType::DFXX) {
        obj.fsm->transition(Transition::tDFXX, world, obj);
        return new DFXX();
    }
    if (action_type == ActionType::DFJX) {
        obj.fsm->transition(Transition::tDFJX, world, obj);
        return new DFJX();
    }
    if (action_type == ActionType::DFJK) {
        obj.fsm->transition(Transition::tDFJK, world, obj);
        return new DFJK();
    }
    if (action_type == ActionType::DFXK) {
        obj.fsm->transition(Transition::tDFXK, world, obj);
        return new DFXK();
    }
    if (action_type == ActionType::DXJX) {
        obj.fsm->transition(Transition::tDXJX, world, obj);
        return new DXJX();
    }
    if (action_type == ActionType::DXXK) {
        obj.fsm->transition(Transition::tDXXK, world, obj);
        return new DXXK();
    }
    if (action_type == ActionType::XFXX) {
        obj.fsm->transition(Transition::tXFXX, world, obj);
        return new XFXX();
    }
    if (action_type == ActionType::XFJX) {
        obj.fsm->transition(Transition::tXFJX, world, obj);
        return new XFJX();
    }
    if (action_type == ActionType::XFJK) {
        obj.fsm->transition(Transition::tXFJK, world, obj);
        return new XFJK();
    }
    if (action_type == ActionType::XFXK) {
        obj.fsm->transition(Transition::tXFXK, world, obj);
        return new XFXK();
    }
    if (action_type == ActionType::XXJX) {
        obj.fsm->transition(Transition::tXXJX, world, obj);
        return new XXJX();
    }
    if (action_type == ActionType::XXJK) {
        obj.fsm->transition(Transition::tXXJK, world, obj);
        return new XXJK();
    }
    if (action_type == ActionType::XXXK) {
        obj.fsm->transition(Transition::tXXXK, world, obj);
        return new XXXK();
    }
    return nullptr;
}

void sDXXK::on_enter(World&, GameObject& obj) {
    obj.color = {255, 0, 0, 255};
    obj.set_sprite("D--K");
}

Action* sDXXK::input(World& world, GameObject& obj, ActionType action_type) {
    if (action_type == ActionType::XXXX) {
        obj.fsm->transition(Transition::tXXXX, world, obj);
        return new XXXX();
    }
    if (action_type == ActionType::DXXX) {
        obj.fsm->transition(Transition::tDXXX, world, obj);
        return new DXXX();
    }
    if (action_type == ActionType::DFXX) {
        obj.fsm->transition(Transition::tDFXX, world, obj);
        return new DFXX();
    }
    if (action_type == ActionType::DFJX) {
        obj.fsm->transition(Transition::tDFJX, world, obj);
        return new DFJX();
    }
    if (action_type == ActionType::DFJK) {
        obj.fsm->transition(Transition::tDFJK, world, obj);
        return new DFJK();
    }
    if (action_type == ActionType::DFXK) {
        obj.fsm->transition(Transition::tDFXK, world, obj);
        return new DFXK();
    }
    if (action_type == ActionType::DXJX) {
        obj.fsm->transition(Transition::tDXJX, world, obj);
        return new DXJX();
    }
    if (action_type == ActionType::DXJK) {
        obj.fsm->transition(Transition::tDXJK, world, obj);
        return new DXJK();
    }
    if (action_type == ActionType::XFXX) {
        obj.fsm->transition(Transition::tXFXX, world, obj);
        return new XFXX();
    }
    if (action_type == ActionType::XFJX) {
        obj.fsm->transition(Transition::tXFJX, world, obj);
        return new XFJX();
    }
    if (action_type == ActionType::XFJK) {
        obj.fsm->transition(Transition::tXFJK, world, obj);
        return new XFJK();
    }
    if (action_type == ActionType::XFXK) {
        obj.fsm->transition(Transition::tXFXK, world, obj);
        return new XFXK();
    }
    if (action_type == ActionType::XXJX) {
        obj.fsm->transition(Transition::tXXJX, world, obj);
        return new XXJX();
    }
    if (action_type == ActionType::XXJK) {
        obj.fsm->transition(Transition::tXXJK, world, obj);
        return new XXJK();
    }
    if (action_type == ActionType::XXXK) {
        obj.fsm->transition(Transition::tXXXK, world, obj);
        return new XXXK();
    }
    return nullptr;
}

void sXFXX::on_enter(World&, GameObject& obj) {
    obj.color = {255, 0, 0, 255};
    obj.set_sprite("-F--");
}

Action* sXFXX::input(World& world, GameObject& obj, ActionType action_type) {
    if (action_type == ActionType::XXXX) {
        obj.fsm->transition(Transition::tXXXX, world, obj);
        return new XXXX();
    }
    if (action_type == ActionType::DXXX) {
        obj.fsm->transition(Transition::tDXXX, world, obj);
        return new DXXX();
    }
    if (action_type == ActionType::DFXX) {
        obj.fsm->transition(Transition::tDFXX, world, obj);
        return new DFXX();
    }
    if (action_type == ActionType::DFJX) {
        obj.fsm->transition(Transition::tDFJX, world, obj);
        return new DFJX();
    }
    if (action_type == ActionType::DFJK) {
        obj.fsm->transition(Transition::tDFJK, world, obj);
        return new DFJK();
    }
    if (action_type == ActionType::DFXK) {
        obj.fsm->transition(Transition::tDFXK, world, obj);
        return new DFXK();
    }
    if (action_type == ActionType::DXJX) {
        obj.fsm->transition(Transition::tDXJX, world, obj);
        return new DXJX();
    }
    if (action_type == ActionType::DXJK) {
        obj.fsm->transition(Transition::tDXJK, world, obj);
        return new DXJK();
    }
    if (action_type == ActionType::DXXK) {
        obj.fsm->transition(Transition::tDXXK, world, obj);
        return new DXXK();
    }
    if (action_type == ActionType::XFJX) {
        obj.fsm->transition(Transition::tXFJX, world, obj);
        return new XFJX();
    }
    if (action_type == ActionType::XFJK) {
        obj.fsm->transition(Transition::tXFJK, world, obj);
        return new XFJK();
    }
    if (action_type == ActionType::XFXK) {
        obj.fsm->transition(Transition::tXFXK, world, obj);
        return new XFXK();
    }
    if (action_type == ActionType::XXJX) {
        obj.fsm->transition(Transition::tXXJX, world, obj);
        return new XXJX();
    }
    if (action_type == ActionType::XXJK) {
        obj.fsm->transition(Transition::tXXJK, world, obj);
        return new XXJK();
    }
    if (action_type == ActionType::XXXK) {
        obj.fsm->transition(Transition::tXXXK, world, obj);
        return new XXXK();
    }
    return nullptr;
}

void sXFJX::on_enter(World&, GameObject& obj) {
    obj.color = {255, 0, 0, 255};
    obj.set_sprite("-FJ-");
}

Action* sXFJX::input(World& world, GameObject& obj, ActionType action_type) {
    if (action_type == ActionType::XXXX) {
        obj.fsm->transition(Transition::tXXXX, world, obj);
        return new XXXX();
    }
    if (action_type == ActionType::DXXX) {
        obj.fsm->transition(Transition::tDXXX, world, obj);
        return new DXXX();
    }
    if (action_type == ActionType::DFXX) {
        obj.fsm->transition(Transition::tDFXX, world, obj);
        return new DFXX();
    }
    if (action_type == ActionType::DFJX) {
        obj.fsm->transition(Transition::tDFJX, world, obj);
        return new DFJX();
    }
    if (action_type == ActionType::DFJK) {
        obj.fsm->transition(Transition::tDFJK, world, obj);
        return new DFJK();
    }
    if (action_type == ActionType::DFXK) {
        obj.fsm->transition(Transition::tDFXK, world, obj);
        return new DFXK();
    }
    if (action_type == ActionType::DXJX) {
        obj.fsm->transition(Transition::tDXJX, world, obj);
        return new DXJX();
    }
    if (action_type == ActionType::DXJK) {
        obj.fsm->transition(Transition::tDXJK, world, obj);
        return new DXJK();
    }
    if (action_type == ActionType::DXXK) {
        obj.fsm->transition(Transition::tDXXK, world, obj);
        return new DXXK();
    }
    if (action_type == ActionType::XFXX) {
        obj.fsm->transition(Transition::tXFXX, world, obj);
        return new XFXX();
    }
    if (action_type == ActionType::XFJK) {
        obj.fsm->transition(Transition::tXFJK, world, obj);
        return new XFJK();
    }
    if (action_type == ActionType::XFXK) {
        obj.fsm->transition(Transition::tXFXK, world, obj);
        return new XFXK();
    }
    if (action_type == ActionType::XXJX) {
        obj.fsm->transition(Transition::tXXJX, world, obj);
        return new XXJX();
    }
    if (action_type == ActionType::XXJK) {
        obj.fsm->transition(Transition::tXXJK, world, obj);
        return new XXJK();
    }
    if (action_type == ActionType::XXXK) {
        obj.fsm->transition(Transition::tXXXK, world, obj);
        return new XXXK();
    }
    return nullptr;
}

void sXFJK::on_enter(World&, GameObject& obj) {
    obj.color = {255, 0, 0, 255};
    obj.set_sprite("-FJK");
}

Action* sXFJK::input(World& world, GameObject& obj, ActionType action_type) {
    if (action_type == ActionType::XXXX) {
        obj.fsm->transition(Transition::tXXXX, world, obj);
        return new XXXX();
    }
    if (action_type == ActionType::DXXX) {
        obj.fsm->transition(Transition::tDXXX, world, obj);
        return new DXXX();
    }
    if (action_type == ActionType::DFXX) {
        obj.fsm->transition(Transition::tDFXX, world, obj);
        return new DFXX();
    }
    if (action_type == ActionType::DFJX) {
        obj.fsm->transition(Transition::tDFJX, world, obj);
        return new DFJX();
    }
    if (action_type == ActionType::DFJK) {
        obj.fsm->transition(Transition::tDFJK, world, obj);
        return new DFJK();
    }
    if (action_type == ActionType::DFXK) {
        obj.fsm->transition(Transition::tDFXK, world, obj);
        return new DFXK();
    }
    if (action_type == ActionType::DXJX) {
        obj.fsm->transition(Transition::tDXJX, world, obj);
        return new DXJX();
    }
    if (action_type == ActionType::DXJK) {
        obj.fsm->transition(Transition::tDXJK, world, obj);
        return new DXJK();
    }
    if (action_type == ActionType::DXXK) {
        obj.fsm->transition(Transition::tDXXK, world, obj);
        return new DXXK();
    }
    if (action_type == ActionType::XFXX) {
        obj.fsm->transition(Transition::tXFXX, world, obj);
        return new XFXX();
    }
    if (action_type == ActionType::XFJX) {
        obj.fsm->transition(Transition::tXFJX, world, obj);
        return new XFJX();
    }
    if (action_type == ActionType::XFXK) {
        obj.fsm->transition(Transition::tXFXK, world, obj);
        return new XFXK();
    }
    if (action_type == ActionType::XXJX) {
        obj.fsm->transition(Transition::tXXJX, world, obj);
        return new XXJX();
    }
    if (action_type == ActionType::XXJK) {
        obj.fsm->transition(Transition::tXXJK, world, obj);
        return new XXJK();
    }
    if (action_type == ActionType::XXXK) {
        obj.fsm->transition(Transition::tXXXK, world, obj);
        return new XXXK();
    }
    return nullptr;
}

void sXFXK::on_enter(World&, GameObject& obj) {
    obj.color = {255, 0, 0, 255};
    obj.set_sprite("-F-K");
}

Action* sXFXK::input(World& world, GameObject& obj, ActionType action_type) {
    if (action_type == ActionType::XXXX) {
        obj.fsm->transition(Transition::tXXXX, world, obj);
        return new XXXX();
    }
    if (action_type == ActionType::DXXX) {
        obj.fsm->transition(Transition::tDXXX, world, obj);
        return new DXXX();
    }
    if (action_type == ActionType::DFXX) {
        obj.fsm->transition(Transition::tDFXX, world, obj);
        return new DFXX();
    }
    if (action_type == ActionType::DFJX) {
        obj.fsm->transition(Transition::tDFJX, world, obj);
        return new DFJX();
    }
    if (action_type == ActionType::DFJK) {
        obj.fsm->transition(Transition::tDFJK, world, obj);
        return new DFJK();
    }
    if (action_type == ActionType::DFXK) {
        obj.fsm->transition(Transition::tDFXK, world, obj);
        return new DFXK();
    }
    if (action_type == ActionType::DXJX) {
        obj.fsm->transition(Transition::tDXJX, world, obj);
        return new DXJX();
    }
    if (action_type == ActionType::DXJK) {
        obj.fsm->transition(Transition::tDXJK, world, obj);
        return new DXJK();
    }
    if (action_type == ActionType::DXXK) {
        obj.fsm->transition(Transition::tDXXK, world, obj);
        return new DXXK();
    }
    if (action_type == ActionType::XFXX) {
        obj.fsm->transition(Transition::tXFXX, world, obj);
        return new XFXX();
    }
    if (action_type == ActionType::XFJX) {
        obj.fsm->transition(Transition::tXFJX, world, obj);
        return new XFJX();
    }
    if (action_type == ActionType::XFJK) {
        obj.fsm->transition(Transition::tXFJK, world, obj);
        return new XFJK();
    }
    if (action_type == ActionType::XXJX) {
        obj.fsm->transition(Transition::tXXJX, world, obj);
        return new XXJX();
    }
    if (action_type == ActionType::XXJK) {
        obj.fsm->transition(Transition::tXXJK, world, obj);
        return new XXJK();
    }
    if (action_type == ActionType::XXXK) {
        obj.fsm->transition(Transition::tXXXK, world, obj);
        return new XXXK();
    }
    return nullptr;
}

void sXXJX::on_enter(World&, GameObject& obj) {
    obj.color = {255, 0, 0, 255};
    obj.set_sprite("--J-");
}

Action* sXXJX::input(World& world, GameObject& obj, ActionType action_type) {
    if (action_type == ActionType::XXXX) {
        obj.fsm->transition(Transition::tXXXX, world, obj);
        return new XXXX();
    }
    if (action_type == ActionType::DXXX) {
        obj.fsm->transition(Transition::tDXXX, world, obj);
        return new DXXX();
    }
    if (action_type == ActionType::DFXX) {
        obj.fsm->transition(Transition::tDFXX, world, obj);
        return new DFXX();
    }
    if (action_type == ActionType::DFJX) {
        obj.fsm->transition(Transition::tDFJX, world, obj);
        return new DFJX();
    }
    if (action_type == ActionType::DFJK) {
        obj.fsm->transition(Transition::tDFJK, world, obj);
        return new DFJK();
    }
    if (action_type == ActionType::DFXK) {
        obj.fsm->transition(Transition::tDFXK, world, obj);
        return new DFXK();
    }
    if (action_type == ActionType::DXJX) {
        obj.fsm->transition(Transition::tDXJX, world, obj);
        return new DXJX();
    }
    if (action_type == ActionType::DXJK) {
        obj.fsm->transition(Transition::tDXJK, world, obj);
        return new DXJK();
    }
    if (action_type == ActionType::DXXK) {
        obj.fsm->transition(Transition::tDXXK, world, obj);
        return new DXXK();
    }
    if (action_type == ActionType::XFXX) {
        obj.fsm->transition(Transition::tXFXX, world, obj);
        return new XFXX();
    }
    if (action_type == ActionType::XFJX) {
        obj.fsm->transition(Transition::tXFJX, world, obj);
        return new XFJX();
    }
    if (action_type == ActionType::XFJK) {
        obj.fsm->transition(Transition::tXFJK, world, obj);
        return new XFJK();
    }
    if (action_type == ActionType::XFXK) {
        obj.fsm->transition(Transition::tXFXK, world, obj);
        return new XFXK();
    }
    if (action_type == ActionType::XXJK) {
        obj.fsm->transition(Transition::tXXJK, world, obj);
        return new XXJK();
    }
    if (action_type == ActionType::XXXK) {
        obj.fsm->transition(Transition::tXXXK, world, obj);
        return new XXXK();
    }
    return nullptr;
}

void sXXJK::on_enter(World&, GameObject& obj) {
    obj.color = {255, 0, 0, 255};
    obj.set_sprite("--JK");
}

Action* sXXJK::input(World& world, GameObject& obj, ActionType action_type) {
    if (action_type == ActionType::XXXX) {
        obj.fsm->transition(Transition::tXXXX, world, obj);
        return new XXXX();
    }
    if (action_type == ActionType::DXXX) {
        obj.fsm->transition(Transition::tDXXX, world, obj);
        return new DXXX();
    }
    if (action_type == ActionType::DFXX) {
        obj.fsm->transition(Transition::tDFXX, world, obj);
        return new DFXX();
    }
    if (action_type == ActionType::DFJX) {
        obj.fsm->transition(Transition::tDFJX, world, obj);
        return new DFJX();
    }
    if (action_type == ActionType::DFJK) {
        obj.fsm->transition(Transition::tDFJK, world, obj);
        return new DFJK();
    }
    if (action_type == ActionType::DFXK) {
        obj.fsm->transition(Transition::tDFXK, world, obj);
        return new DFXK();
    }
    if (action_type == ActionType::DXJX) {
        obj.fsm->transition(Transition::tDXJX, world, obj);
        return new DXJX();
    }
    if (action_type == ActionType::DXJK) {
        obj.fsm->transition(Transition::tDXJK, world, obj);
        return new DXJK();
    }
    if (action_type == ActionType::DXXK) {
        obj.fsm->transition(Transition::tDXXK, world, obj);
        return new DXXK();
    }
    if (action_type == ActionType::XFXX) {
        obj.fsm->transition(Transition::tXFXX, world, obj);
        return new XFXX();
    }
    if (action_type == ActionType::XFJX) {
        obj.fsm->transition(Transition::tXFJX, world, obj);
        return new XFJX();
    }
    if (action_type == ActionType::XFJK) {
        obj.fsm->transition(Transition::tXFJK, world, obj);
        return new XFJK();
    }
    if (action_type == ActionType::XFXK) {
        obj.fsm->transition(Transition::tXFXK, world, obj);
        return new XFXK();
    }
    if (action_type == ActionType::XXJX) {
        obj.fsm->transition(Transition::tXXJX, world, obj);
        return new XXJX();
    }
    if (action_type == ActionType::XXXK) {
        obj.fsm->transition(Transition::tXXXK, world, obj);
        return new XXXK();
    }
    return nullptr;
}

void sXXXK::on_enter(World&, GameObject& obj) {
    obj.color = {255, 0, 0, 255};
    obj.set_sprite("---K");
}

Action* sXXXK::input(World& world, GameObject& obj, ActionType action_type) {
    if (action_type == ActionType::XXXX) {
        obj.fsm->transition(Transition::tXXXX, world, obj);
        return new XXXX();
    }
    if (action_type == ActionType::DXXX) {
        obj.fsm->transition(Transition::tDXXX, world, obj);
        return new DXXX();
    }
    if (action_type == ActionType::DFXX) {
        obj.fsm->transition(Transition::tDFXX, world, obj);
        return new DFXX();
    }
    if (action_type == ActionType::DFJX) {
        obj.fsm->transition(Transition::tDFJX, world, obj);
        return new DFJX();
    }
    if (action_type == ActionType::DFJK) {
        obj.fsm->transition(Transition::tDFJK, world, obj);
        return new DFJK();
    }
    if (action_type == ActionType::DFXK) {
        obj.fsm->transition(Transition::tDFXK, world, obj);
        return new DFXK();
    }
    if (action_type == ActionType::DXJX) {
        obj.fsm->transition(Transition::tDXJX, world, obj);
        return new DXJX();
    }
    if (action_type == ActionType::DXJK) {
        obj.fsm->transition(Transition::tDXJK, world, obj);
        return new DXJK();
    }
    if (action_type == ActionType::DXXK) {
        obj.fsm->transition(Transition::tDXXK, world, obj);
        return new DXXK();
    }
    if (action_type == ActionType::XFXX) {
        obj.fsm->transition(Transition::tXFXX, world, obj);
        return new XFXX();
    }
    if (action_type == ActionType::XFJX) {
        obj.fsm->transition(Transition::tXFJX, world, obj);
        return new XFJX();
    }
    if (action_type == ActionType::XFJK) {
        obj.fsm->transition(Transition::tXFJK, world, obj);
        return new XFJK();
    }
    if (action_type == ActionType::XFXK) {
        obj.fsm->transition(Transition::tXFXK, world, obj);
        return new XFXK();
    }
    if (action_type == ActionType::XXJX) {
        obj.fsm->transition(Transition::tXXJX, world, obj);
        return new XXJX();
    }
    if (action_type == ActionType::XXJK) {
        obj.fsm->transition(Transition::tXXJK, world, obj);
        return new XXJK();
    }
    return nullptr;
}