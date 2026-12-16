#include "AlfieHouseScene.h"
#include <iostream>

void AlfieHouseScene::load() {
    std::cout << "[Scene] Loading Alfie's house\n";
}

void AlfieHouseScene::unload() {
    std::cout << "[Scene] Unloading Alfie's house\n";
}

void AlfieHouseScene::update(float deltaTime) {

}

void AlfieHouseScene::draw() {
    //floor
    DrawPlane({0, 0, 0}, {10, 10}, BROWN);

    //back wall
    DrawCube({0, 1.5f, -5}, 10, 3, 0.2f, BEIGE);

    //left wall
    DrawCube({-5, 1.5f, 0}, 0.2f, 3, 10, BEIGE);

    //right wall
    DrawCube({5, 1.5f, 0}, 0.2f, 3, 10, BEIGE);

    //temporary bed
    DrawCube({-3, 0.3f, -3}, 2, 0.6f, 3, DARKBROWN);
    DrawCube({-3, 0.65f, -3}, 2, 0.1f, 3, WHITE);
}