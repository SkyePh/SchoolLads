#include "Weather/Rain.h"

enum class WeatherType {
    None,
    Rain,
    Snow,
    Fog
};

class WeatherManager {
private:
    WeatherType currentWeather = WeatherType::None;

    Rain rain;
public:
    void load(Camera3D& camera);
    void unload();

    void startWeather(WeatherType weather);
    void stopWeather();

    void update(float deltaTime, Camera3D& camera);
    void draw(Camera3D& camera);
};
