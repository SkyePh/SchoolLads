#pragma once

#include <raylib.h>
#include <string>
#include "../Resources/ModelManager.h"

enum class AnimationState {
    Idle,
    Walk,
    Run,
    Jump,
    Punch,
    FlippingTheBird,
    Eating,
};

class Character {
private:
    std::string firstName;
    std::string lastName;

    Vector3 position;

    Model* model = nullptr;

    float rotation = 0.0f;
    float speed = 3.0f;
    float height = 1.7f;

    //animation
    ModelAnimation* animations = nullptr;
    AnimationState currentAnimation = AnimationState::Idle;
    int animationCount = 0;
    float currentFrame = 0.0f;
    float animationSpeed = 60.0f;

    bool isMoving = false;

    //jumping stuff
    float verticalVelocity = 0.0f;
    float jumpForce = 3.0f;
    float gravity = 9.81f;
    bool isGrounded = true;

    float health = 100.0f;
    unsigned int money;//int? short would be max 655,35 GBP. fuck it i feel generous give it the extra 2 bytes


public:
    Character(
        std::string firstName,
        std::string lastName,
        Vector3 position = {0, 0, 0},
        unsigned int money = 0
    );

    void update(float deltaTime);
    void draw(); //should this be const? idfk TODO just in case

    void move(Vector3 direction, float deltaTime);

    void loadAnimations(const std::string& path);
    void unloadAnimations();
    void playAnimation(AnimationState animation);

    void jump();
    void flipTheBird();
    void eat();
    void punch();

    void setModel(Model& model);

    Vector3 getPosition() const;
    void setPosition(Vector3 position);

    float getRotation() const;
    void setRotation(float rotation);

    unsigned int getMoney() const;
    float getHealth() const;
};