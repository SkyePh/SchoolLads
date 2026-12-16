#pragma once

#include <raylib.h>
#include "../GameState/GameState.h"
#include "../Entities/Character.h"

enum class CamMode {
    FollowPlayer,
    FreeCamera
};

class CameraController {
private:
    Camera3D& camera;
    Character& player;

    CamMode mode = CamMode::FollowPlayer;

    float movementSpeed = 5.0f;
    float rotationSpeed = 120.0f;

    //follow cam values
    float followDistance = 3.5f;
    float followHeight = 2.4f;
    float targetHeight = 1.0f;

    void followPlayer(); //gameplay cam
    void freeCamera(float deltaTime); //dev cam

public:
    explicit CameraController(Camera3D& camera, Character& player);

    void update(float deltaTime);
};