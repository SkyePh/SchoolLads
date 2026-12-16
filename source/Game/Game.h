#pragma once
#include "raylib.h"
#include "../GameState/GameState.h"

class Game {
private:

    //window
    unsigned short windowWidth = 1280;
    unsigned short windowHeight = 720;

    unsigned short fps = GetFPS(); //get current fps

    GameState* state = nullptr; //curr state
    GameState* pendingState = nullptr; //next state
    void applyStateChange();

    //game loop
    void update(float dt);
    void draw();

public:
    Game();
    ~Game();

    void run();
    
    void changeState(GameState *newState);
};

