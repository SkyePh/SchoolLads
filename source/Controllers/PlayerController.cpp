#include "PlayerController.h"

#include <iostream>
#include <raymath.h>

PlayerController::PlayerController(Character& character)
    : character(character) {
}

void PlayerController::update(float deltaTime) {
    Vector3 direction = {0, 0, 0};

    float rotation = character.getRotation() * DEG2RAD;

    //local forward
    Vector3 forward = {
        sinf(rotation),
        0,
        cosf(rotation)
    };

    //local right
    Vector3 right = {
        -cosf(rotation),
        0,
        sinf(rotation)
    };

    //movement
    if (IsKeyDown(KEY_W)) direction = Vector3Add(direction, forward); //fwd

    if (IsKeyDown(KEY_S)) direction = Vector3Subtract(direction, forward); //bwds

    //rotation
    if (IsKeyDown(KEY_A)) character.setRotation(character.getRotation() + rotationSpeed * deltaTime);

    if (IsKeyDown(KEY_D)) character.setRotation(character.getRotation() - rotationSpeed * deltaTime);

    //jump
    if (IsKeyPressed(KEY_SPACE)) character.jump();
    if (IsKeyPressed(KEY_F)) character.punch();
    if (IsKeyPressed(KEY_TAB)) character.flipTheBird();
    if (IsKeyPressed(KEY_E)) character.eat();

    character.move(direction, deltaTime);
    // std::cout << "X: " << character.getPosition().x << "Y: " << character.getPosition().y << "Z: " << character.getPosition().z << std::endl;
}