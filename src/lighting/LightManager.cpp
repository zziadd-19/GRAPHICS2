// Owner: Member 3
//
// Patterns:
//   - apply(): reference/lab5/6_multiple_lights.cpp, one uniform per struct field.
//   - automatic animation: the lab 5 "materials" chapter, which changes the
//     light colour with sin(glfwGetTime() * k), a different k per channel.
//   - keys: reference/lab3/main3.cpp, polling the keyboard once per frame
//     (through Member 2's Input), with held keys scaled by deltaTime.
//   - flashlight: reference/lab5 5_3, spot light at camera.Position along
//     camera.Front.

#include "lighting/LightManager.h"
#include "core/Shader.h"
#include "player/Input.h"

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <glm/gtc/matrix_transform.hpp>

#include <algorithm>
#include <cmath>
#include <iostream>
#include <string>

namespace {
    // Lamp colours the C key steps through. They multiply the point lights and
    // the flashlight; the moonlight keeps its own colour.
    struct ColorPreset {
        const char* name;
        glm::vec3   color;
    };
    const ColorPreset COLOR_PRESETS[] = {
        { "natural",      { 1.00f, 1.00f, 1.00f } },
        { "cold blue",    { 0.55f, 0.70f, 1.25f } },
        { "sickly green", { 0.60f, 1.20f, 0.55f } },
        { "blood red",    { 1.40f, 0.35f, 0.30f } },
    };
    const int COLOR_PRESET_COUNT = (int)(sizeof(COLOR_PRESETS) / sizeof(COLOR_PRESETS[0]));

    const float BRIGHTNESS_SPEED = 0.75f;   // per second while - or = is held
    const float MAX_USER_INTENSITY = 2.0f;

    const float SWING_CORD_LENGTH   = 0.8f;   // world units from the hook to the bulb
    const float SWING_ANGLE_DEGREES = 25.0f;  // furthest the bulb swings either way

    // Not from the labs: lab 5 always ships a specular map, but most imported
    // models only have a diffuse texture, so texture unit 1 gets a plain grey
    // 1x1 stand-in (0.5, the material.specular value of lab 5 chapter 4.1).
    // Built like the lab's loadTexture, from one pixel instead of a file.
    unsigned int defaultSpecularTexture()
    {
        static unsigned int id = 0;
        if (id == 0) {
            unsigned char grey[3] = { 128, 128, 128 };
            glGenTextures(1, &id);
            glBindTexture(GL_TEXTURE_2D, id);
            glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, 1, 1, 0, GL_RGB, GL_UNSIGNED_BYTE, grey);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
        }
        return id;
    }
}

void LightManager::init()
{
    dirLight  = DirLight();
    spotLight = SpotLight();
    ceilingSpot = SpotLight();
    ceilingSpot.diffuse = ceilingSpot.specular = glm::vec3(0.0f);

    // Every slot starts black, so a room that uses fewer than MAX_POINT_LIGHTS
    // lights does not get stray white ones from the defaults.
    PointLight off;
    off.ambient = off.diffuse = off.specular = glm::vec3(0.0f);
    pointLights.assign(MAX_POINT_LIGHTS, off);

    animScale.assign(MAX_POINT_LIGHTS, 1.0f);
    animColor.assign(MAX_POINT_LIGHTS, glm::vec3(1.0f));
    animOffset.assign(MAX_POINT_LIGHTS, glm::vec3(0.0f));
    moonScale = 1.0f;
}

const char* LightManager::getColorPresetName() const
{
    return COLOR_PRESETS[colorPreset % COLOR_PRESET_COUNT].name;
}

