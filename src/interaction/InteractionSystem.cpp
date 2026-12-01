// Owner: Member 4
//
// STUB. The skeleton compiles and runs; the real behaviour is Member 4's work.

#include "interaction/InteractionSystem.h"
#include "scenes/Scene.h"
#include "camera/CameraRig.h"

void InteractionSystem::init()
{
}

void InteractionSystem::update(float deltaTime, Scene* scene, CameraRig& camera,
                               const glm::vec3& playerPos, const glm::vec3& playerForward,
                               bool interactPressed)
{
    (void)deltaTime; (void)scene; (void)camera;
    (void)playerPos; (void)playerForward; (void)interactPressed;

    // TODO Member 4:
    //  - on interactPressed, pick the nearest interactable that passes both
    //    the distance and the viewing-angle test (dot product against
    //    playerForward, compared with cos(triggerAngleDegrees))
    //  - fly the camera to its cameraPosition / cameraLookAt
    //  - advance the animation by deltaTime and apply it to
    //    scene->objects[interactable.objectIndex].transform
    //  - when elapsed passes animationDuration, restore initialTransform and
    //    initialColorTint and release the camera
}
