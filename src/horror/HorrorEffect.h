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
//
// Objects are always moved relative to their initialTransform, never from
// where they were last frame, so switching the effect off (or leaving the
// room) puts every object back exactly where the scene placed it.
class HorrorEffect {
public:
    void init();

    void toggle();
    bool isOn() const { return on; }

    // Applies all three effects for this frame. Called by Application after the
    // lights update and before the scene renders. It also hands the camera pose
    // to the flashlight every frame, on or off, since this is the one Member 3
    // hook that receives the camera.
    void update(float deltaTime, float totalTime,
                Scene* scene, CameraRig& camera, LightManager& lights);

private:
    // Sets each object's transform to its initial pose plus a slow drift.
    void driftObjects(Scene& scene, float time, float strength);

    // Puts every object back to its initialTransform, except one an
    // interaction is animating right now (the interaction resets that itself).
    static void restoreObjects(Scene& scene);

    bool   on = false;
    float  elapsed = 0.0f;         // seconds since the effect was switched on
    Scene* drifted = nullptr;      // the scene whose objects are moved right now
};

#endif
