#include "Rain.h"
#include "raymath.h"

//load rain GIF
void Rain::load() {
    gifImage = LoadImageAnim(rainGif.c_str(), &frameCount);

    if (gifImage.data == nullptr || frameCount <= 0) {
        TraceLog(LOG_ERROR, "Failed to load rain GIF!");
        return;
    }

    //create texture for each layer
    for (int i = 0; i < layerCount; i++) {
        textures[i] = LoadTextureFromImage(gifImage);
    }

    currentFrame = 0;
    frameTimer = 0.0f;

    updateFrames();
}

//unload rain
void Rain::unload() {
    for (Texture2D& texture : textures) {
        if (texture.id > 0) {
            UnloadTexture(texture);
            texture = {0};
        }
    }

    if (gifImage.data != nullptr) {
        UnloadImage(gifImage);
        gifImage = {0};
    }

    frameCount = 0;
    active = false;
}

//start rain
void Rain::start() {
    active = true;
}

//stop rain
void Rain::stop() {
    active = false;
}

//update GIF frames
void Rain::updateFrames() {
    if (frameCount <= 0 || gifImage.data == nullptr)
        return;

    int frameSize = GetPixelDataSize(
        gifImage.width,
        gifImage.height,
        gifImage.format
    );

    for (int i = 0; i < layerCount; i++) {
        int layerFrame =
            (currentFrame + (i * frameCount / layerCount)) % frameCount;

        unsigned char* frameData =
            static_cast<unsigned char*>(gifImage.data)
            + (frameSize * layerFrame);

        UpdateTexture(textures[i], frameData);
    }
}

//update rain
void Rain::update(float deltaTime) {
    if (!active || frameCount <= 1)
        return;

    frameTimer += deltaTime;

    if (frameTimer >= frameDuration) {
        frameTimer -= frameDuration;

        currentFrame++;

        if (currentFrame >= frameCount)
            currentFrame = 0;

        updateFrames();
    }
}

//draw rain
void Rain::draw(Camera3D& camera) {
    if (!active || frameCount <= 0)
        return;

    Vector3 forward = Vector3Normalize(
        Vector3Subtract(camera.target, camera.position)
    );

    float aspectRatio =
        static_cast<float>(GetScreenWidth()) / GetScreenHeight();

    float halfFov = camera.fovy * DEG2RAD * 0.5f;

    //draw farthest layer first
    for (int i = layerCount - 1; i >= 0; i--) {
        float depth = depths[i];

        //calculate layer dimensions
        float viewHeight = 2.0f * depth * tanf(halfFov);
        float viewWidth = viewHeight * aspectRatio;

        Vector3 position = Vector3Add(
            camera.position,
            Vector3Scale(forward, depth)
        );

        Vector2 size = {
            viewWidth,
            viewHeight
        };

        //layer transparency
        unsigned char alpha = 150 - (i * 20);

        DrawBillboardRec(
            camera,
            textures[i],
            {0, 0, (float)gifImage.width, (float)gifImage.height},
            position,
            size,
            {255, 255, 255, alpha}
        );
    }
}