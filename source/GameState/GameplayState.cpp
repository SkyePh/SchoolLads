#include "GameplayState.h"
#include "../Scene/OutdoorScene.h"
#include "../Scene/AlfieHouseScene.h"
#include "../Scene/ChippyScene.h"

void GameplayState::enter() {
    //setup camera
    camera.up = {0, 1, 0};
    camera.fovy = 60.0f;
    camera.projection = CAMERA_PERSPECTIVE;

    // //request initial scene
    sceneManager.changeScene(new OutdoorScene());
    weatherManager.load(camera);
    weatherManager.startWeather(WeatherType::Rain);

    //load alfie w/ animations
    modelManager.load("alfie",
        "assets/models/characters/alfie.glb");
    player.setModel(modelManager.get("alfie"));
    player.loadAnimations(
        "assets/models/characters/alfie.glb");

    updateCamera();
    std::cout << "camera has been set up\n";
}

void GameplayState::exit() {
    player.unloadAnimations();

    sceneManager.unload();
    weatherManager.unload();
}

void GameplayState::update(float deltaTime) {
    //player controls
    playerController.update(deltaTime);
    player.update(deltaTime);

    //temporary scene switching
    if (IsKeyPressed(KEY_F1)) {
        sceneManager.changeScene(new OutdoorScene());
        player.setPosition({0, 0, 0});
    }

    if (IsKeyPressed(KEY_F2)) {
        sceneManager.changeScene(new ChippyScene());
        player.setPosition({0, 0, 0});
    }

    //update scene
    sceneManager.update(deltaTime);
    //update the weather system
    weatherManager.update(deltaTime, camera);

    //move camera
    cameraController.update(deltaTime);
}

void GameplayState::updateCamera() {
    Vector3 position = player.getPosition();

    //put cam behind alfie
    camera.position = {
        position.x,
        position.y + 3.0f,
        position.z + 5.0f
    };


    camera.target = {
        position.x,
        position.y + 1.0f, //+1 so cam doesnt look at alfies feet (naughty)
        position.z
    };
}

void GameplayState::drawWorld() {
    BeginMode3D(camera);

    //draw current environment
    sceneManager.draw();

    //spawn alfie
    player.draw();

    //draw weather
    weatherManager.draw(camera);

    EndMode3D();
}

void GameplayState::drawUI() {
    DrawText("Version", 20, 20, 20, WHITE);
    DrawText("0.0.14", 20, 45, 20, WHITE);

    std::string playerMoneyUI = std::to_string(player.getMoney());
    DrawText("Money: £", 1150, 40, 20, GREEN);
    DrawText(playerMoneyUI.c_str(), 1240, 40, 20, GREEN);

    std::string playerHealthUI = std::to_string(player.getHealth());
    DrawText("Health: ", 1150, 20, 20, GREEN);
    DrawText(std::to_string(static_cast<int>(player.getHealth())).c_str(), 1230, 20, 20, GREEN);
}

void GameplayState::draw() {
    drawWorld();
    drawUI();
}