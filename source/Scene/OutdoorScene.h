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

    std::vector<bool> litWindows;

    void printModelDimensions(const Model& model, const std::string& name); //find model sizes
    void drawStreet();
    void drawBuildings();
    void drawProps();
public:
    void load() override;
    void unload() override;

    void update(float deltaTime) override;
    void draw() override;
};