// Owner: Member 4
//
#include "interaction/InteractionSystem.h"
#include "scenes/Scene.h"
#include "camera/CameraRig.h"

#include <algorithm>
#include <cmath>

namespace {
    constexpr float CAMERA_TRAVEL_SECONDS = 0.65f;

    float smoothStep(float t)
    {
        t = std::clamp(t, 0.0f, 1.0f);
        return t * t * (3.0f - 2.0f * t);
    }

    bool hasValidObject(const Scene& scene, const Interactable& item)
    {
        return item.objectIndex >= 0 &&
               static_cast<size_t>(item.objectIndex) < scene.objects.size();
    }

    void applyAnimation(SceneObject& object, const Interactable& item, float progress)
    {
        progress = std::clamp(progress, 0.0f, 1.0f);
        object.transform = object.initialTransform;
        object.colorTint = object.initialColorTint;

        switch (item.animation) {
        case AnimationType::Rock:
            // Five swings that fade out; amount is the largest tilt in degrees.
            object.transform.rotationDegrees.x += item.animationAmount *
                std::sin(progress * 31.4159f) * (1.0f - 0.6f * progress);
            break;
        case AnimationType::Flicker:
        case AnimationType::Screen:
            break;   // nothing moves: the scene renders these
        case AnimationType::Translate:
            // Lab 5 builds a model transform by applying a translation to its matrix.
            // This interaction translates along the object's local X axis.
            object.transform.position.x += item.animationAmount * progress;
            break;
        case AnimationType::Rotate:
            // Lab 5 uses glm::rotate; Transform stores the corresponding Euler angles.
            object.transform.rotationDegrees.y += item.animationAmount * progress;
            break;
        case AnimationType::Scale: {
            const float factor = glm::mix(1.0f, item.animationAmount, progress);
            object.transform.scale = object.initialTransform.scale * factor;
            break;
        }
        case AnimationType::ColorChange: {
            // Not from the labs: objectTint is the agreed shader hook for this required animation.
            const glm::vec3 sicklyGreen(0.55f, 1.0f, 0.30f);
            const float strength = std::clamp(item.animationAmount, 0.0f, 1.0f) * progress;
            object.colorTint = glm::mix(object.initialColorTint, sicklyGreen, strength);
            break;
        }
        }
    }
}

void InteractionSystem::init()
{
    phase = Phase::Idle;
    activeIndex = -1;
    elapsed = 0.0f;
    activeScene = nullptr;
}

void InteractionSystem::update(float deltaTime, Scene* scene, CameraRig& camera,
                               const glm::vec3& playerPos, const glm::vec3& playerForward,
                               bool interactPressed)
{
    // A scene switch may happen while the camera is overridden. Restore the
    // old scene's object and return camera control before looking at the new one.
    if (phase != Phase::Idle && scene != activeScene) {
        finish(activeScene, camera);
    }

    if (!scene)
        return;

    if (phase == Phase::Idle && interactPressed) {
        const float forwardLength2 = glm::dot(playerForward, playerForward);
        if (forwardLength2 > 0.000001f) {
            const glm::vec3 forward = glm::normalize(playerForward);
            float bestAlignment = -2.0f;
            int closestIndex = -1;

            for (size_t i = 0; i < scene->interactables.size(); ++i) {
                const Interactable& item = scene->interactables[i];
                if (!hasValidObject(*scene, item) || item.isActive ||
                    item.triggerDistance <= 0.0f || item.animationDuration <= 0.0f)
                    continue;

                const glm::vec3 toObject = scene->objects[item.objectIndex].transform.position - playerPos;
                const float distance = glm::length(toObject);
                if (distance <= 0.0001f || distance > item.triggerDistance)
                    continue;

                const float halfAngle = std::clamp(item.triggerAngleDegrees, 0.0f, 180.0f);
                const float minDot = std::cos(glm::radians(halfAngle));
                const float facing = glm::dot(forward, toObject / distance);
                if (facing < minDot)
                    continue;

                // Of everything in reach, take what the camera points at most, so
                // looking up or down separates the mirror from the drawer under it.
                const float alignment = glm::dot(camera.getForward(), glm::normalize(
                    scene->objects[item.objectIndex].transform.position - camera.getPosition()));
                if (alignment > bestAlignment) {
                    bestAlignment = alignment;
                    closestIndex = static_cast<int>(i);
                }
            }

            if (closestIndex >= 0) {
                Interactable& item = scene->interactables[closestIndex];
                activeIndex = closestIndex;
                activeScene = scene;
                elapsed = 0.0f;
                item.elapsed = 0.0f;
                item.isActive = true;

                cameraStartPosition = camera.getPosition();
                cameraStartLookAt = cameraStartPosition + camera.getForward();
                cameraEndPosition = item.cameraPosition;
                cameraEndLookAt = item.cameraLookAt;
                phase = Phase::CameraIn;
            }
        }
    }

    if (phase == Phase::Idle)
        return;

    if (!hasValidObject(*activeScene, activeScene->interactables[activeIndex])) {
        finish(activeScene, camera);
        return;
    }

    Interactable& item = activeScene->interactables[activeIndex];
    SceneObject& object = activeScene->objects[item.objectIndex];
    elapsed += std::max(deltaTime, 0.0f);

    switch (phase) {
    case Phase::CameraIn: {
        // Not from the labs: smooth camera interpolation is needed for the brief's fly-to interaction.
        const float t = elapsed / CAMERA_TRAVEL_SECONDS;
        const float eased = smoothStep(t);
        camera.setOverride(glm::mix(cameraStartPosition, cameraEndPosition, eased),
                           glm::mix(cameraStartLookAt, cameraEndLookAt, eased));
        if (t >= 1.0f) {
            phase = Phase::Animate;
            elapsed = 0.0f;
            item.elapsed = 0.0f;
        }
        break;
    }
    case Phase::Animate: {
        const float t = std::clamp(elapsed / item.animationDuration, 0.0f, 1.0f);
        item.elapsed = elapsed;
        applyAnimation(object, item, smoothStep(t));
        camera.setOverride(cameraEndPosition, cameraEndLookAt);
        if (t >= 1.0f) {
            phase = Phase::CameraOut;
            elapsed = 0.0f;
        }
        break;
    }
    case Phase::CameraOut: {
        const float t = elapsed / CAMERA_TRAVEL_SECONDS;
        const float eased = smoothStep(t);
        // The player is frozen during the interaction, so its normal camera
        // pose at release is the original navigation pose.
        camera.setOverride(glm::mix(cameraEndPosition, cameraStartPosition, eased),
                           glm::mix(cameraEndLookAt, cameraStartLookAt, eased));
        if (t >= 1.0f)
            finish(activeScene, camera);
        break;
    }
    case Phase::Idle:
        break;
    }
}

void InteractionSystem::finish(Scene* scene, CameraRig& camera)
{
    if (scene && activeIndex >= 0 &&
        static_cast<size_t>(activeIndex) < scene->interactables.size()) {
        Interactable& item = scene->interactables[activeIndex];
        if (hasValidObject(*scene, item)) {
            SceneObject& object = scene->objects[item.objectIndex];
            object.transform = object.initialTransform;
            object.colorTint = object.initialColorTint;
        }
        item.isActive = false;
        item.elapsed = 0.0f;
    }

    camera.clearOverride();
    phase = Phase::Idle;
    activeIndex = -1;
    elapsed = 0.0f;
    activeScene = nullptr;
}
