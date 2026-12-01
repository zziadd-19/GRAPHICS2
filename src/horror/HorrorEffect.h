#ifndef HORROR_EFFECT_H
#define HORROR_EFFECT_H

#include <glm/glm.hpp>

class Scene;
class CameraRig;
class LightManager;

// Owner: Member 3
//
// One key (H) toggles the horror effect, in any scene, at any time. The brief
// requires ALL THREE of these while it is on:
//   1. camera movement   - the camera shakes
//   2. light effects     - the lights dim and flicker
//   3. object animations - objects drift on their own, with no interaction
//
// It reaches objects through the frozen Scene object list and lights through
// LightManager::globalIntensity, so neither the scene files nor the light setup
// need to know the horror effect exists.
class HorrorEffect {
public:
    void init();

    void toggle();
    bool isOn() const { return on; }

    // Applies all three effects for this frame. Called by Application after the
    // lights update and before the scene renders.
    void update(float deltaTime, float totalTime,
                Scene* scene, CameraRig& camera, LightManager& lights);

private:
    bool  on = false;
    float elapsed = 0.0f;
};

#endif
