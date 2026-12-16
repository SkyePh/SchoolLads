#include "CameraController.h"

#include <iostream>
#include <raymath.h>

CameraController::CameraController(Camera3D& camera, Character& player)
    : camera(camera), player(player) {
}

void CameraController::update(float deltaTime) {

    //toggle developer camera with f3
    if (IsKeyPressed(KEY_F3)) {
        if (mode == CamMode::FollowPlayer) {
            mode = CamMode::FreeCamera;
        } else {
            mode = CamMode::FollowPlayer;
        }
    }

    switch (mode) {
        case CamMode::FollowPlayer:
            followPlayer();
            break;

        case CamMode::FreeCamera:
            freeCamera(deltaTime);
            break;
    }
}

//gameplay cam
void CameraController::followPlayer() {
    Vector3 position = player.getPosition();

    float rotation = player.getRotation() * DEG2RAD;

    //calculate player's local forward
    Vector3 forward = {
        sinf(rotation),
        0,
        cosf(rotation)
    };

    //put cam behind alfie
    camera.position = {
        position.x - forward.x * followDistance,
        position.y + followHeight,
        position.z - forward.z * followDistance
    };

    camera.target = {
        position.x,
        position.y + targetHeight,
        position.z
    };
}

//dev cam
void CameraController::freeCamera(float deltaTime) {
    Vector3 direction = {0, 0, 0};

    float rotationSpeed = 120.0f;

    //calculate camera offset
    Vector3 offset = Vector3Subtract(camera.target, camera.position);


    //rotate camera left
    if (IsKeyDown(KEY_LEFT)) {
        offset = Vector3RotateByAxisAngle(offset, {0, 1, 0}, rotationSpeed * deltaTime * DEG2RAD);
    }

    //rotate camera right
    if (IsKeyDown(KEY_RIGHT)) {
        offset = Vector3RotateByAxisAngle(offset, {0, 1, 0}, -rotationSpeed * deltaTime * DEG2RAD);
    }

    //update camera target
    camera.target = Vector3Add(camera.position, offset);

    //calculate local forward
    Vector3 forward = Vector3Subtract(camera.target, camera.position);
    forward.y = 0; //prevents moving on Y axis if looking down
    forward = Vector3Normalize(forward);

    //movement
    if (IsKeyDown(KEY_UP)) direction = Vector3Add(direction, forward);

    if (IsKeyDown(KEY_DOWN)) direction = Vector3Subtract(direction, forward);

    //normalize movement
    direction = Vector3Normalize(direction);

    //calculate movement
    Vector3 movement = Vector3Scale(direction, movementSpeed * deltaTime);

    //move camera
    camera.position = Vector3Add(camera.position, movement);
    camera.target = Vector3Add(camera.target, movement);
}