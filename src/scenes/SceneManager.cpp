// Owner: Member 4

#include "scenes/SceneManager.h"
#include "scenes/Scene.h"
#include "scenes/scene1/Scene1.h"
#include "scenes/scene2/Scene2.h"
#include "player/Input.h"

#include <glad/glad.h>
#include <GLFW/glfw3.h>

void SceneManager::init()
{
    scenes.clear();
    scenes.push_back(std::make_shared<Scene1>());   // index 0, Member 1
    scenes.push_back(std::make_shared<Scene2>());   // index 1, Member 4

    activeIndex = 0;
    setActive(activeIndex);
}

void SceneManager::setActive(int index)
{
    if (index < 0 || index >= (int)scenes.size())
        return;

    activeIndex = index;

    // Loaded on first use, so startup does not wait for both rooms.
    if (!scenes[activeIndex]->isLoaded)
        scenes[activeIndex]->load();
}

bool SceneManager::handleSwitchKeys()
{
    // Note for Member 2: keys 1 and 2 switch scenes here, so the view buttons
    // use different keys (see ui/UI.h) to avoid a clash.
    if (Input::wasPressed(GLFW_KEY_1) && activeIndex != 0) {
        setActive(0);
        return true;
    }
    if (Input::wasPressed(GLFW_KEY_2) && activeIndex != 1) {
        setActive(1);
        return true;
    }
    return false;
}

Scene* SceneManager::getActive()
{
    if (scenes.empty())
        return nullptr;
    return scenes[activeIndex].get();
}