void LightManager::update(float deltaTime, float totalTime)
{
    // ---- Keys --------------------------------------------------------------
    if (Input::wasPressed(GLFW_KEY_L)) {
        spotLightOn = !spotLightOn;
        std::cout << "Flashlight " << (spotLightOn ? "on" : "off") << std::endl;
    }
    if (Input::wasPressed(GLFW_KEY_C)) {
        colorPreset = (colorPreset + 1) % COLOR_PRESET_COUNT;
        std::cout << "Lamp colour: " << getColorPresetName() << std::endl;
    }

    // Held, and multiplied by deltaTime, so it changes at the same speed at
    // any frame rate.
    if (Input::isKeyDown(GLFW_KEY_EQUAL) || Input::isKeyDown(GLFW_KEY_KP_ADD))
        userIntensity += BRIGHTNESS_SPEED * deltaTime;
    if (Input::isKeyDown(GLFW_KEY_MINUS) || Input::isKeyDown(GLFW_KEY_KP_SUBTRACT))
        userIntensity -= BRIGHTNESS_SPEED * deltaTime;
    userIntensity = std::clamp(userIntensity, 0.0f, MAX_USER_INTENSITY);

    // ---- Automatic animation -----------------------------------------------
    float t = totalTime;

    animScale.resize(pointLights.size(), 1.0f);
    animColor.resize(pointLights.size(), glm::vec3(1.0f));
    animOffset.resize(pointLights.size(), glm::vec3(0.0f));

    for (size_t i = 0; i < pointLights.size(); ++i) {
        const PointLight& light = pointLights[i];
        float s     = light.animationSpeed;
        float phase = 1.3f * (float)i;   // two lights of the same type are not in step

        float     scale  = 1.0f;
        glm::vec3 color(1.0f);
        glm::vec3 offset(0.0f);

        switch (light.animation) {
        case LightAnimation::Flicker:
            // Two fast waves at unrelated speeds, so the pattern never looks
            // like it repeats. Stays between 0.6 and 1.0.
            scale = 0.8f + 0.12f * std::sin(t * s * 9.0f + phase)
                         + 0.08f * std::sin(t * s * 23.0f + 2.0f * phase);
            break;

        case LightAnimation::Pulse:
            // Slow breathing between 0.4 and 1.0.
            scale = 0.7f + 0.3f * std::sin(t * s * 1.5f + phase);
            break;

        case LightAnimation::Swing: {
            // A pendulum hanging from `position`: the bulb moves along an arc
            // and rises a little at both ends of the swing.
            float angle = glm::radians(SWING_ANGLE_DEGREES) * std::sin(t * s * 1.6f + phase);
            offset = glm::vec3(SWING_CORD_LENGTH * std::sin(angle),
                               SWING_CORD_LENGTH * (1.0f - std::cos(angle)),
                               0.0f);
            break;
        }

        case LightAnimation::ColorCycle:
            // The lab's speeds (2.0, 0.7, 1.3), moved from -1..1 into 0.1..1 so
            // the light never goes negative and takes light away.
            color = glm::vec3(0.55f) + 0.45f * glm::vec3(std::sin(t * s * 2.0f + phase),
                                                         std::sin(t * s * 0.7f + phase),
                                                         std::sin(t * s * 1.3f + phase));
            break;

        case LightAnimation::None:
        default:
            break;
        }

        animScale[i]  = scale;
        animColor[i]  = color;
        animOffset[i] = offset;
    }

    // Clouds drifting past the moon: a very slow change between 0.6 and 1.0.
    moonScale = 0.8f + 0.2f * std::sin(t * 0.25f);
}

void LightManager::attachSpotLight(const glm::vec3& position, const glm::vec3& direction)
{
    spotLight.position  = position;
    spotLight.direction = direction;
}

