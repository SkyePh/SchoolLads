#include "ChippyScene.h"
#include <iostream>

void ChippyScene::load() {
    std::cout << "[Scene] Loading Chippy\n";

    //interior
    modelManager.load("chippy","assets/models/interiors/SM_HS_ShopInterior_Chippy.glb");
}

void ChippyScene::unload() {
    modelManager.unloadAll();

    std::cout << "[Scene] Unloading Chippy\n";
}

void ChippyScene::update(float deltaTime) {

}

void ChippyScene::draw() {
    DrawModel(modelManager.get("chippy"),{0, 0, 0}, 1.0f, WHITE);
}