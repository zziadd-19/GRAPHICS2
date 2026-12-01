#ifndef SCENE_LIGHTS_H
#define SCENE_LIGHTS_H

class LightManager;

// Owner: Member 3
//
// Per-scene light placement. This lives in Member 3's folder on purpose: the
// scene files (Member 1 and Member 4) never contain light code, so lighting
// stays one person's job and there is nothing to merge.
//
// sceneId is the index SceneManager uses: 0 = Scene 1, 1 = Scene 2.
namespace SceneLights {
    void setupLights(int sceneId, LightManager& lights);
}

#endif
