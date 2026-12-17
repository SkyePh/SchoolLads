#include "OutdoorScene.h"
#include <iostream>
#include <unordered_set>
#include <rlgl.h>

void OutdoorScene::load() {
    std::cout << "[Scene] Loading outdoor scene\n";

    //skybox
    skybox.load("assets/textures/skybox");

    //building models
    modelManager.load("shopfrontRed","assets/models/buildings/SM_HS_Shopfront_DoorRight_Red.glb");
    modelManager.load("shopfrontGreen","assets/models/buildings/SM_HS_Shopfront_DoorRight_Green.glb");
    modelManager.load("shopfrontBlack","assets/models/buildings/SM_HS_Shopfront_DoorRight_Black.glb");
    modelManager.load("upperBrick","assets/models/buildings/SM_HS_Upper_Brick_2m.glb");
    modelManager.load("house","assets/models/buildings/SM_TS_House_Front_Red_Brick.glb");

    //building "interiors" so to speak
    modelManager.load("chippyInterior","assets/models/interiors/SM_HS_ShopInterior_Chippy.glb");

    //street models
    modelManager.load("road","assets/models/street/SM_STR_Road_2m.glb");
    modelManager.load("pavement","assets/models/street/SM_STR_Pavement_2m.glb");
    modelManager.load("kerb","assets/models/street/SM_STR_Kerb_2m.glb");

    //building props
    modelManager.load("fasciaChippy","assets/models/buildings/props/SM_HS_Fascia_Chippy.glb");
    modelManager.load("sashLit","assets/models/buildings/props/SM_HS_Sash_Lit.glb");
    modelManager.load("sashNets","assets/models/buildings/props/SM_HS_Sash_Nets.glb");

    //street props
    modelManager.load("aBoardChippy","assets/models/street/props/SM_HS_ABoard_Chippy.glb");
    modelManager.load("pillarBox","assets/models/street/props/SM_HS_PillarBox.glb");
    modelManager.load("doubleYellow","assets/models/street/props/SM_HS_Road_DoubleYellow_2m.glb");
    modelManager.load("lampPost","assets/models/street/props/SM_LGT_LampPost_Sodium.glb");
    modelManager.load("litterBin","assets/models/street/props/SM_STR_Bin_Litter.glb");

    //generate window variations
    litWindows.clear();

    for (int i = 0; i < 16; i++) {
        litWindows.push_back(GetRandomValue(0, 100) < 35); //for day it will be around 35% chance to be on
    }

    // printModelDimensions(shopfront, "Shopfront");
    // printModelDimensions(upperBrick, "Upper Brick");
    // printModelDimensions(road, "Road");
    // printModelDimensions(pavement, "Pavement");
    // printModelDimensions(kerb, "Kerb");
    // printModelDimensions(fasciaChippy, "Fascia Chippy");
    // printModelDimensions(sashLit, "Sash Lit");
    // printModelDimensions(sashNets, "Sash Nets");
    // printModelDimensions(aBoardChippy, "A-Board Chippy");
    // printModelDimensions(pillarBox, "Pillar Box");
    // printModelDimensions(doubleYellow, "Double Yellow");
    // printModelDimensions(lampPost, "Lamp Post");
    // printModelDimensions(litterBin, "Litter Bin");
}

void OutdoorScene::unload() {
    skybox.unload();

    modelManager.unloadAll();

    std::cout << "[Scene] Unloading outdoor scene\n";
}

void OutdoorScene::update(float deltaTime) {

}

void OutdoorScene::drawStreet() {
    for (int i = -8; i < 8; i++) {
        float x = i * 2.0f;

        //pavement 1
        DrawModel(modelManager.get("pavement"),
            {x, 0, 0}, 1.0f, WHITE);

        //pavement 2
        DrawModelEx(modelManager.get("pavement"),
            {x + 2.0f, 0, 6.3f}, {0, 1, 0}, 180.0f, {1, 1, 1}, WHITE);


        //kerb 1
        DrawModel(modelManager.get("kerb"),
            {x, 0, 0}, 1.0f, WHITE);

        //kerb 2
        DrawModelEx(modelManager.get("kerb"),
            {x + 2.0f, 0, 6.3f}, {0, 1, 0}, 180.0f, {1, 1, 1}, WHITE);

        //road
        DrawModel(modelManager.get("road"),
            {x, 0, 2.15f}, 1.0f, WHITE);
        DrawModel(modelManager.get("road"),
            {x, 0, 4.15f}, 1.0f, WHITE);
        DrawModel(modelManager.get("road"),
            {x, 0, 6.15f}, 1.0f, WHITE);

        //double yellow lines 1
        DrawModel(modelManager.get("doubleYellow"),
            {x, 0, 0.55f}, 1.0f, WHITE);

        //double yellow lines 2
        DrawModelEx(modelManager.get("doubleYellow"),
            {x + 2.0f, 0, 5.75f}, {0, 1, 0}, 180.0f, {1, 1, 1}, WHITE);
    }
}

