// Owner: Member 3
//
// The uniform pushing below follows reference/lab5/6_multiple_lights.cpp,
// which sets one uniform per struct field. Light animation is left as a stub.

#include "lighting/LightManager.h"
#include "core/Shader.h"

#include <glm/gtc/matrix_transform.hpp>
#include <string>

void LightManager::init()
{
    pointLights.clear();
    pointLights.resize(MAX_POINT_LIGHTS);
}

void LightManager::update(float deltaTime, float totalTime)
{
    (void)deltaTime; (void)totalTime;

    // TODO Member 3: automatic colour/intensity animation (the lab animates
    // with sin(glfwGetTime()) at a different speed per channel), plus key
    // controls for changing light colour.
}

void LightManager::apply(Shader& shader, const glm::vec3& viewPos) const
{
    shader.setVec3("viewPos", viewPos);
    shader.setFloat("material.shininess", 32.0f);

    shader.setVec3("dirLight.direction", dirLight.direction);
    shader.setVec3("dirLight.ambient",   dirLight.ambient  * globalIntensity);
    shader.setVec3("dirLight.diffuse",   dirLight.diffuse  * globalIntensity);
    shader.setVec3("dirLight.specular",  dirLight.specular * globalIntensity);

    for (int i = 0; i < MAX_POINT_LIGHTS; ++i) {
        // An unfilled slot still has to be sent, or the shader keeps whatever
        // was there last frame.
        PointLight light;
        if (i < (int)pointLights.size())
            light = pointLights[i];
        else
            light.diffuse = light.specular = light.ambient = glm::vec3(0.0f);

        std::string base = "pointLights[" + std::to_string(i) + "].";
        shader.setVec3(base + "position",  light.position);
        shader.setVec3(base + "ambient",   light.ambient  * globalIntensity);
        shader.setVec3(base + "diffuse",   light.diffuse  * globalIntensity);
        shader.setVec3(base + "specular",  light.specular * globalIntensity);
        shader.setFloat(base + "constant",  light.constant);
        shader.setFloat(base + "linear",    light.linear);
        shader.setFloat(base + "quadratic", light.quadratic);
    }

    float spot = spotLightOn ? globalIntensity : 0.0f;
    shader.setVec3("spotLight.position",   spotLight.position);
    shader.setVec3("spotLight.direction",  spotLight.direction);
    shader.setVec3("spotLight.ambient",    spotLight.ambient);
    shader.setVec3("spotLight.diffuse",    spotLight.diffuse  * spot);
    shader.setVec3("spotLight.specular",   spotLight.specular * spot);
    shader.setFloat("spotLight.constant",  spotLight.constant);
    shader.setFloat("spotLight.linear",    spotLight.linear);
    shader.setFloat("spotLight.quadratic", spotLight.quadratic);
    shader.setFloat("spotLight.cutOff",      glm::cos(glm::radians(spotLight.cutOffDegrees)));
    shader.setFloat("spotLight.outerCutOff", glm::cos(glm::radians(spotLight.outerCutOffDegrees)));
}
