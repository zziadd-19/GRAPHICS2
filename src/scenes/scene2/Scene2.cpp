// Owner: Member 4
//
// STUB. Loads nothing yet, so the skeleton runs with an empty room.

#include "scenes/scene2/Scene2.h"
#include "core/Model.h"

void Scene2::load()
{
    if (isLoaded)
        return;

    bounds.min  = glm::vec3(-10.0f, 0.0f, -10.0f);
    bounds.max  = glm::vec3( 10.0f, 5.0f,  10.0f);
    spawnPoint  = glm::vec3(0.0f, 0.0f, 5.0f);

    // TODO Member 4:
    //  - ground.init(ASSET_DIR "scene2/floor.jpg", 20.0f, 8.0f);
    //  - load 8+ models from assets/scene2/ into `objects`, each with its own
    //    transform, and copy that transform into initialTransform
    //  - declare 4 entries in `interactables`, each pointing at its object by
    //    index, with its own triggerDistance, triggerAngleDegrees, camera pose
    //    and a DIFFERENT AnimationType (the brief requires multiple types)

    isLoaded = true;
}

void Scene2::update(float deltaTime)
{
    (void)deltaTime;
    // TODO Member 4: any ambient motion that belongs to this room only.
}

void Scene2::render(Shader& shader)
{
    ground.render(shader);

    // TODO Member 4: for each object, set the "model" matrix from
    // transform.getMatrix() and "objectTint" from colorTint, then
    // object.model->Draw(shader).
    (void)shader;
}
