// Owner: Member 3
//
// Every effect is a sum of sin() waves of the running time, the same trick the
// lab 5 "materials" chapter uses to animate the light colour
// (sin(glfwGetTime() * k), a different k per channel). Waves at unrelated
// speeds never line up the same way twice, so the motion looks random without
// any random numbers. Objects are moved through their Transform
// (core/Transform.h: translate, rotate, scale, as reference/lab5/
// 6_multiple_lights.cpp places its cubes).

#include "horror/HorrorEffect.h"
#include "scenes/Scene.h"
#include "camera/CameraRig.h"
#include "lighting/LightManager.h"

#include <algorithm>
#include <cmath>

namespace {
    // Camera and lights fade in over this long, so switching on is a creeping
    // change rather than a jump. Objects start moving more slowly still.
    const float RAMP_IN_SECONDS       = 1.5f;
    const float DRIFT_RAMP_IN_SECONDS = 4.0f;

    // 1. Camera shake: a small constant tremble plus a hard jolt every few seconds.
    const float SHAKE_AMOUNT   = 0.035f;   // world units
    const float JOLT_STRENGTH  = 4.0f;     // the jolt shakes this much harder

    // 2. Lights: dimmed to about half, flickering, with short blackouts.
    const float     DIM_LEVEL        = 0.45f;
    const float     FLICKER_AMOUNT   = 0.15f;
    const float     BLACKOUT_LEVEL   = 0.06f;
    const float     BLACKOUT_TRIGGER = 1.75f;   // out of 2: how rarely the blackout comes
    const glm::vec3 HORROR_TINT{ 1.0f, 0.6f, 0.55f };   // everything turns a little red

    // 3. Objects: slow drift around where the scene put them.
    const float DRIFT_SIDEWAYS = 0.15f;   // world units, x and z
    const float DRIFT_LIFT     = 0.10f;   // world units, only upwards so nothing sinks into the floor
    const float DRIFT_TURN     = 8.0f;    // degrees around y
    const float DRIFT_TILT     = 3.0f;    // degrees around z

    // True while Member 4's interaction system is animating this object. It
    // owns the object until it resets it, so the horror effect leaves it alone.
    bool isBeingInteracted(const Scene& scene, int objectIndex)
    {
        for (const Interactable& item : scene.interactables)
            if (item.isActive && item.objectIndex == objectIndex)
                return true;
        return false;
    }
}

void HorrorEffect::init()
{
    on = false;
    elapsed = 0.0f;
    drifted = nullptr;
}

void HorrorEffect::toggle()
{
    on = !on;
    elapsed = 0.0f;
}

void HorrorEffect::update(float deltaTime, float totalTime,
                          Scene* scene, CameraRig& camera, LightManager& lights)
{
    // Effect switched off, or the player left the room while objects were
    // moved: put that room back first. Scenes stay alive in SceneManager, so
    // the pointer is still valid after a switch.
    if (drifted && (!on || drifted != scene)) {
        restoreObjects(*drifted);
        drifted = nullptr;
    }

    if (!on) {
        // Leave everything the way the other systems expect it.
        camera.setShakeOffset(glm::vec3(0.0f));
        lights.globalIntensity = 1.0f;
        lights.globalTint      = glm::vec3(1.0f);
    }
    else {
        elapsed += deltaTime;
        float t    = totalTime;
        float ramp = std::min(elapsed / RAMP_IN_SECONDS, 1.0f);

        // ---- 1. Camera shake ------------------------------------------------
        // Two waves per axis at unrelated speeds.
        glm::vec3 tremble(0.6f * std::sin(t * 23.0f)        + 0.4f * std::sin(t * 37.0f + 1.0f),
                          0.6f * std::sin(t * 29.0f + 2.0f) + 0.4f * std::sin(t * 41.0f),
                          0.5f * std::sin(t * 19.0f + 3.0f) + 0.5f * std::sin(t * 31.0f));
        // A slow wave raised to a high power is zero almost all the time and
        // spikes briefly once per cycle (about every 7 seconds): the jolt.
        float jolt = std::pow(std::max(std::sin(t * 0.9f), 0.0f), 40.0f);
        camera.setShakeOffset(tremble * (SHAKE_AMOUNT * (1.0f + JOLT_STRENGTH * jolt) * ramp));

        // ---- 2. Lights dim and flicker ---------------------------------------
        float level = DIM_LEVEL + FLICKER_AMOUNT * std::sin(t * 11.0f) * std::sin(t * 3.7f);
        // Two slow waves only peak together now and then: a short blackout.
        if (std::sin(t * 1.3f) + std::sin(t * 2.1f + 0.5f) > BLACKOUT_TRIGGER)
            level = BLACKOUT_LEVEL;
        lights.globalIntensity = glm::mix(1.0f, level, ramp);
        lights.globalTint      = glm::mix(glm::vec3(1.0f), HORROR_TINT, ramp);

        // ---- 3. Objects drift on their own -----------------------------------
        if (scene) {
            float strength = std::min(elapsed / DRIFT_RAMP_IN_SECONDS, 1.0f);
            driftObjects(*scene, elapsed, strength);
            drifted = scene;
        }
    }

    // The flashlight goes where the camera looks, shake included (lab 5 5_3).
    lights.attachSpotLight(camera.getPosition(), camera.getForward());
}

void HorrorEffect::driftObjects(Scene& scene, float time, float strength)
{
    for (size_t i = 0; i < scene.objects.size(); ++i) {
        if (isBeingInteracted(scene, (int)i))
            continue;

        SceneObject& object = scene.objects[i];
        float phase = 1.7f * (float)i;   // each object moves out of step with the others

        // Always from the initial pose, so nothing wanders off over time and
        // the restore is exact.
        Transform moved = object.initialTransform;
        moved.position.x += DRIFT_SIDEWAYS * std::sin(time * 0.35f + phase) * strength;
        moved.position.z += DRIFT_SIDEWAYS * std::sin(time * 0.28f + 1.3f * phase) * strength;
        moved.position.y += DRIFT_LIFT * (0.5f + 0.5f * std::sin(time * 0.8f + phase)) * strength;
        moved.rotationDegrees.y += DRIFT_TURN * std::sin(time * 0.45f + phase) * strength;
        moved.rotationDegrees.z += DRIFT_TILT * std::sin(time * 0.9f + phase) * strength;

        object.transform = moved;
    }
}

void HorrorEffect::restoreObjects(Scene& scene)
{
    for (size_t i = 0; i < scene.objects.size(); ++i) {
        if (isBeingInteracted(scene, (int)i))
            continue;
        scene.objects[i].transform = scene.objects[i].initialTransform;
    }
}
