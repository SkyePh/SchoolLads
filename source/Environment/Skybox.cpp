#include "Skybox.h"
#include <rlgl.h>
#include <iostream>

//i have no idea how this does what it does it and i dont wanna know. i just know it works
void Skybox::load(const std::string& path) {
    if (loaded) {
        unload();
    }

    const char* faces[] = {
        "px.png",
        "nx.png",
        "py.png",
        "ny.png",
        "pz.png",
        "nz.png"
    };

    //resolution of each face
    const int size = 256;

    //create combined image in RAM
    Image combined = GenImageColor(size * 6, size, BLACK);

    for (int i = 0; i < 6; i++) {
        std::string filePath = path + "/" + faces[i];

        Image face = LoadImage(filePath.c_str());

        if (face.data == nullptr) {
            std::cerr << "Failed to load: " << filePath << "\n";

            UnloadImage(combined);
            return;
        }

        //copy face into the combined image
        ImageDrawImagePro(
            &combined,
            face,
            {0, 0, (float)face.width, (float)face.height},
            {(float)(i * size), 0, (float)size, (float)size},
            {0, 0},
            0.0f,
            WHITE
        );

        //release individual face from RAM
        UnloadImage(face);
    }

    //upload cubemap to GPU
    cubemap = LoadTextureCubemap(
        combined,
        CUBEMAP_LAYOUT_LINE_HORIZONTAL
    );

    //combined image is no longer needed
    UnloadImage(combined);

    if (cubemap.id == 0) {
        std::cerr << "Failed to create cubemap\n";
        return;
    }

    //create skybox cube
    model = LoadModelFromMesh(GenMeshCube(1, 1, 1));

    //load shaders
    shader = LoadShader(
        "assets/shaders/skybox.vs",
        "assets/shaders/skybox.fs"
    );

    //check shader compilation
    if (shader.id == rlGetShaderIdDefault()) {
        std::cerr << "Failed to load skybox shader\n";

        UnloadModel(model);
        UnloadTexture(cubemap);

        model = {};
        cubemap = {};
        shader = {};

        return;
    }

    //assign cubemap texture slot
    int environmentMap = MATERIAL_MAP_CUBEMAP;

    SetShaderValue(
        shader,
        GetShaderLocation(shader, "environmentMap"),
        &environmentMap,
        SHADER_UNIFORM_INT
    );

    //assign resources to model
    model.materials[0].shader = shader;
    model.materials[0].maps[MATERIAL_MAP_CUBEMAP].texture = cubemap;

    loaded = true;

    std::cout << "[Skybox] Loaded\n";
}

void Skybox::draw() {
    if (!loaded) {
        return;
    }

    //render inside of cube
    rlDisableBackfaceCulling();

    //prevent skybox from writing to depth buffer
    rlDisableDepthMask();

    DrawModel(model, {0, 0, 0}, 1.0f, WHITE);

    //restore rendering settings
    rlEnableDepthMask();
    rlEnableBackfaceCulling();
}

void Skybox::unload() {
    if (!loaded) {
        return;
    }

    UnloadModel(model);
    UnloadTexture(cubemap);
    UnloadShader(shader);

    model = {};
    cubemap = {};
    shader = {};

    loaded = false;

    std::cout << "[Skybox] Unloaded\n";
}

Skybox::~Skybox() {
    unload();
}