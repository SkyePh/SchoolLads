#include "SceneManager.h"

SceneManager::~SceneManager() {
    unload();
}

void SceneManager::changeScene(Scene* newScene) {
    delete pendingScene;
    pendingScene = newScene;
}

void SceneManager::applySceneChange() {
    if (pendingScene == nullptr) {
        return;
    }

    //unload current scene and models
    if (currentScene != nullptr) {
        currentScene->unload();
        delete currentScene;
    }

    currentScene = pendingScene;
    pendingScene = nullptr;

    //load new scene and models
    currentScene->load();
}

void SceneManager::update(float deltaTime) {
    if (currentScene != nullptr) {
        currentScene->update(deltaTime);
    }

    applySceneChange();
}

void SceneManager::draw() {
    if (currentScene != nullptr) {
        currentScene->draw();
    }
}

void SceneManager::unload() {
    delete pendingScene;
    pendingScene = nullptr;

    if (currentScene != nullptr) {
        currentScene->unload();
        delete currentScene;
        currentScene = nullptr;
    }
}