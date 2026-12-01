# Setup

Everything the project needs is already inside the repo, in `external/`: GLFW, GLM, glad, Assimp, stb_image and Dear ImGui. You do not download or install any library. Clone, configure, build.

## Step 1: check what you already have

Open a terminal and run all four:

```
gcc --version
cmake --version
ninja --version
git --version
```

If every one of them prints a version, **skip to step 3**. Otherwise install the missing pieces in step 2.

## Step 2: install the missing tools

Pick **one** compiler. Both work; the project builds with either.

**Option A: Visual Studio 2022 Build Tools** (simplest, one installer)

1. Go to `visualstudio.microsoft.com/downloads/`, scroll to "Tools for Visual Studio", download **Build Tools for Visual Studio 2022**.
2. In the installer tick **Desktop development with C++** and nothing else.
3. That one component gives you the MSVC compiler, CMake and Ninja together.

**Option B: MinGW-w64 + CMake + Ninja** (what the repo was built and tested with)

1. MinGW-w64 GCC (for example the UCRT build from the WinLibs site).
2. CMake from `cmake.org/download/`.
3. Ninja from its GitHub releases page.
4. Put all three on your `PATH`. If an old MinGW is already installed, make sure the new one comes **first** on `PATH`, or `gcc --version` will keep showing the old one.

**Everyone also needs:**

- Git, from `git-scm.com/downloads`.
- VS Code, plus the **CMake Tools** and **C/C++** extensions.

## Step 3: clone and build

```
git clone <repo-url>
cd GRAPHICS2
cmake -S . -B build -G Ninja
cmake --build build
```

Then run `build/bin/HauntedHouse.exe`.

A window should open and show an almost black screen. That is correct for now: the rooms are still empty.

**The first build takes several minutes.** Assimp is compiled from source and is by far the largest part. Later builds only recompile your own files and take seconds.

If you use Option A (MSVC) with Ninja, run the two `cmake` commands from a **Developer Command Prompt for VS 2022**, or let VS Code do it for you as in step 4. A plain terminal will not have the MSVC environment set up.

## Step 4: building from VS Code

1. **File > Open Folder** and pick the repo folder.
2. Press `Ctrl+Shift+P`, run **CMake: Select a Kit**, and choose your compiler.
   *If the list is empty, run **CMake: Scan for Kits** first. Scanning only fills the list; selecting is a separate step.*
3. `Ctrl+Shift+P` > **CMake: Configure**.
4. `Ctrl+Shift+P` > **CMake: Build**.
5. `Ctrl+Shift+P` > **CMake: Set Launch/Debug Target** > **HauntedHouse**.
   *Do not leave it on `all`. That is CMake's build-everything target and cannot be run.*
6. Press the Run button in the status bar.

## Step 5: get the lab materials

`reference/` is **gitignored**, so cloning does not give it to you. It holds the lab templates and PDFs for labs 1 to 5, and the project rule is that our code comes from them (see `CLAUDE.md`).

Ask Ziad for a copy of the `reference/` folder and drop it in the repo root. Nothing builds differently without it; it is there to read.

## Troubleshooting

**`gcc --version` shows an old version.** Another MinGW is earlier on your `PATH`. Reorder it so the new one wins.

**CMake says "No Kit Selected".** You ran *Scan for Kits* but not *Select a Kit*. They are two different commands.

**"Launch target is `all`".** Run **CMake: Set Launch/Debug Target** and pick `HauntedHouse`.

**Configure or build fails after you pulled changes.** Delete the whole `build/` folder and configure again. `build/` is gitignored, so deleting it is always safe.

**Assimp errors on the first build.** Usually a partial configure. Delete `build/` and start over.

**The window opens and closes instantly.** Run it from a terminal so you can read the error it prints, and check that `shaders/lit.vert` and `shaders/lit.frag` still exist.

## What is in external/

| Folder | What | Why |
|---|---|---|
| `glfw/` | Window and input, built from source | The lab 5 template ships `glfw3.lib`, but that binary is MSVC-only and will not link under MinGW |
| `glm/` | Maths (vectors, matrices) | Header only |
| `glad/` | OpenGL function loader | Taken from the lab 5 template: glad 1, OpenGL 4.6 core |
| `assimp/` | Model loading (.obj, .fbx) | Used by `reference/lab4/model.h`. Only the OBJ and FBX importers are enabled, to keep the build short |
| `stb/` | `stb_image.h`, texture loading | Needed by `reference/lab4/model.h`, which does not ship it |
| `imgui/` | On-screen buttons and HUD | **Not from the labs.** No lab covers UI, and the brief requires four on-screen view buttons |
