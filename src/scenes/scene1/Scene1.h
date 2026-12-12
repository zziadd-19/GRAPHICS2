#ifndef SCENE1_H
#define SCENE1_H

#include "scenes/Scene.h"
#include "core/Ground.h"
#include "scenes/scene1/Room.h"

// Owner: Member 1
//
// Scene 1: the living room of the haunted house.
//
// What the brief needs from this file:
//   - at least 8 imported models, none of them repeated here or in Scene 2
//   - 4 of them interactive, declared in `interactables`
//   - a ground surface
//   - bounds the player cannot walk out of
//   - a believable room layout, not objects scattered at random
//
// It is already registered with SceneManager, so nothing outside this folder
// has to change as the room is filled in.
class Scene1 : public Scene {
public:
    void load() override;
    void update(float deltaTime) override;
    void render(Shader& shader) override;
    const char* getName() const override { return "Living Room"; }

private:
    Ground ground;
    Room   room;

    // The top drawer, cut out of the cabinet model so it can slide on its own.
    std::shared_ptr<Model> drawer;
    float                  time = 0.0f;
};

#endif
