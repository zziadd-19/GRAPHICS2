// Owner: Member 4
//
#include "scenes/scene2/Scene2.h"
#include "core/Model.h"

#include <memory>
#include <string>
#include <utility>

namespace {
    int addBasementObject(Scene& scene, const char* name, const char* modelFile,
                          const glm::vec3& position, const glm::vec3& rotation,
                          const glm::vec3& scale)
    {
        SceneObject object;
        object.name = name;
        object.model = std::make_shared<Model>(std::string(ASSET_DIR) + "scene2/" + modelFile);
        object.transform.position = position;
        object.transform.rotationDegrees = rotation;
        object.transform.scale = scale;
        object.initialTransform = object.transform;
        object.colorTint = glm::vec3(1.0f);
        object.initialColorTint = object.colorTint;
        scene.objects.push_back(std::move(object));
        return static_cast<int>(scene.objects.size()) - 1;
    }

    Interactable makeBasementInteraction(const char* name, int objectIndex,
                                         const glm::vec3& cameraPosition,
                                         const glm::vec3& cameraLookAt,
                                         AnimationType animation, float amount,
                                         float duration)
    {
        Interactable item;
        item.name = name;
        item.objectIndex = objectIndex;
        item.triggerDistance = 3.5f;
        item.triggerAngleDegrees = 38.0f;
        item.cameraPosition = cameraPosition;
        item.cameraLookAt = cameraLookAt;
        item.animation = animation;
        item.animationAmount = amount;
        item.animationDuration = duration;
        return item;
    }
}

void Scene2::load()
{
    if (isLoaded)
        return;

    bounds.min = glm::vec3(-10.0f, 0.0f, -10.0f);
    bounds.max = glm::vec3( 10.0f, 5.0f,  10.0f);
    spawnPoint = glm::vec3(0.0f, 0.0f, 7.0f);

    ground.init(ASSET_DIR "scene2/floor.ppm", 20.0f, 8.0f);
    objects.clear();
    interactables.clear();

    // Perimeter storage and work area leave a clear route from the stairs
    // through the centre of the basement.
    addBasementObject(*this, "workbench", "workbench.obj",
                      {-6.5f, 0.0f, -6.5f}, {0.0f, 90.0f, 0.0f}, {1.4f, 1.4f, 1.4f});
    addBasementObject(*this, "shelves", "shelves.obj",
                      {-8.2f, 0.0f, 0.0f}, {0.0f, 90.0f, 0.0f}, {1.5f, 1.5f, 1.5f});
    const int crateIndex = addBasementObject(*this, "crate", "crate.obj",
                      {-4.2f, 0.0f, 0.2f}, {0.0f, 16.0f, 0.0f}, {1.0f, 1.0f, 1.0f});
    addBasementObject(*this, "barrel", "barrel.obj",
                      {2.3f, 0.0f, -7.0f}, {0.0f, -12.0f, 0.0f}, {1.2f, 1.2f, 1.2f});
    const int lockerIndex = addBasementObject(*this, "tool locker", "tool_locker.obj",
                      {6.7f, 0.0f, -5.4f}, {0.0f, -90.0f, 0.0f}, {1.3f, 1.3f, 1.3f});
    const int pipeIndex = addBasementObject(*this, "pipe assembly", "pipe_assembly.obj",
                      {7.8f, 0.0f, 1.0f}, {0.0f, 180.0f, 0.0f}, {1.2f, 1.2f, 1.2f});
    addBasementObject(*this, "workshop stool", "workshop_stool.obj",
                      {0.0f, 0.0f, -3.6f}, {0.0f, 25.0f, 0.0f}, {1.2f, 1.2f, 1.2f});
    const int heaterIndex = addBasementObject(*this, "water heater", "water_heater.obj",
                      {5.6f, 0.0f, 5.4f}, {0.0f, 180.0f, 0.0f}, {1.3f, 1.3f, 1.3f});

    interactables.push_back(makeBasementInteraction(
        "crate", crateIndex, {-2.0f, 1.4f, 2.4f}, {-4.2f, 0.8f, 0.2f},
        AnimationType::Scale, 1.18f, 1.6f));
    interactables.push_back(makeBasementInteraction(
        "tool locker", lockerIndex, {3.7f, 1.5f, -3.6f}, {6.7f, 1.0f, -5.4f},
        AnimationType::Translate, 0.65f, 1.8f));
    interactables.push_back(makeBasementInteraction(
        "pipe valve", pipeIndex, {5.4f, 1.5f, 2.0f}, {7.8f, 1.2f, 1.0f},
        AnimationType::Rotate, 110.0f, 1.7f));
    interactables.push_back(makeBasementInteraction(
        "water heater", heaterIndex, {3.3f, 1.5f, 6.2f}, {5.6f, 1.4f, 5.4f},
        AnimationType::ColorChange, 0.85f, 1.5f));

    isLoaded = true;
}

void Scene2::update(float deltaTime)
{
    (void)deltaTime;
}

void Scene2::render(Shader& shader)
{
    ground.render(shader);

    for (SceneObject& object : objects) {
        if (!object.model)
            continue;

        shader.setMat4("model", object.transform.getMatrix());
        shader.setVec3("objectTint", object.colorTint);
        object.model->Draw(shader);
    }
}
