#include "MainMenuState.h"

#include "GameplayState.h"
#include "../Game/Game.h"

MainMenuState::MainMenuState(Game& game)
    : game(game) {
}

//load main menu stuff
void MainMenuState::enter() {
    //set bg image file
    // std::cout << GetWorkingDirectory() << std::endl;
    background = LoadTexture("assets/mainMenu/mainMenuBG.png");
    SetTextureFilter(background, TEXTURE_FILTER_POINT);
    std::cout<<"loaded bg\n";
}

//unload
void MainMenuState::exit() {
    UnloadTexture(background);
    background = {};
    std::cout<<"unloaded bg\n";
}

void MainMenuState::update(float deltaTime) {

    //menu nav
    if (IsKeyPressed(KEY_DOWN)) {
        selectedOption =
            (selectedOption + 1) % options.size();
    }

    if (IsKeyPressed(KEY_UP)) {
        selectedOption =
            (selectedOption + options.size() - 1) % options.size();
    }

    if (IsKeyPressed(KEY_ENTER)) {
        selectOption();
    }
}

void MainMenuState::drawBackground() {
    DrawTexturePro(
        background,
        {0, 0, (float)background.width, (float)background.height},
        {0, 0, (float)GetScreenWidth(), (float)GetScreenHeight()},
        {0, 0},
        0.0f,
        WHITE
    );
}

void MainMenuState::drawTitle() {
    DrawText("SCHOOL LADS", 100, 150, 70, WHITE);

}

void MainMenuState::drawOptions() {
    for (int i = 0; i < options.size(); i++) {
        bool selected = i == selectedOption;

        DrawText(
            options[i].c_str(),
            80,
            300 + i * 50,
            30,
            selected ? GOLD : WHITE
        );

        if (selected) {
            DrawText(">", 45, 300 + i * 50, 30, GOLD);
        }
    }
}

void MainMenuState::drawFooter() {
    DrawText("made by mournehis", 50, 670, 20, WHITE);
}

void MainMenuState::draw() {
    drawBackground();
    drawTitle();
    drawOptions();
    drawFooter();
}

void MainMenuState::selectOption() {
    switch (selectedOption) {
        case 0:
            // Continue saved game
            std::cout<<"Continuing"<<std::endl;
            break;

        case 1:
            std::cout<<"Starting new"<<std::endl;
            game.changeState(new GameplayState());
            break;

        case 2:
            // Open settings
            std::cout<<"Settings"<<std::endl;
            break;

        case 3:
            // Open credits
            std::cout<<"Credits"<<std::endl;
            break;

        case 4:
            // Request game exit
            std::cout<<"Exit"<<std::endl;
            break;
    }
}