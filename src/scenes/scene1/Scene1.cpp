// Owner: Member 1
//
// Scene 1: the living room of the haunted house.
// Models placed to form a believable room: sofa and chair around a coffee table,
// bookshelf and cabinet along the back wall, lamp beside the sofa, clock and
// mirror on the walls.
//
// Lab reference: model loading from reference/lab4/model.h, transforms from
// reference/lab5/6_multiple_lights.cpp (translate, rotate, scale per object).

#include "scenes/scene1/Scene1.h"
#include "core/Model.h"

#include <glm/gtc/matrix_transform.hpp>

namespace {
    // Helper: creates a SceneObject, copies transform into initialTransform.
    SceneObject makeObject(const std::string& name, const std::string& path,
                           glm::vec3 pos, glm::vec3 rot, glm::vec3 scl)
    {
        SceneObject obj;
        obj.name  = name;
        obj.model = std::make_shared<Model>(path);
        obj.transform.position        = pos;
        obj.transform.rotationDegrees = rot;
        obj.transform.scale           = scl;
        obj.initialTransform = obj.transform;
        return obj;
    }
}

void Scene1::load()
{
    if (isLoaded)
        return;

    bounds.min = glm::vec3(-10.0f, 0.0f, -10.0f);
    bounds.max = glm::vec3( 10.0f, 5.0f,  10.0f);
    spawnPoint = glm::vec3(0.0f, 0.0f, 5.0f);

    ground.init(ASSET_DIR "scene1/floor.png", 20.0f, 8.0f);

    // --- 8 models, each unique, placed in a living-room layout ---
    // Indices 0-3 are non-interactive, 4-7 are the 4 interactables.

    // 0: Sofa — centre-left, facing inward
    objects.push_back(makeObject("Sofa",
        ASSET_DIR "scene1/sofa/model.obj",
        glm::vec3(-4.0f, 0.0f, 1.0f), glm::vec3(0.0f, 90.0f, 0.0f), glm::vec3(2.0f)));

    // 1: Coffee Table — centre of the room, in front of the sofa
    objects.push_back(makeObject("Table",
        ASSET_DIR "scene1/table/model.obj",
        glm::vec3(-1.0f, 0.0f, 1.0f), glm::vec3(0.0f), glm::vec3(2.0f)));

    // 2: Bookshelf — back wall
    objects.push_back(makeObject("Bookshelf",
        ASSET_DIR "scene1/bookshelf/model.obj",
        glm::vec3(0.0f, 0.0f, -9.0f), glm::vec3(0.0f), glm::vec3(2.0f)));

    // 3: Clock — on the back wall, up high
    objects.push_back(makeObject("Clock",
        ASSET_DIR "scene1/clock/model.obj",
        glm::vec3(-6.0f, 2.5f, -9.0f), glm::vec3(0.0f), glm::vec3(2.0f)));

    // 4: Chair — interactive (Rotate: spins around)
    objects.push_back(makeObject("Chair",
        ASSET_DIR "scene1/chair/model.obj",
        glm::vec3(2.0f, 0.0f, 2.0f), glm::vec3(0.0f, -45.0f, 0.0f), glm::vec3(2.0f)));

    // 5: Cabinet/Dresser — interactive (Translate: drawer slides open)
    objects.push_back(makeObject("Cabinet",
        ASSET_DIR "scene1/cabinet/model.obj",
        glm::vec3(6.0f, 0.0f, -8.0f), glm::vec3(0.0f), glm::vec3(2.0f)));

    // 6: Lamp — interactive (ColorChange: turns on)
    objects.push_back(makeObject("Lamp",
        ASSET_DIR "scene1/lamp/model.obj",
        glm::vec3(-5.0f, 0.0f, -2.0f), glm::vec3(0.0f), glm::vec3(2.0f)));

    // 7: Mirror — interactive (Scale: zooms in creepily)
    objects.push_back(makeObject("Mirror",
        ASSET_DIR "scene1/mirror/model.obj",
        glm::vec3(9.0f, 0.0f, 0.0f), glm::vec3(0.0f, -90.0f, 0.0f), glm::vec3(2.0f)));

    // --- 4 interactables, each a different AnimationType ---

    Interactable chair;
    chair.name                = "Chair";
    chair.objectIndex         = 4;
    chair.triggerDistance      = 3.0f;
    chair.triggerAngleDegrees = 45.0f;
    chair.cameraPosition      = glm::vec3(2.0f, 2.0f, 5.0f);
    chair.cameraLookAt        = glm::vec3(2.0f, 0.5f, 2.0f);
    chair.animation           = AnimationType::Rotate;
    chair.animationAmount     = 360.0f;
    chair.animationDuration   = 2.0f;
    interactables.push_back(chair);

    Interactable cabinet;
    cabinet.name                = "Cabinet";
    cabinet.objectIndex         = 5;
    cabinet.triggerDistance      = 3.0f;
    cabinet.triggerAngleDegrees = 45.0f;
    cabinet.cameraPosition      = glm::vec3(6.0f, 1.5f, -6.0f);
    cabinet.cameraLookAt        = glm::vec3(6.0f, 1.0f, -8.0f);
    cabinet.animation           = AnimationType::Translate;
    cabinet.animationAmount     = 1.0f;
    cabinet.animationDuration   = 1.2f;
    interactables.push_back(cabinet);

    Interactable lamp;
    lamp.name                = "Lamp";
    lamp.objectIndex         = 6;
    lamp.triggerDistance      = 3.0f;
    lamp.triggerAngleDegrees = 45.0f;
    lamp.cameraPosition      = glm::vec3(-3.0f, 2.0f, -2.0f);
    lamp.cameraLookAt        = glm::vec3(-5.0f, 1.5f, -2.0f);
    lamp.animation           = AnimationType::ColorChange;
    lamp.animationAmount     = 1.0f;
    lamp.animationDuration   = 1.0f;
    interactables.push_back(lamp);

    Interactable mirror;
    mirror.name                = "Mirror";
    mirror.objectIndex         = 7;
    mirror.triggerDistance      = 4.0f;
    mirror.triggerAngleDegrees = 40.0f;
    mirror.cameraPosition      = glm::vec3(6.0f, 1.5f, 0.0f);
    mirror.cameraLookAt        = glm::vec3(9.0f, 1.5f, 0.0f);
    mirror.animation           = AnimationType::Scale;
    mirror.animationAmount     = 1.5f;
    mirror.animationDuration   = 1.5f;
    interactables.push_back(mirror);

    isLoaded = true;
}

void Scene1::update(float deltaTime)
{
    (void)deltaTime;
}

void Scene1::render(Shader& shader)
{
    ground.render(shader);

    for (auto& obj : objects) {
        shader.setMat4("model", obj.transform.getMatrix());
        shader.setVec3("objectTint", obj.colorTint);
        shader.setFloat("material.shininess", 32.0f);
        obj.model->Draw(shader);
    }
}
