#include "Character.h"

#include <iostream>
#include <raymath.h>

Character::Character(std::string firstName, std::string lastName, Vector3 position, unsigned int money) : firstName(firstName),
    lastName(lastName),
    position(position),
    money(money){
}

void Character::move(Vector3 direction, float deltaTime) {
    isMoving = Vector3Length(direction) > 0.0f;

    direction = Vector3Normalize(direction);

    position = Vector3Add(
        position,
        Vector3Scale(direction, speed * deltaTime)
    );
}

void Character::update(float deltaTime) {
    //check if in air, to set grounded to true when comes down
    if (!isGrounded) {
        verticalVelocity -= gravity * deltaTime;
        position.y += verticalVelocity * deltaTime;

        //ground collision
        if (position.y <= 0.0f) {
            position.y = 0.0f;
            verticalVelocity = 0.0f;
            isGrounded = true;
        }
    }

    //check if animations exist
    if (model == nullptr || animations == nullptr || animationCount == 0)
        return;

    //check if performing an action
    bool isPerformingAction =
        currentAnimation == AnimationState::Punch ||
        currentAnimation == AnimationState::FlippingTheBird ||
        currentAnimation == AnimationState::Eating;

    //select animation
    if (!isPerformingAction) {
        if (!isGrounded) {
            playAnimation(AnimationState::Jump);
        } else if (isMoving) {
            playAnimation(AnimationState::Walk);
        } else {
            playAnimation(AnimationState::Idle);
        }
    }

    //get current animation index
    int animationIndex = static_cast<int>(currentAnimation);

    if (animationIndex >= animationCount)
        return;

    //advance animation
    currentFrame += animationSpeed * deltaTime;

    //handle animation completion
    if (currentFrame >= animations[animationIndex].keyframeCount) {
        switch (currentAnimation) {
            //these 3 are loops so start again
            case AnimationState::Idle:
            case AnimationState::Walk:
            case AnimationState::Run: {
                currentFrame = 0.0f;
                break;
            }


            case AnimationState::Jump: {
                currentFrame = animations[animationIndex].keyframeCount - 1; //keep setting it to the last keyframe until he fucks off
                break;
            }

            case AnimationState::Punch:
            case AnimationState::FlippingTheBird:
            case AnimationState::Eating: {
                playAnimation(AnimationState::Idle);
                break;
            }
        }
    }

    animationIndex = static_cast<int>(currentAnimation); //prevents changing animation mid-animation and showing the old one

    //update model animation
    UpdateModelAnimation(
        *model,
        animations[animationIndex],
        currentFrame
    );
}

void Character::draw() {
    if (model != nullptr) {
        DrawModelEx(
            *model,
            position,
            {0, 1, 0},
            rotation,
            {1, 1, 1},
            WHITE
        );
    } else {
        DrawCapsule(
            position,
            {position.x, position.y + height, position.z},
            0.3f, 6, 4, BLUE
        );
    }
}

void Character::loadAnimations(const std::string& path) {
    unloadAnimations();

    animations = LoadModelAnimations(
        path.c_str(), &animationCount);

    std::cout << "[Character]: Animations loaded: "
        << animationCount << std::endl;
}

void Character::unloadAnimations() {
    if (animations != nullptr) {
        UnloadModelAnimations(animations, animationCount);

        animations = nullptr;
        animationCount = 0;
        currentFrame = 0.0f;
    }
}

void Character::playAnimation(AnimationState animation) {
    if (currentAnimation != animation) {
        currentAnimation = animation;
        currentFrame = 0.0f;
    }
}

void Character::jump() {
    if (isGrounded) {
        verticalVelocity = jumpForce;
        isGrounded = false;

        playAnimation(AnimationState::Jump);
    }
}

void Character::flipTheBird() {
    playAnimation(AnimationState::FlippingTheBird);
}

void Character::eat() {
    playAnimation(AnimationState::Eating);
}

void Character::punch() {
    playAnimation(AnimationState::Punch);
}

void Character::setModel(Model& model) {
    this->model = &model;
}

Vector3 Character::getPosition() const {
    return position;
}

void Character::setPosition(Vector3 position) {
    this->position = position;
}

float Character::getRotation() const {
    return rotation;
}

void Character::setRotation(float rotation) {
    this->rotation = rotation;
}

unsigned int Character::getMoney() const {
    return money;
}

float Character::getHealth() const {
    return health;
}