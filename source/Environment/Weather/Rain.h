#pragma once

#include "raylib.h"
#include <vector>

struct RainDrop {
    Vector3 position;
    float speed;
    float length;
};

class Rain {
private:
    bool active = false;

    std::vector<RainDrop> particles;
    unsigned short particleCount = 1000;

    float spawnRadius = 15.0f;
    float spawnHeight = 15.0f;

    float wind = 0.5f;
public:
    void load(Camera3D& camera);
    void unload();

    void start();
    void stop();

    void update(float deltaTime, Camera3D& camera);

    void draw();
};

//this implementation is so fucking retarded
// class Rain {
// private:
//     const std::string rainGif = "assets/enviromental/rain2.gif";
//
//     static constexpr int layerCount = 5;
//
//     Image gifImage = {0};
//     std::array<Texture2D, layerCount> textures{};
//
//     std::array<float, layerCount> depths = {
//         1.0f, 5.0f, 10.0f, 15.0f, 20.0f
//     };
//
//     int frameCount = 0;
//     int currentFrame = 0;
//
//     float frameTimer = 0.0f;
//     float frameDuration = 0.08f;
//
//     bool active = false;
//
//     void updateFrames();
//
// public:
//     void load();
//     void unload();
//
//     void start();
//     void stop();
//
//     void update(float deltaTime);
//     void draw(Camera3D& camera);
// };