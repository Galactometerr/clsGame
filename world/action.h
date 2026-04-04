#pragma once

enum class ActionType {
    None,
    Key_Press,
    Key_Release
};

class World;
class GameObject;

class Action {
public:
    virtual ~Action() = default;
    virtual void perform(World& world, GameObject& obj) = 0;
};

class Key_Press : public Action {
    void perform(World&, GameObject& obj) override;
};

class Key_Release : public Action {
    void perform(World&, GameObject& obj) override;
};