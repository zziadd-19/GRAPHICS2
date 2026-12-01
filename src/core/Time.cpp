// Owner: Member 1

#include "core/Time.h"

#include <glad/glad.h>
#include <GLFW/glfw3.h>

namespace {
    float startTime = 0.0f;
    float lastFrame = 0.0f;
    float deltaTime = 0.0f;
    float totalTime = 0.0f;

    // A long stall (dragging the window, alt-tabbing) would otherwise produce
    // one huge deltaTime and teleport everything across the room in a frame.
    const float MAX_DELTA_TIME = 0.1f;
}

void Time::start()
{
    startTime = (float)glfwGetTime();
    lastFrame = startTime;
    deltaTime = 0.0f;
    totalTime = 0.0f;
}

void Time::tick()
{
    float currentFrame = (float)glfwGetTime();
    deltaTime = currentFrame - lastFrame;
    lastFrame = currentFrame;
    totalTime = currentFrame - startTime;

    if (deltaTime > MAX_DELTA_TIME)
        deltaTime = MAX_DELTA_TIME;
}

float Time::getDeltaTime() { return deltaTime; }
float Time::getTotalTime() { return totalTime; }
