#ifndef INPUT_H
#define INPUT_H

struct GLFWwindow;

// Owner: Member 2
//
// Keyboard state for the whole program. The lab pattern is a key callback plus
// polling (reference/lab3/main3.cpp, reference/lab5/6_multiple_lights.cpp);
// this wraps both so the rest of the code never touches GLFW directly.
//
// isKeyDown  = held, true every frame the key is down (movement)
// wasPressed = true only on the frame the key goes down (toggles: E, V, H, 1, 2)
class Input {
public:
    static void init(GLFWwindow* window);

    static bool isKeyDown(int key);
    static bool wasPressed(int key);

    // Called once per frame by Application, after everything has read input,
    // so the one-frame flags last exactly one frame.
    static void endFrame();

    // Registered on the window by Input::init.
    static void keyCallback(GLFWwindow* window, int key, int scancode, int action, int mods);
};

#endif
