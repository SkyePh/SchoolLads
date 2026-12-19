#pragma once

#include <raylib.h>
#include <string>
#include <unordered_map>

class ModelManager {
private:
    std::unordered_map<std::string, Model> models; //model dictionary

    Shader alphaShader{};          //discards transparent pixels
    bool alphaShaderLoaded = false;
    
public:
    ModelManager() = default;
    ~ModelManager();

    //prevent copying object
    ModelManager(const ModelManager&) = delete;
    ModelManager& operator=(const ModelManager&) = delete;

    //load model
    void load(const std::string& id, const std::string& path);

    //draw the model
    Model& get(const std::string& id);

    //check if already exists
    bool contains(const std::string& id) const;

    void unloadAll();
};