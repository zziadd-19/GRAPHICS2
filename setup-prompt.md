You are setting up a brand-new repository for a university OpenGL project: GUC DMET502 Computer Graphics, Project 2 ("3D World Navigation"), team of 4. The repo currently contains only a `.gitignore` (with the line `reference/`) and a `reference/` folder of lab materials. Do the tasks below in order and report back at the end.

# Ground rules for this session

- Do NOT run any git command at all (no init, add, commit, push, clone, checkout, status). I handle git myself.
- Do not edit, move, or delete anything inside `reference/`. It is read-only lab material and stays gitignored.
- All code must be based on the lab materials in `reference/` (lab1 to lab5). Read the relevant reference files before writing code. Where the labs genuinely do not cover something and outside code is needed (for example Dear ImGui), use it, but (1) mark it with a one-line comment `// Not from the labs: <reason>`, and (2) list every such file or section in your final report.

# Lab materials available in reference/

- `lab1/` Lab 1 notes (PDF).
- `lab2/main.cpp` first triangle, VBO/VAO, vertex colours.
- `lab3/` `main3.cpp`, `2vs.cpp`, `Lab3ExtraNotes.cpp`, Lab 3 notes (PDF): keyboard and mouse callbacks, transforms, multiple VAOs.
- `lab4/` `camera.h`, `Lab4Camera.cpp`, `main.cpp`, `shader.h` (loads shaders from FILE PATHS), `mesh.h`, `model.h` (Assimp + stb_image model loader), `model.vert`, `model.frag`. This is the basis for our Shader, Mesh, Model and Camera.
- `lab5/` lighting template: `1_colors.cpp` ... `6_multiple_lights.cpp`, `camera.h`, `shader.h` (takes INLINE GLSL strings), glad 1 (`include/glad/glad.h`, `include/KHR/khrplatform.h`, `src/glad.c`, generated for OpenGL 4.6 core), `glm/`, and `Lab 5 notes.pdf` (Phong, materials, textures, lighting maps, directional/point/spot lights, multiple lights).
  - Ignore lab5's `Template.sln`, `Template.vcxproj*`, `lib/glfw3.lib` and `External/` (the .lib is an MSVC-only prebuilt binary; we build GLFW from source instead).
- The labs request an OpenGL 4.3 core context. Use 4.3 core.
- Our shaders live as files in `shaders/`, so use lab4's file-path `Shader` style, not lab5's inline-string style.

# Task 1: Vendor every dependency in external/

The whole team must be able to clone, configure and build with ZERO library installs, on both MinGW-w64 GCC 14 + Ninja and MSVC (Visual Studio 2022 Build Tools). Everything goes in `external/` and will be committed to git.

