#pragma once

#include "Scene.h"
#include <raylib.h>

class AlfieHouseScene : public Scene {
public:
    void load() override;
    void unload() override;

    void update(float deltaTime) override;
    void draw() override;
};