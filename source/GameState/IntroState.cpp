#include "IntroState.h"
#include "MainMenuState.h"

IntroState::IntroState(Game& game)
    : game(game) {}

void IntroState::enter() {
    studioLogo = LoadTexture(
        "assets/textures/gameIntro/studiologo.jpeg"
    );

    gameLogo = LoadTexture(
        "assets/textures/gameIntro/gamelogo.jpeg"
    );

    timer = 0.0f;
    currentImage = 0;
}

void IntroState::exit() {
    UnloadTexture(studioLogo);
    UnloadTexture(gameLogo);
}

void IntroState::update(float deltaTime) {
    //skip intro
    if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_ESCAPE)) {
        game.changeState(new MainMenuState(game));
        return;
    }

    timer += deltaTime;

    if (timer >= imageDuration) {
        timer = 0.0f;
        currentImage++;

        //both logos have finished
        if (currentImage >= 2) {
            game.changeState(new MainMenuState(game));
        }
    }
}

void IntroState::drawLogo(Texture2D texture) {
    float alpha = 1.0f;

    //fade in
    if (timer < fadeDuration) {
        alpha = timer / fadeDuration;
    }

    //fade out
    if (timer > imageDuration - fadeDuration) {
        alpha = (imageDuration - timer) / fadeDuration;
    }

    //keep image aspect ratio
    float scale = std::min(
        static_cast<float>(GetScreenWidth()) / texture.width,
        static_cast<float>(GetScreenHeight()) / texture.height
    );

    float width = texture.width * scale;
    float height = texture.height * scale;

    Rectangle source = {
        0, 0,
        static_cast<float>(texture.width),
        static_cast<float>(texture.height)
    };

    Rectangle destination = {
        (GetScreenWidth() - width) / 2.0f,
        (GetScreenHeight() - height) / 2.0f,
        width,
        height
    };

    DrawTexturePro(
        texture,
        source,
        destination,
        {0, 0},
        0.0f,
        Fade(WHITE, alpha)
    );
}

void IntroState::draw() {
    ClearBackground(BLACK);

    if (currentImage == 0) {
        drawLogo(studioLogo);
    }
    else if (currentImage == 1) {
        drawLogo(gameLogo);
    }
}