void OutdoorScene::drawBuildings() {
    //shopfront 1 variety order
    const std::string shopfronts1[] = {
        "shopfrontRed",
        "shopfrontGreen",
        "shopfrontBlack",
        "shopfrontGreen",
        "shopfrontRed",
        "shopfrontBlack",
        "shopfrontRed",
        "shopfrontGreen"
    };

    //shopfront 2 variety order
    const std::string shopfronts2[] = {
        "shopfrontBlack",
        "shopfrontBlack",
        "shopfrontRed",
        "shopfrontGreen",
        "shopfrontRed",
        "shopfrontBlack",
        "shopfrontRed",
        "shopfrontRed"
    };

    //ground floor shops 1
    for (int i = -4; i < 4; i++) {
        float x = i * 4.0f;

        Vector3 position = {x, 0, -2};

        //shopfronts
        DrawModel(
            modelManager.get(shopfronts1[i + 4]),
            position, 1.0f, WHITE
        );

        //interior
        Vector3 interiorPosition = {
            position.x,
            position.y,
            position.z - 0.5f
        };

        DrawModelEx(
            modelManager.get("chippyInterior"),
            interiorPosition,
            {0, 1, 0},
            0.0f,
            {1, 1, 1},
            WHITE
        );

        //chippy sign
        if (i == 0) {
            DrawModel(modelManager.get("fasciaChippy"),
                position, 1.0f, WHITE);
        }
    }

    //ground floor shops 2
    for (int i = -4; i < 4; i++) {
        float x = i * 4.0f + 4.0f;

        Vector3 position = {x, 0, 8.3f};

        //need ex for rotation
        DrawModelEx(
            modelManager.get(shopfronts2[i + 4]),
            position,
            {0, 1, 0},
            180.0f,
            {1, 1, 1},
            WHITE
        );

        //chippy interior (behind shopfront)
        Vector3 interiorPosition = {
            position.x,
            position.y,
            position.z + 0.5f
        };

        DrawModelEx(
            modelManager.get("chippyInterior"),
            interiorPosition,
            {0, 1, 0},
            180.0f,
            {1, 1, 1},
            WHITE
        );
    }

    //upper floor shops 1
    for (int i = -8; i < 8; i++) {
        float x = i * 2.0f;

        Vector3 position = {x, 3, -2};

        DrawModel(modelManager.get("upperBrick"),
            position, 1.0f, WHITE);

        //window variation
        if (litWindows[i + 8]) {
            DrawModel(modelManager.get("sashLit"),
                position, 1.0f, WHITE);
        } else {
            DrawModel(modelManager.get("sashNets"),
                position, 1.0f, WHITE);
        }
    }

    //upper floor shops 2
    for (int i = -8; i < 8; i++) {
        float x = i * 2.0f + 2.0f;

        Vector3 position = {x, 3, 8.3f};

        DrawModelEx(modelManager.get("upperBrick"),
            position, {0, 1, 0}, 180.0f, {1, 1, 1}, WHITE);

        //window variation
        if (litWindows[i + 8]) {
            DrawModelEx(modelManager.get("sashLit"),
                position, {0, 1, 0}, 180.0f, {1, 1, 1}, WHITE);
        } else {
            DrawModelEx(modelManager.get("sashNets"),
                position, {0, 1, 0}, 180.0f, {1, 1, 1}, WHITE);
        }
    }
}

void OutdoorScene::drawProps() {
    //advertising board
    DrawModel(modelManager.get("aBoardChippy"),
        {1, 0, -1}, 1.0f, WHITE);

    //postbox
    DrawModel(modelManager.get("pillarBox"),
        {-6, 0, -0.5f}, 1.0f, WHITE);

    //litter bins
    DrawModel(modelManager.get("litterBin"),
        {-3, 0, -0.5f}, 1.0f, WHITE);

    DrawModel(modelManager.get("litterBin"),
        {9, 0, -0.5f}, 1.0f, WHITE);

    //lamp posts
    for (int i = -2; i < 2; i++) {
        float x = i * 8.0f;

        DrawModelEx(
            modelManager.get("lampPost"),
            {x, 0, -0.3f},
            {0, 1, 0},
            -90.0f,
            {0.5f, 0.5f, 0.5f},
            WHITE
        );
    }
}

void OutdoorScene::printModelDimensions(const Model& model, const std::string& name) {
    BoundingBox bounds = GetModelBoundingBox(model);

    std::cout << "\n[Model] " << name << "\n";

    std::cout << "Width: "
              << bounds.max.x - bounds.min.x << "\n";

    std::cout << "Height: "
              << bounds.max.y - bounds.min.y << "\n";

    std::cout << "Depth: "
              << bounds.max.z - bounds.min.z << "\n";

    std::cout << "Min: "
              << bounds.min.x << ", "
              << bounds.min.y << ", "
              << bounds.min.z << "\n";

    std::cout << "Max: "
              << bounds.max.x << ", "
              << bounds.max.y << ", "
              << bounds.max.z << "\n";
}

void OutdoorScene::draw() {
    //draw skybox first
    skybox.draw();

    //draw environment
    drawStreet();
    drawBuildings();
    drawProps();
}