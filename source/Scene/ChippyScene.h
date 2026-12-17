#include "Scene.h"
#include "../Resources/ModelManager.h"

class ChippyScene : public Scene {
private:
    ModelManager modelManager;
public:
    void load() override;
    void unload() override;

    void update(float deltaTime) override;
    void draw() override;
};