| Folder | Source |
|---|---|
| `external/glad/` | Copy from `reference/lab5/`: `include/glad/`, `include/KHR/`, `src/glad.c` |
| `external/glm/` | Copy from `C:\Users\Ziad\Desktop\GRAPHICS PROJ 1\external\glm` (already proven to build) |
| `external/glfw/` | Copy from `C:\Users\Ziad\Desktop\GRAPHICS PROJ 1\external\glfw-3.5.1`, renamed to just `glfw` |
| `external/stb/stb_image.h` | Download the single header from github.com/nothings/stb (lab4's model.h needs it; it is not in the labs) |
| `external/assimp/` | Download the latest stable release source archive from github.com/assimp/assimp (lab4's model.h uses Assimp) |
| `external/imgui/` | Download the latest Dear ImGui release from github.com/ocornut/imgui: core files plus backends `imgui_impl_glfw.*` and `imgui_impl_opengl3.*` (NOT from the labs, report it) |

Download with curl or PowerShell `Invoke-WebRequest`, never git. If any download fails, stop and tell me exactly which archive to fetch manually and where to unpack it.

# Task 2: CMakeLists.txt (compiler-agnostic)

- C++17. Put the executable in `build/bin`.
- GLFW via `add_subdirectory(external/glfw)` with `GLFW_BUILD_DOCS`, `GLFW_BUILD_TESTS`, `GLFW_BUILD_EXAMPLES` set OFF (CACHE BOOL "" FORCE).
- GLM via `add_subdirectory(external/glm)`, link `glm::glm`.
- glad as a small static library built from `external/glad/src/glad.c`, include dir PUBLIC.
- Assimp via `add_subdirectory(external/assimp)`. Before it, force these OFF/ON so it builds on every machine and builds fast:
  `BUILD_SHARED_LIBS OFF`, `ASSIMP_BUILD_TESTS OFF`, `ASSIMP_BUILD_ASSIMP_TOOLS OFF`, `ASSIMP_INSTALL OFF`, `ASSIMP_WARNINGS_AS_ERRORS OFF`, `ASSIMP_BUILD_ZLIB ON`, `ASSIMP_NO_EXPORT ON`, `ASSIMP_BUILD_ALL_IMPORTERS_BY_DEFAULT OFF`, `ASSIMP_BUILD_OBJ_IMPORTER ON`, `ASSIMP_BUILD_FBX_IMPORTER ON`.
- ImGui core + the GLFW and OpenGL3 backends compiled as a static library.
- `find_package(OpenGL REQUIRED)`, link `OpenGL::GL`.
- Sources via `file(GLOB_RECURSE ... src/*.cpp)`.
- Compile definitions `ASSET_DIR="${CMAKE_SOURCE_DIR}/assets/"` and `SHADER_DIR="${CMAKE_SOURCE_DIR}/shaders/"` so the exe finds files from any working directory.

# Task 3: .gitignore

Keep the existing `reference/` line. Add: `build/`, `.vscode/`, `.cache/`, `.vs/`, `CMakeFiles/`, `CMakeCache.txt`, `*.exe`, `*.o`.
Do NOT add a bare `*.obj` line: our 3D models are .obj files and that pattern would silently drop them from git. Use `build/**/*.obj` if you need it at all.

# Task 4: Folder layout and ownership

Create this structure. Every folder has exactly one owner.

```
src/main.cpp, src/app/Application.*   FROZEN (written by you now; calls every module's init/update/render in a fixed order; nobody edits after setup without team agreement)
src/scenes/Scene.h                    FROZEN (abstract Scene: load(), update(dt), render(), list of SceneObjects, boundaries, interactables, spawn point)
src/core/        Member 1: Shader, Texture, Mesh, Model (Assimp), Transform (model matrix: translate/rotate/scale), Ground, Time/delta-time
src/scenes/scene1/    Member 1: Scene 1 (class Scene1)
assets/scene1/        Member 1
src/camera/      Member 2: Camera (first-person and third-person), view modes (Top, Front, Side, Perspective toggle)
src/player/      Member 2: Player (model + state), time-based Input handling (WASD move, arrow keys turn view, E interact), boundary collision
src/ui/          Member 2: ImGui view buttons (Top, Front, Side, Perspective) and HUD
src/audio/       Member 2: AudioManager (play("name"))
assets/player/, assets/audio/    Member 2
src/lighting/    Member 3: Light types (directional, point, spot), LightManager, light animation, SceneLights.cpp with setupLights(sceneId) so per-scene light setup lives in Member 3's folder, not in scene files
src/horror/      Member 3: HorrorEffect (key toggle; camera shake, light dim/flicker, slow automatic object animation; applies generically to every object in the active scene through the Scene object list so scene files never need to know about it)
shaders/         Member 3: *.vert / *.frag (Phong lighting, multiple light types, textures)
src/interaction/ Member 4: Interactable (distance range + viewing angle + camera target pose + animation type), InteractionSystem (range/angle check, camera fly-to, animation, camera return, reset to initial state), animation types (translate, rotate, scale, colour change; at least several different ones)
src/scenes/SceneManager.*   Member 4: switch scenes by keypress (e.g. 1 and 2) at any time without restart
src/scenes/scene2/    Member 4: Scene 2 (class Scene2)
assets/scene2/        Member 4
```

## Frozen interfaces (this is the key to avoiding conflicts)

Write all the public headers now with clear APIs and doc comments, plus minimal working stubs in every owner's folder, so the project compiles and runs from the first commit (open a window, clear the screen, call every module's hooks). Include:

- Scene1 and Scene2 stub classes already registered in SceneManager, so nobody edits SceneManager or Application to add their scene.
- An API where scenes declare their interactables as data (position, range, view angle, camera pose, animation type) using Member 4's Interactable class.
- Shader/uniform names for lights agreed in advance (document them in the shader and lighting headers). Follow the struct and uniform naming of `reference/lab5/6_multiple_lights.cpp` (`dirLight`, `pointLights[i]`, `spotLight`, `material`, `viewPos`).
- Stub `AudioManager::play(name)` that other members can already call.

Document the call order of hooks in Application.cpp.

# Task 5: Documentation files (repo root)

## SETUP.md
Setup steps that work on ANY teammate's laptop without depending on what is already installed. Cover:
1. Prerequisites (the only things anyone installs): a compiler, CMake, Git, VS Code with the CMake Tools and C/C++ extensions. Two compiler options: (A) Visual Studio 2022 Build Tools with only "Desktop development with C++" ticked (includes MSVC, CMake and Ninja); (B) MinGW-w64 GCC + CMake + Ninja. Explain how to check if something is already installed (`gcc --version`, `cmake --version`, `ninja --version`, `git --version`): if all print a version, skip installing.
2. Clone, then `cmake -S . -B build -G Ninja` and `cmake --build build`. Exe path: `build/bin/`.
3. VS Code route: open folder, "CMake: Select a Kit" (note: "Scan for Kits" only fills the list, "Select a Kit" is the step that actually picks one), Configure, Build, set launch target to the game exe, Run.
4. The first build takes several minutes because Assimp compiles from source; later builds are fast.
5. All libraries are vendored in `external/`, nothing else to install.
6. `reference/` (lab materials) is gitignored: each teammate needs their own copy of the lab folders to follow the lab-only rule.
7. A short troubleshooting section (wrong kit selected, launch target is `all`, stale build folder: delete `build/` and reconfigure).

## TEAM_DISTRIBUTION.md
Write exactly this content:

> **Work split (no shared files)**
>
> The rule is that each person owns whole folders and nobody edits another person's files. The setup prompt creates a frozen skeleton of headers and stubs first. That way everyone codes against stable interfaces from day one.
>
> | Member | Owns | Work |
> |---|---|---|
> | 1: Engine and Scene 1 | `src/core/`, `src/scenes/scene1/`, `assets/scene1/` | Window and main loop, Shader/Texture/Mesh/Model loaders (Assimp, stb_image), Transform, ground. Scene 1: 8+ models, its 4 interactions, and its boundaries. |
> | 2: Camera, Player, Input, UI, Audio | `src/camera/`, `src/player/`, `src/ui/`, `src/audio/`, `assets/player/`, `assets/audio/` | First/third-person camera, time-based movement, player model, boundary collision, 4 view buttons and HUD, sound effects. |
> | 3: Lighting and Horror | `src/lighting/`, `src/horror/`, `shaders/` | Phong shaders with directional, point and spot lights, light animation and key controls, per-scene light setup, horror system (shake, flicker, slow object animation). |
> | 4: Interactions, Scene Manager, Scene 2 | `src/interaction/`, `src/scenes/scene2/`, `src/scenes/SceneManager.*`, `assets/scene2/` | Interaction framework (range/angle check, camera fly-to and return, animation types, reset), scene switching, Scene 2 with 8+ models and its 4 interactions. |
>
> Members 1 and 4 split their load between code and scene content. Members 2 and 3 carry more code and no scenes, so the load is roughly even.

Also add a short "Frozen files" section listing `src/main.cpp`, `src/app/Application.*` and `src/scenes/Scene.h` (changes need team agreement).

## README.md
Describe what the game is and how it will look and play, written from the project brief at the bottom of this prompt. Theme: haunted house with two rooms (living room and basement). Include controls, camera modes, view buttons, lighting, horror toggle, scene switching, the requirement checklist, and build instructions (link to SETUP.md).

## CLAUDE.md
AI rules for every teammate's Claude Code session. Claude Code loads this file automatically, so it must live in the repo root and be committed (do NOT gitignore it). Contents:

a. No commits by the AI, and no git commands in general, unless the user explicitly says otherwise in that session.
b. All code must be written based on the lab manuals and templates in `reference/` (lab1 to lab5). NO CODE FROM OUTSIDE THE LAB CONTEXTS UNLESS NEEDED, and whenever that is done it must be stated: in the reply to the user, and with a one-line `// Not from the labs: <reason>` comment in the code.
c. Each teammate owns specific folders (see TEAM_DISTRIBUTION.md). If it is not clear which member you are working for, ask before editing. Only edit that member's folders. The frozen files (`src/main.cpp`, `src/app/Application.*`, `src/scenes/Scene.h`) need team agreement before any change.

Also include in CLAUDE.md: the lab-to-topic map from the "Lab materials available" section above, the folder ownership table, and the build commands.

# Task 6: Verify

Configure and build: `cmake -S . -B build -G Ninja` then `cmake --build build`. Fix everything until there are zero errors. Run the exe and confirm a window opens and clears to a colour.

Final report: list of files created, every non-lab part (with reason), the build result, and anything you could not do.

---

# Project brief (use it to write README.md)

Overview: Build an explorable 3D world with an added horror effect in modern OpenGL. The player moves with the keyboard, interacts with objects, and sees the action from a new camera angle each time. At least three light sources. On-screen buttons switch to top, front, and side views. Choose a theme (suggest: haunted house, with two rooms, e.g. living room and basement). Two different rooms/scenes.

Scenes: world built from imported 3D models (.obj/.fbx); textures on every model (flat colours do not count); each model has its own model matrix (translation, rotation, scale); a ground surface; boundaries so the player cannot leave the scene (left, right, forward, backward).

Keyboard navigation: whole scene navigable using only the keyboard. W/S forward/back, A/D left/right, arrow keys turn view left/right/up/down, E interacts with the nearest object. Movement must be time-based (same speed at any frame rate).

Object interactions: different models per scene; no repeated models between scenes or within the same scene; minimum 8 imported models per scene; scenes must look realistic, not random. Four objects (imported models) must be interactive (treat as 4 per scene to be safe): interaction triggered by a designated key only when the player is within the object's own distance and viewing angle (pressing outside the range does nothing); the object visibly responds (door opens, lamp turns on, machine rotates; translation, rotation, scaling, colour change); multiple animation types are mandatory; on trigger the camera automatically moves to a predefined position and angle so the object fills most of the view; afterwards the camera returns to normal navigation and the object resets to its initial state. A player model is required (e.g. a human for a house/museum, a car for a town). Switching between scenes via keypress at any time, in any order, without restarting.

Camera: the character has a camera attached with two modes: First-Person (camera is the player's eyes) and Third-Person (camera floats behind/over the shoulder, upper body visible). View buttons: Top (from directly above), Front, Side, Perspective (toggles between the two perspective views). Four on-screen buttons pressable by keyboard keys (keyboard+mouse acceptable). Each view frames the whole scene; the player can return to normal navigation and can move normally in every view.

Lighting: at least 3 light sources, each of a different type: Directional, Point, Spot. Lighting calculated in shaders; each light's effect clearly visible on textured models. Lights change colour/intensity via keys or automatically.

Horror effect: one key toggles it in any scene at any time. It must include ALL of: camera movement (shake), light effects/animations (dimming, creepy movement), object animations (objects animate slowly on their own).

Bonus (optional): 5 different sound effects (player movement, interactions, hitting boundaries, camera views, background music, light animation keypresses, scene switching, horror toggle).

Video: 2-5 minutes screen recording with voiceover (game description, aim, how to play); order: university name and logo, course name and semester, project name, students' names, content, thank you.

Technical: OpenGL 3.3+ core profile, own vertex and fragment shaders, any extra libraries allowed.

Submission: files with compile errors get zero. Only .h/.cpp (and similar source) files in a .zip, uploaded to a drive link; no assets required. Naming: [Team name]-[Name of one team member].zip. Video as a separate link. Grant access to the drive link. Deadline: Saturday, December 12, 2026 @ 11:59 PM.
