#ifndef SCENE2_H
#define SCENE2_H

#include "scenes/Scene.h"
#include "scenes/scene2/Basement.h"
#include "core/Ground.h"

// Owner: Member 4
//
// Scene 2: the basement. Ten imported models (none shared with Scene 1), four
// of them interactive; the room itself is built by Basement.
class Scene2 : public Scene {
public:
    void load() override;
    void update(float deltaTime) override;
    void render(Shader& shader) override;
    const char* getName() const override { return "Basement"; }

private:
    Ground   ground;
    Basement basement;
};

#endif
