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

    // Not from the labs: ImGui widgets (see UI.h). The keys T/F/G/V are handled
    // in CameraRig::update, so a button and its key do the same thing.
    ImGui::SetNextWindowPos(ImVec2(10.0f, 10.0f), ImGuiCond_Always);
    ImGui::SetNextWindowBgAlpha(0.6f);
    ImGui::Begin("View", nullptr,
                 ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize |
                 ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_AlwaysAutoResize);

    // The button for the view that is active right now is drawn highlighted.
    auto viewButton = [&](const char* label, bool active) {
        if (active)
            ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.55f, 0.15f, 0.15f, 1.0f));
        bool clicked = ImGui::Button(label, ImVec2(130.0f, 0.0f));
        if (active)
            ImGui::PopStyleColor();
        return clicked;
    };

    ViewMode mode = camera.getMode();
    if (viewButton("Top (T)",         mode == ViewMode::Top))   camera.setMode(ViewMode::Top);
    if (viewButton("Front (F)",       mode == ViewMode::Front)) camera.setMode(ViewMode::Front);
    if (viewButton("Side (G)",        mode == ViewMode::Side))  camera.setMode(ViewMode::Side);
    if (viewButton("Perspective (V)", camera.isPerspectiveMode())) camera.togglePerspective();

    ImGui::Separator();
    ImGui::Text("Scene: %s", sceneName);
    ImGui::Text("Horror: %s (H)", horrorOn ? "ON" : "off");
    ImGui::Text("View: %s", mode == ViewMode::FirstPerson ? "First person" :
                            mode == ViewMode::ThirdPerson ? "Third person" :
                            mode == ViewMode::Top         ? "Top" :
                            mode == ViewMode::Front       ? "Front" : "Side");
    ImGui::End();

    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}
