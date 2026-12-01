// ===========================================================================
// FROZEN FILE. See Application.h.
//
// CALL ORDER, one frame. Everyone's code runs at a fixed point, so two members
// never need to edit the same place to get their feature running.
//
//   init()
//     1  GLFW window + OpenGL 4.3 core context      (reference/lab5)
//     2  glad loads the GL functions
//     3  depth test on
//     4  Input callbacks, ImGui, audio
//     5  shaders/lit.vert + lit.frag compiled
//     6  SceneManager registers Scene1 and Scene2, loads the active one
//     7  per-scene lights (Member 3), player spawn, camera
//
//   update(dt)
//     1  Time::tick                                  Member 1
//     2  scene switch keys (1, 2)                     Member 4
//     3  horror toggle key (H)                        Member 3
//     4  player movement and boundary clamp           Member 2
//     5  camera follows the player                    Member 2
//     6  interactions: range + angle, camera fly-to   Member 4
//     7  light animation                              Member 3
//     8  horror: shake, dim, drifting objects         Member 3
//     9  scene's own ambient update                   Member 1 / Member 4
//    10  Input::endFrame clears one-frame keys        Member 2
//
//   render()
//     1  clear
//     2  shader use, view + projection, all lights
//     3  active scene draws its objects
//     4  player model (third person only)
//     5  ImGui buttons and HUD, drawn last so it sits on top
// ===========================================================================

#include "app/Application.h"

#include "audio/AudioManager.h"
#include "core/Shader.h"
#include "core/Time.h"
#include "lighting/SceneLights.h"
#include "player/Input.h"
#include "scenes/Scene.h"

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <iostream>

namespace {
    const int   WINDOW_WIDTH  = 1280;
    const int   WINDOW_HEIGHT = 720;
    const char* WINDOW_TITLE  = "Haunted House - DMET502 Project 2";
}

int Application::run()
{
    if (!init())
        return -1;

    Time::start();

    while (!glfwWindowShouldClose(window)) {
        Time::tick();
        update(Time::getDeltaTime());
        render();

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    shutdown();
    return 0;
}

bool Application::init()
{
    if (!glfwInit()) {
        std::cerr << "Failed to init GLFW\n";
        return false;
    }

    // 4.3 core, the version the labs ask for.
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    window = glfwCreateWindow(WINDOW_WIDTH, WINDOW_HEIGHT, WINDOW_TITLE, nullptr, nullptr);
    if (!window) {
        std::cerr << "Failed to create window\n";
        glfwTerminate();
        return false;
    }
    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cerr << "Failed to init glad\n";
        glfwTerminate();
        return false;
    }

    // 3D, so near objects must cover far ones.
    glEnable(GL_DEPTH_TEST);

    Input::init(window);
    ui.init(window);
    AudioManager::init();

    litShader = std::make_unique<Shader>(SHADER_DIR "lit.vert", SHADER_DIR "lit.frag");

    scenes.init();
    interactions.init();
    horror.init();

    Scene* active = scenes.getActive();
    SceneLights::setupLights(scenes.getActiveIndex(), lights);

    if (active) {
        player.init(active->spawnPoint);
        camera.init(active->spawnPoint);
        camera.setSceneBounds(active->bounds.min, active->bounds.max);
    }

    return true;
}

void Application::update(float deltaTime)
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);

    // Switching rooms re-runs the light setup and respawns the player, so a
    // scene never has to do either itself.
    if (scenes.handleSwitchKeys()) {
        Scene* next = scenes.getActive();
        SceneLights::setupLights(scenes.getActiveIndex(), lights);
        if (next) {
            player.init(next->spawnPoint);
            camera.setSceneBounds(next->bounds.min, next->bounds.max);
        }
        AudioManager::play("scene_switch");
    }

    if (Input::wasPressed(GLFW_KEY_H)) {
        horror.toggle();
        AudioManager::play("horror");
    }

    Scene* scene = scenes.getActive();

    // The player holds still while the camera is flying to an object.
    player.update(deltaTime, scene ? scene->bounds : SceneBounds{}, interactions.isInteracting());
    if (player.hitBoundaryThisFrame())
        AudioManager::play("boundary");

    camera.update(deltaTime, player.getPosition(), player.getYawDegrees());

    interactions.update(deltaTime, scene, camera,
                        player.getPosition(), player.getForward(),
                        Input::wasPressed(GLFW_KEY_E));

    lights.update(deltaTime, Time::getTotalTime());
    horror.update(deltaTime, Time::getTotalTime(), scene, camera, lights);

    if (scene)
        scene->update(deltaTime);

    // Last, so every system above saw this frame's one-frame key presses.
    Input::endFrame();
}

void Application::render()
{
    int width, height;
    glfwGetFramebufferSize(window, &width, &height);
    glViewport(0, 0, width, height);

    glClearColor(0.02f, 0.02f, 0.04f, 1.0f);   // near-black: it is a horror game
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    float aspect = (height > 0) ? (float)width / (float)height : 1.0f;

    litShader->use();
    litShader->setMat4("view", camera.getViewMatrix());
    litShader->setMat4("projection", camera.getProjectionMatrix(aspect));
    litShader->setVec3("objectTint", glm::vec3(1.0f));
    lights.apply(*litShader, camera.getPosition());

    if (Scene* scene = scenes.getActive())
        scene->render(*litShader);

    player.render(*litShader);

    // Drawn last so the buttons sit on top of the scene.
    Scene* scene = scenes.getActive();
    ui.render(camera, scene ? scene->getName() : "", horror.isOn());
}

void Application::shutdown()
{
    ui.shutdown();
    AudioManager::shutdown();
    glfwTerminate();
}
