#ifndef UI_H
#define UI_H

struct GLFWwindow;
class CameraRig;

// Owner: Member 2
//
// The four on-screen view buttons the brief requires (Top, Front, Side,
// Perspective) plus a small HUD. Drawn with Dear ImGui.
//
// Not from the labs: no lab covers on-screen UI, so ImGui is vendored in
// external/imgui. Everything else in the project stays lab-based.
//
// The brief allows the buttons to be pressed by keyboard, so each button also
// has a key: T = Top, F = Front, G = Side, V = Perspective toggle. Keys 1 and 2
// are already taken by scene switching (scenes/SceneManager.cpp). Clicking
// them with the mouse is allowed too.
class UI {
public:
    void init(GLFWwindow* window);
    void shutdown();

    // Draws the buttons and HUD, and applies any button press to the camera.
    void render(CameraRig& camera, const char* sceneName, bool horrorOn);

private:
    bool initialised = false;
};

#endif
