#include "WeatherManager.h"

void WeatherManager::load() {
    rain.load();
}

void WeatherManager::unload() {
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
            rain.update(deltaTime);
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
            rain.draw(camera);
            break;
        }

        default: {
            break;
        }
    }
}