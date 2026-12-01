// Owner: Member 2
//
// STUB. Starts and stops ImGui so the frame hooks are real; the buttons and
// HUD contents are Member 2's work.

#include "ui/UI.h"
#include "camera/CameraRig.h"

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"

void UI::init(GLFWwindow* window)
{
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui::StyleColorsDark();
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    // 330 core matches the #version line the shaders use.
    ImGui_ImplOpenGL3_Init("#version 330 core");
    initialised = true;
}

void UI::shutdown()
{
    if (!initialised)
        return;
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    initialised = false;
}

void UI::render(CameraRig& camera, const char* sceneName, bool horrorOn)
{
    if (!initialised)
        return;

    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();

    (void)camera; (void)sceneName; (void)horrorOn;
    // TODO Member 2: the four view buttons (Top, Front, Side, Perspective),
    // each calling camera.setMode(...) / camera.togglePerspective(), plus a HUD
    // line showing the scene name and whether the horror effect is on.

    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}
