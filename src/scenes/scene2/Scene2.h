#ifndef SCENE2_H
#define SCENE2_H

#include "scenes/Scene.h"
#include "core/Ground.h"

// Owner: Member 4
//
// Scene 2: the basement of the haunted house.
//
// What the brief needs from this file:
//   - at least 8 imported models, none of them repeated here or in Scene 1
//   - 4 of them interactive, declared in `interactables`
//   - a ground surface
//   - bounds the player cannot walk out of
//   - a believable room layout, not objects scattered at random
//
// It is already registered with SceneManager, so nothing outside this folder
// has to change as the room is filled in.
class Scene2 : public Scene {
public:
    void load() override;
    void update(float deltaTime) override;
    void render(Shader& shader) override;
    const char* getName() const override { return "Basement"; }

private:
    Ground ground;
};

#endif
