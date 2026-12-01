// Owner: Member 3
//
// STUB. Gives each scene a plain default set so something is visible from the
// first run; the real per-room lighting is Member 3's work.

#include "lighting/SceneLights.h"
#include "lighting/LightManager.h"

void SceneLights::setupLights(int sceneId, LightManager& lights)
{
    lights.init();

    // TODO Member 3: a different mood per room. The living room reads as
    // moonlight through a window; the basement is darker with one hanging bulb
    // and the player's flashlight doing most of the work.
    switch (sceneId) {
    case 0:
        lights.pointLights[0].position = { 0.0f, 3.0f,  0.0f };
        lights.pointLights[1].position = { 4.0f, 3.0f, -4.0f };
        break;
    case 1:
    default:
        lights.dirLight.diffuse = { 0.1f, 0.1f, 0.12f };   // almost no daylight
        lights.pointLights[0].position = { 0.0f, 2.5f, 0.0f };
        break;
    }
}