void LightManager::apply(Shader& shader, const glm::vec3& viewPos) const
{
    shader.setVec3("viewPos", viewPos);

    // Texture units, as in reference/lab5/6_multiple_lights.cpp.
    shader.setInt("material.diffuse", 0);
    shader.setInt("material.specular", 1);
    shader.setFloat("material.shininess", 32.0f);

    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, defaultSpecularTexture());
    glActiveTexture(GL_TEXTURE0);

    float     brightness = globalIntensity * userIntensity;
    glm::vec3 lampColor  = COLOR_PRESETS[colorPreset % COLOR_PRESET_COUNT].color;

    // Moonlight: horror tint and brightness apply, the lamp colour does not.
    glm::vec3 moon = globalTint * (brightness * moonScale);
    shader.setVec3("dirLight.direction", dirLight.direction);
    shader.setVec3("dirLight.ambient",   dirLight.ambient  * moon);
    shader.setVec3("dirLight.diffuse",   dirLight.diffuse  * moon);
    shader.setVec3("dirLight.specular",  dirLight.specular * moon);

    for (int i = 0; i < MAX_POINT_LIGHTS; ++i) {
        // An unfilled slot still has to be sent, or the shader keeps whatever
        // was there last frame.
        PointLight light;
        glm::vec3  factor(0.0f);
        glm::vec3  offset(0.0f);
        if (i < (int)pointLights.size()) {
            light = pointLights[i];
            float     scale = (i < (int)animScale.size())  ? animScale[i]  : 1.0f;
            glm::vec3 color = (i < (int)animColor.size())  ? animColor[i]  : glm::vec3(1.0f);
            offset          = (i < (int)animOffset.size()) ? animOffset[i] : glm::vec3(0.0f);
            factor = color * lampColor * globalTint * (brightness * scale);
        }

        std::string base = "pointLights[" + std::to_string(i) + "].";
        shader.setVec3(base + "position",  light.position + offset);
        shader.setVec3(base + "ambient",   light.ambient  * factor);
        shader.setVec3(base + "diffuse",   light.diffuse  * factor);
        shader.setVec3(base + "specular",  light.specular * factor);
        shader.setFloat(base + "constant",  light.constant);
        shader.setFloat(base + "linear",    light.linear);
        shader.setFloat(base + "quadratic", light.quadratic);
    }

    glm::vec3 spot = spotLightOn ? lampColor * globalTint * brightness : glm::vec3(0.0f);
    shader.setVec3("spotLight.position",   spotLight.position);
    shader.setVec3("spotLight.direction",  spotLight.direction);
    shader.setVec3("spotLight.ambient",    spotLight.ambient  * spot);
    shader.setVec3("spotLight.diffuse",    spotLight.diffuse  * spot);
    shader.setVec3("spotLight.specular",   spotLight.specular * spot);
    shader.setFloat("spotLight.constant",  spotLight.constant);
    shader.setFloat("spotLight.linear",    spotLight.linear);
    shader.setFloat("spotLight.quadratic", spotLight.quadratic);
    shader.setFloat("spotLight.cutOff",      glm::cos(glm::radians(spotLight.cutOffDegrees)));
    shader.setFloat("spotLight.outerCutOff", glm::cos(glm::radians(spotLight.outerCutOffDegrees)));

    // The room's fixed spot light (lab 5 5_3, with a set position and direction).
    glm::vec3 fixedColor = globalTint * brightness;
    shader.setVec3("ceilingSpot.position",   ceilingSpot.position);
    shader.setVec3("ceilingSpot.direction",  ceilingSpot.direction);
    shader.setVec3("ceilingSpot.ambient",    ceilingSpot.ambient  * fixedColor);
    shader.setVec3("ceilingSpot.diffuse",    ceilingSpot.diffuse  * fixedColor);
    shader.setVec3("ceilingSpot.specular",   ceilingSpot.specular * fixedColor);
    shader.setFloat("ceilingSpot.constant",  ceilingSpot.constant);
    shader.setFloat("ceilingSpot.linear",    ceilingSpot.linear);
    shader.setFloat("ceilingSpot.quadratic", ceilingSpot.quadratic);
    shader.setFloat("ceilingSpot.cutOff",      glm::cos(glm::radians(ceilingSpot.cutOffDegrees)));
    shader.setFloat("ceilingSpot.outerCutOff", glm::cos(glm::radians(ceilingSpot.outerCutOffDegrees)));
}
