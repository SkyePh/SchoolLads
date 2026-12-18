#pragma once

#include "GameState.h"
#include "raylib.h"
#include "../Game/Game.h"

class IntroState : public GameState {
private:
    Game& game;

    Texture2D studioLogo{};
    Texture2D gameLogo{};

    float timer = 0.0f;
    int currentImage = 0;

    const float imageDuration = 4.5f;
    const float fadeDuration = 1.0f;

    void drawLogo(Texture2D texture);

public:
    explicit IntroState(Game& game);

    void enter() override;
    void exit() override;

    void update(float deltaTime) override;
    void draw() override;
};