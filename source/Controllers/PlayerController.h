#pragma once

#include "../Entities/Character.h"

class PlayerController {
private:
    Character& character;

    float rotationSpeed = 120.0f;

public:
    explicit PlayerController(Character& character);

    void update(float deltaTime);
};