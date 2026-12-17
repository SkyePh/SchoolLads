cmake_minimum_required(VERSION 3.20)
project(SchoolLads)

set(CMAKE_CXX_STANDARD 20)

list(APPEND CMAKE_PREFIX_PATH "/opt/homebrew")

find_package(raylib REQUIRED)

add_executable(SchoolLads
        main.cpp
        source/Game/Game.cpp
        source/Game/Game.h
        source/GameState/GameState.cpp
        source/GameState/GameState.h
        source/GameState/MainMenuState.cpp
        source/GameState/MainMenuState.h
        source/GameState/GameplayState.cpp
        source/GameState/GameplayState.h
        source/Entities/Character.cpp
        source/Entities/Character.h
        source/Controllers/PlayerController.cpp
        source/Controllers/PlayerController.h
        source/Scene/Scene.h
        source/Scene/SceneManager.cpp
        source/Scene/SceneManager.h
        source/Scene/OutdoorScene.cpp
        source/Scene/OutdoorScene.h
        source/Scene/AlfieHouseScene.cpp
        source/Scene/AlfieHouseScene.h
        source/Environment/Skybox.cpp
        source/Environment/Skybox.h
        source/Resources/ModelManager.cpp
        source/Resources/ModelManager.h
        source/Controllers/CameraController.cpp
        source/Controllers/CameraController.h
        source/Environment/Weather/Rain.cpp
        source/Environment/Weather/Rain.h
        source/Environment/WeatherManager.cpp
        source/Environment/WeatherManager.h
        source/Scene/ChippyScene.cpp
        source/Scene/ChippyScene.h
)

target_link_libraries(SchoolLads PRIVATE raylib)