// Owner: Member 3
//
// STUB. The toggle works and the hooks are wired; the three effects are
// Member 3's work.

#include "horror/HorrorEffect.h"
#include "scenes/Scene.h"
#include "camera/CameraRig.h"
#include "lighting/LightManager.h"

void HorrorEffect::init()
{
    on = false;
    elapsed = 0.0f;
}

void HorrorEffect::toggle()
{
    on = !on;
    elapsed = 0.0f;
}

void HorrorEffect::update(float deltaTime, float totalTime,
                          Scene* scene, CameraRig& camera, LightManager& lights)
{
    (void)totalTime; (void)scene;

    if (!on) {
        // Leave everything the way the other systems expect it.
        camera.setShakeOffset(glm::vec3(0.0f));
        lights.globalIntensity = 1.0f;
        return;
    }

    elapsed += deltaTime;

    // TODO Member 3:
    //  1. camera.setShakeOffset(...) with a small noisy offset
    //  2. lights.globalIntensity = a dim, flickering value
    //  3. walk scene->objects and nudge each transform slowly, then restore
    //     from initialTransform when the effect is switched off
}
