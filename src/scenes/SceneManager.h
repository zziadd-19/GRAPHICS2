#ifndef SCENE_MANAGER_H
#define SCENE_MANAGER_H

#include <memory>
#include <vector>

class Scene;

// Owner: Member 4
//
// Holds both scenes and decides which one is active. The brief requires
// switching "at any time while the project is running", "in any order" and
// "without restarting the application", so both scenes stay alive and a scene
// is loaded the first time it is shown.
//
// Scene 1 and Scene 2 are both registered in init(), so neither Member 1 nor
// Member 4 edits this file to add their scene; they only fill in their own
// Scene class.
class SceneManager {
public:
    void init();

    // Keys 1 and 2 pick a scene. Returns true if the scene actually changed,
    // so Application can re-run the light setup and respawn the player.
    bool handleSwitchKeys();

    void setActive(int index);
    int  getActiveIndex() const { return activeIndex; }

    Scene* getActive();

private:
    std::vector<std::shared_ptr<Scene>> scenes;
    int activeIndex = 0;
};

#endif
