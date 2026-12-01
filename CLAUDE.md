# CLAUDE.md: rules for AI help on this project

Claude Code loads this file automatically. It applies to every teammate's session.

## 1. Git

- **Do not run any git command.** No `init`, `add`, `commit`, `push`, `pull`, `checkout`, `branch`, `reset`, `stash`.
- Each of us handles our own git by hand.
- The only exception is when the person explicitly says so in that session. Permission given once covers that one request, not the rest of the session.

## 2. Code must come from the labs

- All code is based on the lab manuals and templates in `reference/` (labs 1 to 5). Read the relevant lab file before writing anything.
- **No code from outside the lab context unless it is genuinely needed.** When outside code is unavoidable, both of these are required:
  1. Say so in the reply, and say why.
  2. Put a one-line comment in the code: `// Not from the labs: <reason>`.
- Prefer adapting a lab pattern over inventing a new one. If the labs do not cover something, stop and say which part is missing before writing it.

Known non-lab parts already in the repo, so you do not have to rediscover them:

| Part | Why it is not from a lab |
|---|---|
| Dear ImGui (`external/imgui`, `src/ui/`) | No lab covers on-screen UI, and the brief requires four on-screen view buttons |
| `stb_image.h` (`external/stb`) | `reference/lab4/model.h` includes it but the lab does not ship it |
| Splitting the stb implementation into `src/core/Model.cpp` | Lab 4 is a single `.cpp`; here several members include `Model.h`, so the implementation has to be compiled once |
| Build files (`CMakeLists.txt`, `.gitignore`) | Not code the labs teach |

## 3. Folder ownership

Each member owns whole folders and nobody edits another person's files. Full table in `TEAM_DISTRIBUTION.md`.

| Folder | Owner |
|---|---|
| `src/core/`, `src/scenes/scene1/`, `assets/scene1/` | Member 1 |
| `src/camera/`, `src/player/`, `src/ui/`, `src/audio/`, `assets/player/`, `assets/audio/` | Member 2 |
| `src/lighting/`, `src/horror/`, `shaders/` | Member 3 |
| `src/interaction/`, `src/scenes/scene2/`, `src/scenes/SceneManager.*`, `assets/scene2/` | Member 4 |

- **If it is not clear which member you are working for, ask before editing anything.**
- Only edit that member's folders.
- `src/main.cpp`, `src/app/Application.*` and `src/scenes/Scene.h` are **frozen**: they need team agreement before any change. Say so and stop rather than editing them.
- Do not rename anything in the "Agreed interfaces" section of `TEAM_DISTRIBUTION.md` (light uniform names, key bindings, audio names).
- Do not edit anything in `external/` or `reference/`.

## 4. Lab material map

Which lab to open for which topic:

| Topic | Where |
|---|---|
| First triangle, VBO/VAO, vertex colours | `reference/lab2/main.cpp` |
| Keyboard and mouse callbacks, transforms, several VAOs | `reference/lab3/` (`main3.cpp`, `2vs.cpp`, `Lab3ExtraNotes.cpp`, notes PDF) |
| Shader class loading from files | `reference/lab4/shader.h` (copied to `src/core/Shader.h`) |
| Camera, view and projection matrices | `reference/lab4/camera.h` (copied to `src/camera/Camera.h`) |
| Mesh and model loading with Assimp | `reference/lab4/mesh.h`, `reference/lab4/model.h` |
| Phong lighting, materials, textures | `reference/lab5/` chapters 1 to 4, `Lab 5 notes.pdf` |
| Directional, point and spot lights | `reference/lab5/5_1`, `5_2`, `5_3` |
| Several lights at once, one function per type | `reference/lab5/6_multiple_lights.cpp` |

`reference/` is gitignored, so each teammate keeps their own copy (see `SETUP.md`).

Ignore `reference/lab5/Template.sln`, `Template.vcxproj*`, `lib/glfw3.lib` and `External/`. We build with CMake and compile GLFW from source instead.

## 5. Build

```
cmake -S . -B build -G Ninja
cmake --build build
```

The exe lands in `build/bin/HauntedHouse.exe`.

- Re-run configure after adding a new `.cpp`, because `CMakeLists.txt` picks sources up with a glob.
- Keep the build at zero errors. If something will not compile, fix it rather than commenting it out.
- OpenGL 4.3 core, matching the labs. Shaders are `#version 330 core`.

## 6. Working style

- Keep changes small, and say which files were touched.
- Before editing a file, say which lab file and section the pattern comes from.
- Do not write planning or summary `.md` files unless asked.
- Ask before doing anything outside the current member's folders.
