#ifndef APPLICATION_H
#define APPLICATION_H

#include "camera/CameraRig.h"
#include "core/Shader.h"
#include "horror/HorrorEffect.h"
#include "interaction/InteractionSystem.h"
#include "lighting/LightManager.h"
#include "player/Player.h"
#include "scenes/SceneManager.h"
#include "ui/UI.h"

#include <memory>

struct GLFWwindow;

// ===========================================================================
// FROZEN FILE. It owns the window, the main loop and the order every module is
// called in. Changing it affects all four members, so it needs team agreement.
// You should not have to touch it: your scene is already registered and every
// hook below already calls into your folder.
// ===========================================================================
class Application {
public:
    int run();

private:
    bool init();
    void update(float deltaTime);
    void render();
    void shutdown();

    GLFWwindow* window = nullptr;

    std::unique_ptr<Shader> litShader;   // shaders/lit.vert + lit.frag

    SceneManager      scenes;        // Member 4
    Player            player;        // Member 2
    CameraRig         camera;        // Member 2
    UI                ui;            // Member 2
    LightManager      lights;        // Member 3
    HorrorEffect      horror;        // Member 3
    InteractionSystem interactions;  // Member 4
};

#endif
