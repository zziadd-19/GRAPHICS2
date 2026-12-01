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
class LightManager {
public:
    static const int MAX_POINT_LIGHTS = 4;

    void init();

    // Light animation: the brief says lights change colour or intensity, by
    // key or automatically. Both live here, not in the scene files.
    void update(float deltaTime, float totalTime);

    // Sends every light to the shader. Called by Application each frame,
    // before the scene draws anything.
    void apply(Shader& shader, const glm::vec3& viewPos) const;

    DirLight                dirLight;
    std::vector<PointLight> pointLights;
    SpotLight               spotLight;

    // The horror effect dims and flickers everything through this multiplier
    // instead of editing each light, so the two systems stay independent.
    float globalIntensity = 1.0f;

    bool spotLightOn = true;
};

#endif
