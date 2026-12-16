#pragma once

#include <raylib.h>
#include <string>

class Skybox {
private:
    Model model{};
    Shader shader{};
    TextureCubemap cubemap{};

    bool loaded = false;

public:
    Skybox() = default;
    ~Skybox();

    //prevents copying the object
    Skybox(const Skybox&) = delete;
    Skybox& operator=(const Skybox&) = delete;

    void load(const std::string& path);
    void unload();
    void draw();
};