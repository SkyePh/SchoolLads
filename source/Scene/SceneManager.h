#pragma once

#include "Scene.h"

class SceneManager {
private:
    Scene* currentScene = nullptr;
    Scene* pendingScene = nullptr;

    void applySceneChange();

public:
    SceneManager() = default;
    ~SceneManager();

    //prevents copying the object
    SceneManager(const SceneManager&) = delete;
    SceneManager& operator=(const SceneManager&) = delete;

    void changeScene(Scene* newScene);

    void update(float deltaTime);
    void draw();
    void unload();
};