#ifndef LIGHT_MANAGER_H
#define LIGHT_MANAGER_H

#include "lighting/Light.h"

#include <vector>

class Shader;

// Owner: Member 3
//
// Holds every light in the active scene and pushes them into the shader once
// per frame. Uniform names are fixed by shaders/lit.frag and must not change
// without telling the team, because the scenes rely on the lights being set
// for them:
//
//   dirLight.direction / .ambient / .diffuse / .specular
//   pointLights[i].position / .ambient / .diffuse / .specular
//                 / .constant / .linear / .quadratic
//   spotLight.position / .direction / .ambient / .diffuse / .specular
//             / .constant / .linear / .quadratic / .cutOff / .outerCutOff
//   viewPos
//   material.diffuse (texture unit 0), material.specular (unit 1), material.shininess
//
// NR_POINT_LIGHTS in the shader must match MAX_POINT_LIGHTS here.
//
// Light keys (held keys are time-based, like the movement keys):
//   L        flashlight on / off
//   C        next lamp colour (natural, cold blue, sickly green, blood red)
//   - / =    dim / brighten every light
class LightManager {
public:
    static const int MAX_POINT_LIGHTS = 4;

    // Resets every light to "off" so one room's setup never leaks into the
    // next. The key settings (colour, brightness, flashlight) are kept, so
    // they survive a scene switch.
    void init();

    // Light animation: the brief says lights change colour or intensity, by
    // key or automatically. Both live here, not in the scene files.
    void update(float deltaTime, float totalTime);

    // Sends every light to the shader. Called by Application each frame,
    // before the scene draws anything.
    void apply(Shader& shader, const glm::vec3& viewPos) const;

    // The flashlight is held by the viewer: lab 5 chapter 5_3 sets the spot
    // light to camera.Position / camera.Front every frame. Called each frame by
    // HorrorEffect::update, the one Member 3 hook that is handed the camera.
    void attachSpotLight(const glm::vec3& position, const glm::vec3& direction);

    DirLight                dirLight;
    std::vector<PointLight> pointLights;
    SpotLight               spotLight;     // the flashlight
    SpotLight               ceilingSpot;   // fixed in the room, off unless set up

    // The horror effect dims and flickers everything through this multiplier
    // instead of editing each light, so the two systems stay independent.
    float     globalIntensity = 1.0f;
    glm::vec3 globalTint{ 1.0f, 1.0f, 1.0f };   // horror pulls this towards red

    bool spotLightOn = true;

    // Set from the keyboard (see the key list above).
    float userIntensity = 1.0f;   // 0 = black, 1 = as set up, 2 = double
    int   colorPreset   = 0;      // index into the preset table in LightManager.cpp

    const char* getColorPresetName() const;

private:
    // This frame's animation result, one entry per point light. Kept apart from
    // the lights' own values so animating never changes the setup.
    std::vector<float>     animScale;
    std::vector<glm::vec3> animColor;
    std::vector<glm::vec3> animOffset;
    float                  moonScale = 1.0f;
};

#endif
