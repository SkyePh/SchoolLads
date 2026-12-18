#pragma once

#include "Scene.h"
#include "../Environment/Skybox.h"
#include "../Resources/ModelManager.h"
#include <raylib.h>
#include <vector>

class OutdoorScene : public Scene {
private:
    Skybox skybox;

    ModelManager modelManager;

    void drawScene();
    void drawProps();
public:
    void load() override;
    void unload() override;

    void update(float deltaTime) override;
    void draw() override;
};