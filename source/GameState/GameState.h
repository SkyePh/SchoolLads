#pragma once

class GameState {
public:
    virtual ~GameState() = default;

    virtual void enter() {} //enter state
    virtual void exit() {} //exit state

    virtual void update(float deltaTime) = 0;
    virtual void draw() = 0;
};