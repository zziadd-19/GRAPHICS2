// Owner: Member 3
//
// One mood per room. Light values follow reference/lab5/6_multiple_lights.cpp
// (ambient low, diffuse main, specular for highlights) and the attenuation
// rows come from the lab 5 point-light table (chapter 5_2):
//
//   range  7: linear 0.70,  quadratic 1.8
//   range 13: linear 0.35,  quadratic 0.44
//   range 20: linear 0.22,  quadratic 0.20
//   range 32: linear 0.14,  quadratic 0.07
//   range 50: linear 0.09,  quadratic 0.032
//
// Both rooms are roughly 20 x 20 with a 5 high ceiling (x and z from -10 to
// 10). If a room's furniture moves, move the matching light here; the scene
// files never contain light code.

#include "lighting/SceneLights.h"
#include "lighting/LightManager.h"

namespace {
    void setAttenuation(PointLight& light, float linear, float quadratic)
    {
        light.constant  = 1.0f;
        light.linear    = linear;
        light.quadratic = quadratic;
    }

    // Ambient is a small share of the diffuse colour, as in the lab
    // (ambientColor = diffuseColor * 0.2), so each lamp also tints its corner.
    PointLight makePointLight(const glm::vec3& position, const glm::vec3& color,
                              LightAnimation animation, float speed)
    {
        PointLight light;
        light.position       = position;
        light.diffuse        = color;
        light.ambient        = color * 0.1f;
        light.specular       = color;
        light.animation      = animation;
        light.animationSpeed = speed;
        return light;
    }

    // The player's flashlight. Position and direction are filled every frame
    // from the camera (LightManager::attachSpotLight).
    void setupFlashlight(SpotLight& spot, const glm::vec3& color,
                         float cutOff, float outerCutOff)
    {
        spot.ambient            = glm::vec3(0.0f);
        spot.diffuse            = color;
        spot.specular           = color;
        spot.constant           = 1.0f;
        spot.linear             = 0.09f;   // range 50: reaches across the room
        spot.quadratic          = 0.032f;
        spot.cutOffDegrees      = cutOff;
        spot.outerCutOffDegrees = outerCutOff;
    }

    // Living room: moonlight through the window is most of the light, with a
    // fire in the fireplace, a weak table lamp, a dying chandelier and one
    // light in the corner that should not be there.
    void setupLivingRoom(LightManager& lights)
    {
        // Cold, blue-white moonlight slanting in from one side.
        lights.dirLight.direction = glm::vec3(-0.5f, -1.0f, -0.35f);
        lights.dirLight.ambient   = glm::vec3(0.05f, 0.05f, 0.08f);
        lights.dirLight.diffuse   = glm::vec3(0.28f, 0.32f, 0.45f);
        lights.dirLight.specular  = glm::vec3(0.30f, 0.32f, 0.40f);

        // 0: the fireplace, against the back wall, low and orange.
        lights.pointLights[0] = makePointLight({ 0.3f, 0.7f, -6.1f },
                                               { 1.0f, 0.5f, 0.15f },
                                               LightAnimation::Flicker, 1.0f);
        setAttenuation(lights.pointLights[0], 0.22f, 0.20f);   // range 20

        // 1: the floor lamp beside the sofa, warm yellow, breathing slowly.
        lights.pointLights[1] = makePointLight({ -3.0f, 2.2f, -3.0f },
                                               { 0.9f, 0.75f, 0.45f },
                                               LightAnimation::Pulse, 0.6f);
        setAttenuation(lights.pointLights[1], 0.35f, 0.44f);   // range 13

        // 2: the lamp on the ceiling fan, the room's main light. It sits just
        // under the bulb that scenes/scene1/Room.cpp draws.
        lights.pointLights[2] = makePointLight({ 0.0f, 3.35f, 0.0f },
                                               { 1.5f, 1.3f, 0.95f },
                                               LightAnimation::None, 1.0f);
        setAttenuation(lights.pointLights[2], 0.14f, 0.07f);   // range 32

        // 3: the crooked lamp in the back-left corner. Scene1 flickers it while
        // it is being interacted with.
        lights.pointLights[3] = makePointLight({ -5.7f, 1.95f, -5.7f },
                                               { 0.30f, 0.60f, 0.18f },
                                               LightAnimation::None, 1.0f);
        setAttenuation(lights.pointLights[3], 0.35f, 0.44f);   // range 13

        setupFlashlight(lights.spotLight, { 0.9f, 0.85f, 0.7f }, 12.5f, 17.5f);
    }

    // Basement: a swinging bulb, a cold spot light over the rocking chair, the
    // furnace embers, a sickly corner and a failing lamp by the door.
    void setupBasement(LightManager& lights)
    {
        // A faint fill so the corners stay readable.
        lights.dirLight.direction = glm::vec3(0.3f, -1.0f, -0.4f);
        lights.dirLight.ambient   = glm::vec3(0.17f, 0.16f, 0.17f);
        lights.dirLight.diffuse   = glm::vec3(0.10f, 0.10f, 0.13f);
        lights.dirLight.specular  = glm::vec3(0.05f, 0.05f, 0.07f);

        // 0: the bare bulb, swinging.
        lights.pointLights[0] = makePointLight({ 0.0f, 2.45f, 1.2f },
                                               { 1.7f, 1.4f, 0.9f },
                                               LightAnimation::Swing, 1.0f);
        setAttenuation(lights.pointLights[0], 0.14f, 0.07f);   // range 32

        // 1: embers in the furnace; Scene2 boosts it while it burns.
        lights.pointLights[1] = makePointLight({ 0.8f, 0.7f, -4.5f },
                                               { 0.55f, 0.20f, 0.05f },
                                               LightAnimation::Flicker, 1.0f);
        setAttenuation(lights.pointLights[1], 0.35f, 0.44f);   // range 13

        // 2: a green glow low in the front-left corner.
        lights.pointLights[2] = makePointLight({ -5.2f, 0.5f, 4.8f },
                                               { 0.20f, 0.60f, 0.18f },
                                               LightAnimation::Pulse, 0.7f);
        setAttenuation(lights.pointLights[2], 0.35f, 0.44f);   // range 13

        // 3: a failing lamp above the door.
        lights.pointLights[3] = makePointLight({ 5.3f, 3.0f, 2.5f },
                                               { 0.40f, 0.48f, 0.70f },
                                               LightAnimation::Flicker, 1.6f);
        setAttenuation(lights.pointLights[3], 0.35f, 0.44f);   // range 13

        // Spot light straight down on the chair.
        lights.ceilingSpot.position           = glm::vec3(0.0f, 3.2f, -1.0f);
        lights.ceilingSpot.direction          = glm::vec3(0.0f, -1.0f, 0.0f);
        lights.ceilingSpot.ambient            = glm::vec3(0.0f);
        lights.ceilingSpot.diffuse            = glm::vec3(1.3f, 1.4f, 1.6f);
        lights.ceilingSpot.specular           = glm::vec3(0.8f);
        lights.ceilingSpot.cutOffDegrees      = 20.0f;
        lights.ceilingSpot.outerCutOffDegrees = 30.0f;

        setupFlashlight(lights.spotLight, { 0.75f, 0.70f, 0.60f }, 15.0f, 21.0f);
    }
}

void SceneLights::setupLights(int sceneId, LightManager& lights)
{
    lights.init();

    switch (sceneId) {
    case 0:
        setupLivingRoom(lights);
        break;
    case 1:
    default:
        setupBasement(lights);
        break;
    }
}
