#ifndef INTERACTION_SYSTEM_H
#define INTERACTION_SYSTEM_H

#include <glm/glm.hpp>

class Scene;
class CameraRig;

// Owner: Member 4
//
// Runs the whole interaction flow described in the brief:
//   1. the player presses the interact key (E)
//   2. find the nearest interactable that passes BOTH the distance test and
//      the viewing-angle test; if none passes, nothing happens
//   3. move the camera to that interactable's camera pose
//   4. play its animation on the matching SceneObject
//   5. when it finishes, hand control back and reset the object to its
//      initialTransform / initialColorTint
//
// It works on any Scene through the frozen Scene interface, so it never needs
// to know whether it is driving Scene 1 or Scene 2.
class InteractionSystem {
public:
    void init();

    // Called every frame by Application, before the scene update.
    // interactPressed is true only on the frame the key goes down.
    void update(float deltaTime, Scene* scene, CameraRig& camera,
                const glm::vec3& playerPos, const glm::vec3& playerForward,
                bool interactPressed);

    // True while an interaction is playing. Member 2 freezes normal
    // navigation while this is true.
    bool isInteracting() const { return activeIndex >= 0; }

private:
    enum class Phase { Idle, CameraIn, Animate, CameraOut };

    void finish(Scene* scene, CameraRig& camera);

    Phase phase = Phase::Idle;
    int activeIndex = -1;
    float elapsed = 0.0f;
    Scene* activeScene = nullptr;

    glm::vec3 cameraStartPosition{ 0.0f };
    glm::vec3 cameraStartLookAt{ 0.0f };
    glm::vec3 cameraEndPosition{ 0.0f };
    glm::vec3 cameraEndLookAt{ 0.0f };
};

#endif
