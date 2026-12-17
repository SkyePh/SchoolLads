#include "WeatherManager.h"

void WeatherManager::load(Camera3D& camera) {
    rain.load(camera);
}

void WeatherManager::unload() {
    stopWeather();
    rain.unload();
}

void WeatherManager::startWeather(WeatherType weather) {
    stopWeather();

    currentWeather = weather;

    switch (currentWeather) {
        case WeatherType::Rain: {
            rain.start();
            break;
        }

        default: {
            break;
        }
    }
}

void WeatherManager::stopWeather() {
    switch (currentWeather) {
        case WeatherType::Rain: {
            rain.stop();
            break;
        }

        default: {
            break;
        }
    }

    currentWeather = WeatherType::None;
}

void WeatherManager::update(float deltaTime, Camera3D& camera) {
    switch (currentWeather) {
        case WeatherType::Rain: {
            rain.update(deltaTime, camera);
            break;
        }

        default: {
            break;
        }
    }
}

void WeatherManager::draw(Camera3D& camera) {
    switch (currentWeather) {
        case WeatherType::Rain: {
            rain.draw();
            break;
        }

        default: {
            break;
        }
    }
}