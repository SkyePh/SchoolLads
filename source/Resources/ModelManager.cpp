#include "ModelManager.h"

#include <iostream>
#include <unordered_set>
#include <stdexcept>
#include <rlgl.h>

ModelManager::~ModelManager() {
    unloadAll();
}

void ModelManager::load(const std::string& id, const std::string& path) {
    //prevent duplicate models
    if (contains(id)) {
        std::cout << "[ModelManager] Already loaded: "
                  << id << "\n";
        return;
    }

    //load model
    Model model = LoadModel(path.c_str());

    //store model
    models.emplace(id, model);

    std::cout << "[ModelManager] Loaded: "
              << id << "\n";
}

Model& ModelManager::get(const std::string& id) {
    return models.at(id);
}

bool ModelManager::contains(const std::string& id) const {
    return models.contains(id);
}

void ModelManager::unloadAll() {
    std::unordered_set<unsigned int> textureIds;

    const int materialMapCount = 12;

    for (auto& [id, model] : models) {

        //unload textures
        for (int i = 0; i < model.materialCount; i++) {
            for (int j = 0; j < materialMapCount; j++) {

                Texture2D texture =
                    model.materials[i].maps[j].texture;

                if (texture.id != 0 &&
                    texture.id != rlGetTextureIdDefault() &&
                    textureIds.insert(texture.id).second) {

                    UnloadTexture(texture);
                    }
            }
        }

        //unload model
        UnloadModel(model);

        std::cout << "[ModelManager] Unloaded: "
                  << id << "\n";
    }

    models.clear();
}