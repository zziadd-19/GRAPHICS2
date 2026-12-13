#ifndef LIGHT_H
#define LIGHT_H

#include <glm/glm.hpp>

// Owner: Member 3
//
// The three light types from reference/lab5 chapter 5 (Light casters) and
// chapter 6 (Multiple lights). The brief requires at least one of each.
//
// The field names match the GLSL structs in shaders/lit.frag on purpose, so
// LightManager can push them with one setVec3 per field, exactly as
// reference/lab5/6_multiple_lights.cpp does.

// How a point light changes on its own over time. The brief asks for light
// colour or intensity to change "by key or automatically"; this is the
// automatic half (the key half is in LightManager::update).
//
// Every type is a sin() of the running time, the trick the lab 5 "materials"
// chapter uses to change the light colour (sin(glfwGetTime() * k) with a
// different k per channel).
enum class LightAnimation {
    None,
    Flicker,     // fire or a failing bulb: brightness jitters quickly
    Pulse,       // slow breathing brightness
    Swing,       // a bulb hanging on a cord: the position swings on an arc
    ColorCycle   // the colour drifts, one sin() per channel as in the lab
};

struct DirLight {
    glm::vec3 direction{ -0.2f, -1.0f, -0.3f };
    glm::vec3 ambient{ 0.05f, 0.05f, 0.05f };
    glm::vec3 diffuse{ 0.4f, 0.4f, 0.4f };
    glm::vec3 specular{ 0.5f, 0.5f, 0.5f };
};

struct PointLight {
    glm::vec3 position{ 0.0f, 2.0f, 0.0f };
    glm::vec3 ambient{ 0.05f, 0.05f, 0.05f };
    glm::vec3 diffuse{ 0.8f, 0.8f, 0.8f };
    glm::vec3 specular{ 1.0f, 1.0f, 1.0f };

    // Attenuation, from the lab 5 table. These are the range-50 row.
    float constant  = 1.0f;
    float linear    = 0.09f;
    float quadratic = 0.032f;

    // Automatic animation. The values above stay as they were set up;
    // LightManager works out this frame's brightness, colour and position
    // offset from them, so a light never drifts away from its setup.
    LightAnimation animation      = LightAnimation::None;
    float          animationSpeed = 1.0f;   // 1 = the default pace of that type
};

struct SpotLight {
    glm::vec3 position{ 0.0f, 2.0f, 0.0f };
    glm::vec3 direction{ 0.0f, -1.0f, 0.0f };
    glm::vec3 ambient{ 0.0f, 0.0f, 0.0f };
    glm::vec3 diffuse{ 1.0f, 1.0f, 1.0f };
    glm::vec3 specular{ 1.0f, 1.0f, 1.0f };

    float constant  = 1.0f;
    float linear    = 0.09f;
    float quadratic = 0.032f;

    // Stored as degrees here and converted with cos(radians(x)) when sent to
    // the shader, which is what the lab does.
    float cutOffDegrees      = 12.5f;
    float outerCutOffDegrees = 17.5f;
};

#endif
