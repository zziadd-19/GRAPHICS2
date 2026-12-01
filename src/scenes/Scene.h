#ifndef SCENE_H
#define SCENE_H

#include "core/Transform.h"
#include "interaction/Interactable.h"

#include <glm/glm.hpp>
#include <memory>
#include <string>
#include <vector>

class Model;
class Shader;

// ===========================================================================
// FROZEN FILE. Changing anything here affects all four members, so it needs
// team agreement first. Adding your own scene does NOT require a change here.
// ===========================================================================
//
// One object standing in a scene: a loaded model plus where to put it.
//
// initialTransform is the pose the object is built with. The interaction system
// (Member 4) animates `transform` and then copies initialTransform back, which
// is how the brief's "object returns to its initial state" is satisfied, and
// the horror system (Member 3) animates `transform` the same way. Neither of
// them needs to know which scene the object belongs to.
struct SceneObject {
    std::string            name;
    std::shared_ptr<Model> model;
    Transform              transform;
    Transform              initialTransform;
    glm::vec3              colorTint{ 1.0f, 1.0f, 1.0f };  // 1,1,1 = the model's own texture
    glm::vec3              initialColorTint{ 1.0f, 1.0f, 1.0f };
};

// An axis-aligned box the player may not leave. The brief requires limits on
// left, right, forward and backward; Member 2 clamps the player against this.
struct SceneBounds {
    glm::vec3 min{ -10.0f, 0.0f, -10.0f };
    glm::vec3 max{ 10.0f, 10.0f, 10.0f };
};

// Base class for every scene. Member 1 writes Scene1, Member 4 writes Scene2,
// and both only fill in the four methods below plus the data members.
class Scene {
public:
    virtual ~Scene() = default;

    // Load models and textures, fill objects, interactables, bounds and
    // spawnPoint. Called once, the first time the scene is shown.
    virtual void load() = 0;

    // Per-frame scene logic. Ambient animation that belongs to this scene only.
    // Interactions, lighting and the horror effect are applied from outside, so
    // do not handle them here.
    virtual void update(float deltaTime) = 0;

    // Draw every object. The shader is already in use and already has the view
    // and projection matrices and all light uniforms set by Application.
    virtual void render(Shader& shader) = 0;

    virtual const char* getName() const = 0;

    // Read by the rest of the engine; filled in by the scene that owns them.
    std::vector<SceneObject>  objects;
    std::vector<Interactable> interactables;
    SceneBounds               bounds;
    glm::vec3                 spawnPoint{ 0.0f, 0.0f, 0.0f };

    bool isLoaded = false;
};

#endif
