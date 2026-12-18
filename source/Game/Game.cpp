#include "Game.h"

#include <iostream>
#include <string>

#include "../GameState/IntroState.h"
#include "../GameState/MainMenuState.h"

Game::Game() {
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);

    InitWindow(windowWidth, windowHeight, "SchoolLads");
    InitAudioDevice();

    SetTargetFPS(60);

    //init state
    state = new IntroState(*this);
    state->enter();
}

Game::~Game() {
    delete pendingState;

    if (state != nullptr) {
        state->exit();
        delete state;
    }

    CloseAudioDevice();
    CloseWindow();
}

void Game::run() {
    while (!WindowShouldClose()) {
        update(GetFrameTime());

        BeginDrawing();
        ClearBackground(BLACK);

        // std::cout << fps << std::endl;

        draw();

        EndDrawing();
    }
}

void Game::update(float deltaTime) {
    state->update(deltaTime); //use current state

    applyStateChange();
}

void Game::draw() {
    state->draw(); //use curr state
    DrawFPS(10,10); //fps top left conrner
}

//apparently this is needed to prevent a memory leak
void Game::changeState(GameState* newState) {
    delete pendingState;
    pendingState = newState;
}

//when update finsishes, change state
void Game::applyStateChange() {
    if (pendingState == nullptr) {
        return;
    }

    if (state != nullptr) {
        state->exit();
        delete state;
    }

    state = pendingState;
    pendingState = nullptr;

    state->enter();
}


