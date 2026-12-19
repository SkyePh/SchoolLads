#include "OutdoorScene.h"
#include <iostream>
#include <unordered_set>
#include <rlgl.h>

void OutdoorScene::load() {
    std::cout << "[Scene] Loading outdoor scene\n";

    //skybox
    skybox.load("assets/textures/skybox");

    //high street
    modelManager.load("highstreet","assets/models/buildings/outside_highstreet.glb");

    //debug
    // Model &m = modelManager.get("highstreet");
    // for (int i = 0; i < m.materialCount; i++) {
    //     Texture2D t = m.materials[i].maps[MATERIAL_MAP_ALBEDO].texture;
    //     TraceLog(LOG_INFO, "mat %d tex id=%u %dx%d", i, t.id, t.width, t.height);
    // }
}

void OutdoorScene::unload() {
    skybox.unload();

    modelManager.unloadAll();

    std::cout << "[Scene] Unloading outdoor scene\n";
}

void OutdoorScene::update(float deltaTime) {

}

void OutdoorScene::drawScene() {

    //highstreet
    DrawModel(
        modelManager.get("highstreet"),
        {0, 0, 0},
        1.0f,
        WHITE
    );
}

//
// void OutdoorScene::drawProps() {
//     //advertising board
//     DrawModel(modelManager.get("aBoardChippy"),
//         {1, 0, -1}, 1.0f, WHITE);
//
//     //postbox
//     DrawModel(modelManager.get("pillarBox"),
//         {-6, 0, -0.5f}, 1.0f, WHITE);
//
//     //litter bins
//     DrawModel(modelManager.get("litterBin"),
//         {-3, 0, -0.5f}, 1.0f, WHITE);
//
//     DrawModel(modelManager.get("litterBin"),
//         {9, 0, -0.5f}, 1.0f, WHITE);
//
// }

void OutdoorScene::draw() {
    //draw skybox first
    skybox.draw();

    //draw environment
    drawScene();
    // drawProps();
}