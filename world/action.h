#pragma once

enum class ActionType {
    None,
    XXXX,
    DXXX,
    DFXX,
    DFJX,
    DFJK,
    DFXK,
    DXJX,
    DXJK,
    DXXK,
    XFXX,
    XFJX,
    XFJK,
    XFXK,
    XXJX,
    XXJK,
    XXXK
};

class World;
class GameObject;

class Action {
public:
    virtual ~Action() = default;
    virtual void perform(World& world, GameObject& obj) = 0;
};

class XXXX : public Action {
    void perform(World&, GameObject& obj) override;
};

class DXXX : public Action {
    void perform(World&, GameObject& obj) override;
};

class DFXX : public Action {
    void perform(World&, GameObject& obj) override;
};

class DFJX : public Action {
    void perform(World&, GameObject& obj) override;
};

class DFJK : public Action {
    void perform(World&, GameObject& obj) override;
};

class DFXK : public Action {
    void perform(World&, GameObject& obj) override;
};

class DXJX : public Action {
    void perform(World&, GameObject& obj) override;
};

class DXJK : public Action {
    void perform(World&, GameObject& obj) override;
};

class DXXK : public Action {
    void perform(World&, GameObject& obj) override;
};

class XFXX : public Action {
    void perform(World&, GameObject& obj) override;
};

class XFJX : public Action {
    void perform(World&, GameObject& obj) override;
};

class XFJK : public Action {
    void perform(World&, GameObject& obj) override;
};

class XFXK : public Action {
    void perform(World&, GameObject& obj) override;
};

class XXJX : public Action {
    void perform(World&, GameObject& obj) override;
};

class XXJK : public Action {
    void perform(World&, GameObject& obj) override;
};

class XXXK : public Action {
    void perform(World&, GameObject& obj) override;
};