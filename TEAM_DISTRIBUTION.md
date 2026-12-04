# Work split (no shared files)

The rule is that each person owns whole folders and nobody edits another person's files. The setup created a frozen skeleton of headers and stubs first. That way everyone codes against stable interfaces from day one.

| Member | Owns | Work |
|---|---|---|
| 1: Engine and Scene 1 | `src/core/`, `src/scenes/scene1/`, `assets/scene1/` | Window and main loop, Shader/Texture/Mesh/Model loaders (Assimp, stb_image), Transform, ground. Scene 1: 8+ models, its 4 interactions, and its boundaries. |
| 2: Camera, Player, Input, UI, Audio | `src/camera/`, `src/player/`, `src/ui/`, `src/audio/`, `assets/player/`, `assets/audio/` | First/third-person camera, time-based movement, player model, boundary collision, 4 view buttons and HUD, sound effects. |
| 3: Lighting and Horror | `src/lighting/`, `src/horror/`, `shaders/` | Phong shaders with directional, point and spot lights, light animation and key controls, per-scene light setup, horror system (shake, flicker, slow object animation). |
| 4: Interactions, Scene Manager, Scene 2 | `src/interaction/`, `src/scenes/scene2/`, `src/scenes/SceneManager.*`, `assets/scene2/` | Interaction framework (range/angle check, camera fly-to and return, animation types, reset), scene switching, Scene 2 with 8+ models and its 4 interactions. |

Members 1 and 4 split their load between code and scene content. Members 2 and 3 carry more code and no scenes, so the load is roughly even.

## Frozen files

These three are written already and are not owned by any one member. Changing them affects everybody, so they need team agreement first.

| File | What it does |
|---|---|
| `src/main.cpp` | Creates `Application` and runs it. Four lines. |
| `src/app/Application.*` | Owns the window and the main loop, and calls every module's init/update/render in a fixed order. The order is documented at the top of `Application.cpp`. |
| `src/scenes/Scene.h` | The abstract `Scene` class plus `SceneObject` and `SceneBounds`. Every scene fills these in; the camera, interaction, horror and lighting systems all read them. |

You should not need to touch any of them:

- **Adding your scene** needs no change: `Scene1` and `Scene2` are already registered in `SceneManager::init()`.
- **Adding interactables** needs no change: a scene declares them as data in its own `interactables` vector and `InteractionSystem` picks them up.
- **Per-scene lights** live in `src/lighting/SceneLights.cpp` (Member 3), not in the scene files, so lighting never collides with scene work.
- **The horror effect** reaches objects through `Scene::objects`, so scene files never mention it.

## Agreed interfaces

Things more than one member depends on. Do not rename these without telling the team.

**Light uniforms** (`shaders/lit.frag` and `src/lighting/LightManager.cpp`) follow `reference/lab5/6_multiple_lights.cpp`:

```
dirLight.direction / .ambient / .diffuse / .specular
pointLights[i].position / .ambient / .diffuse / .specular / .constant / .linear / .quadratic
spotLight.position / .direction / .ambient / .diffuse / .specular
          / .constant / .linear / .quadratic / .cutOff / .outerCutOff
viewPos
material.diffuse (unit 0), material.specular (unit 1), material.shininess
objectTint      (1,1,1 leaves the texture alone; used for colour-change animation)
model / view / projection
```

`NR_POINT_LIGHTS` in the shader must stay equal to `LightManager::MAX_POINT_LIGHTS` (currently 4).

**Keys claimed so far.** Check here before taking a new one.

| Key | Action | Owner |
|---|---|---|
| W / A / S / D | Move | Member 2 |
| Arrow keys | Turn the view | Member 2 |
| E | Interact | Member 4 |
| 1 / 2 | Switch to Scene 1 / Scene 2 | Member 4 |
| T / F / G | Top / Front / Side view | Member 2 |
| V | Toggle first/third person | Member 2 |
| H | Toggle the horror effect | Member 3 |
| L | Flashlight on / off | Member 3 |
| C | Next lamp colour (natural, cold blue, sickly green, blood red) | Member 3 |
| - / = | Dim / brighten every light (hold; keypad - / + work too) | Member 3 |
| Esc | Quit | frozen (`Application`) |

**Audio names** already called from other members' code: `footstep`, `interact`, `boundary`, `view`, `scene_switch`, `horror`, `music`. `AudioManager::play()` is a safe no-op until Member 2 implements it.

## Assets

Each member puts model and texture files in their own `assets/` subfolder. Models must not be repeated between scenes or inside one scene, so Members 1 and 4 should agree on a list before downloading anything.

Load paths use the `ASSET_DIR` macro, so the exe finds files from any working directory:

```cpp
Model chair(ASSET_DIR "scene1/chair.obj");
```
