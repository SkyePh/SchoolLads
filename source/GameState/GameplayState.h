#pragma once

#include <raylib.h>
#include <iostream>
#include "GameState.h"
#include "../Scene/SceneManager.h"
#include "../Entities/Character.h"
#include "../Controllers/PlayerController.h"
#include "../Controllers/CameraController.h"
#include "../Environment/WeatherManager.h"

class GameplayState : public GameState {
private:
    //player character
    Character player{"Alfie", "Williams", {0, 0, 0}, 500};
    PlayerController playerController{player};

    Camera3D camera{};
    CameraController cameraController{camera, player};
    void updateCamera();

    SceneManager sceneManager;
    ModelManager modelManager;
    WeatherManager weatherManager;

    void drawWorld();
    void drawUI();

public:
    void enter() override;
    void exit() override;

    void update(float deltaTime) override;
    void draw() override;
};