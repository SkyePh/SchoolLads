#pragma once

#include <raylib.h>
#include <vector>
#include <iostream>
#include "GameState.h"

class Game; //need to change states

class MainMenuState : public GameState {
private:
    Game& game;

    Texture2D background{};

    //menu nav
    std::vector<std::string> options = {
        "Continue",
        "New Game",
        "Settings",
        "Credits",
        "Exit"
    };
    int selectedOption = 0;
    void selectOption();

    //draw functions for the menu sections
    void drawTitle();
    void drawOptions();
    void drawFooter();
    void drawBackground();

public:
    explicit MainMenuState(Game& game);

    void enter() override;
    void exit() override;

    void update(float deltaTime) override;
    void draw() override;
};