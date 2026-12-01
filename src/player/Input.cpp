// Owner: Member 2

#include "player/Input.h"

#include <glad/glad.h>
#include <GLFW/glfw3.h>

namespace {
    bool keysDown[GLFW_KEY_LAST + 1]    = {};
    bool keysPressed[GLFW_KEY_LAST + 1] = {};

    bool validKey(int key) { return key >= 0 && key <= GLFW_KEY_LAST; }
}

void Input::init(GLFWwindow* window)
{
    glfwSetKeyCallback(window, Input::keyCallback);
}

void Input::keyCallback(GLFWwindow* window, int key, int scancode, int action, int mods)
{
    (void)window; (void)scancode; (void)mods;
    if (!validKey(key))
        return;

    if (action == GLFW_PRESS) {
        keysDown[key]    = true;
        keysPressed[key] = true;
    }
    else if (action == GLFW_RELEASE) {
        keysDown[key] = false;
    }
    // GLFW_REPEAT is ignored: the key is already marked down.
}

bool Input::isKeyDown(int key)  { return validKey(key) && keysDown[key]; }
bool Input::wasPressed(int key) { return validKey(key) && keysPressed[key]; }

void Input::endFrame()
{
    for (int key = 0; key <= GLFW_KEY_LAST; ++key)
        keysPressed[key] = false;
}
