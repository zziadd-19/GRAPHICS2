# Haunted House

**DMET 502 Computer Graphics, Winter 2026 — Project 2: 3D World Navigation**
German University in Cairo

An explorable 3D haunted house in modern OpenGL. You walk through two rooms with the keyboard, examine objects up close, and can flip the whole house into a horror mode where the camera shakes, the lights fail, and things start moving on their own.

## The game

You are alone in an abandoned house at night. There is no enemy and no way to lose; the point is to explore, poke at things, and be unsettled.

**Two rooms**, switchable at any time with a keypress, in any order:

1. **The living room** — the ground floor. Furniture, a fireplace, a grandfather clock, pictures that are not quite straight. Moonlight through the window is most of the light.
2. **The basement** — darker and tighter. Shelves, crates, a workbench, a single bulb swinging overhead. Here your flashlight does most of the work.

Each room holds at least 8 imported, textured 3D models, no model repeated between rooms or inside a room, arranged like a real room rather than scattered at random. Each room has 4 objects you can interact with.

**Interacting.** Walk up to something and press `E`. It only works when you are both close enough *and* actually looking at it; each object has its own distance and viewing angle. When it triggers, the camera glides to a fixed spot framing that object, the object does its thing — a door swings open, a lamp lights up, a music box lid lifts, a portrait changes colour — and then the camera hands control back and the object returns to exactly how it was.

**The horror effect** is one key, `H`, and works in either room at any time. While it is on: the camera shakes, the lights dim and flicker, and objects drift slowly by themselves with nobody touching them.

## Controls

| Key | Action |
|---|---|
| `W` / `S` | Move forward / backward |
| `A` / `D` | Move left / right |
| Arrow keys | Turn the view left, right, up, down |
| `E` | Interact with the object you are facing |
| `1` / `2` | Go to the living room / the basement |
| `V` | Toggle first-person and third-person |
| `T` | Top view |
| `F` | Front view |
| `G` | Side view |
| `H` | Toggle the horror effect |
| `L` | Flashlight on / off |
| `C` | Change the lamp colour (natural, cold blue, sickly green, blood red) |
| `-` / `=` | Hold to dim / brighten every light |
| `Esc` | Quit |

Movement is time-based, so speed is identical on a fast and a slow machine.

## Camera

The camera is attached to the player and has two perspective modes:

- **First person** — the camera is the player's eyes.
- **Third person** — an over-the-shoulder camera behind and above the player, aimed at a point ahead of them so the character and what is in front of them are both visible. The Up and Down arrows orbit it around the player's head.

Four on-screen buttons, each also bound to a key, switch to fixed views: **Top** (straight down), **Front**, **Side**, and **Perspective** (toggles between first and third person). Each fixed view is framed to fit the whole room, and you can still move around normally while one is active. Returning to normal navigation is always one keypress away.

## Lighting

Three kinds of light, all calculated in our own shaders using the Phong model:

- **Directional** — moonlight falling across the whole scene.
- **Point** — lamps and the bulb in the basement, fading with distance.
- **Spot** — the player's flashlight, a cone with a soft edge.

Light colour and intensity change over time and can be driven from the keyboard. Every light's effect is visible on the textured models.

## Building it

See **[SETUP.md](SETUP.md)**. Short version, once you have a compiler, CMake and Git:

```
cmake -S . -B build -G Ninja
cmake --build build
```

Then run `build/bin/HauntedHouse.exe`. Every library is already vendored in `external/`, so there is nothing to install.

## Who does what

See **[TEAM_DISTRIBUTION.md](TEAM_DISTRIBUTION.md)**. Each of the four of us owns whole folders and nobody edits anyone else's files. The headers and stubs were all written up front, so everyone works against interfaces that do not move.

AI assistance follows the rules in **[CLAUDE.md](CLAUDE.md)**: code comes from the lab materials, and anything from outside them has to be flagged.

## Requirements checklist

Tracking against the project brief.

| Requirement | Status |
|---|---|
| Two different scenes | Skeleton in place, content to do |
| 8+ imported models per scene, no repeats | To do |
| Texture on every model | To do |
| Own model matrix per object | Done (`core/Transform`) |
| Ground surface | Stub in place |
| Scene boundaries | Player clamp done (`player/`); each scene still has to set its own `SceneBounds` |
| Keyboard navigation, time-based | Done (`player/`, `core/Time`); to test in a full scene |
| 4 interactive objects per scene | Framework stubbed, content to do |
| Range + viewing-angle trigger | Stub in place |
| Camera fly-to and return, object reset | Stub in place |
| Multiple animation types | `AnimationType` defined, to do |
| Player model | Done (CC0 Monk by Quaternius in `assets/player/`) |
| Scene switching by keypress, any order | Done |
| First and third person | Done (`camera/`); to test in a full scene |
| Top / Front / Side / Perspective buttons | Done (`ui/`, `camera/`); fixed-view framing to check in a full scene |
| 3 light types in shaders | Done (`shaders/`, `lighting/`); per-room placement in `lighting/SceneLights.cpp`, to match to the final furniture |
| Light colour/intensity animation | Done: automatic (flicker, pulse, swinging bulb, colour drift) and by key (`L`, `C`, `-` / `=`) |
| Horror effect: shake + lights + objects | Done (`horror/`): camera shake, dim red flicker with blackouts, objects drift and reset |
| Sound effects (bonus) | Done (`audio/`, miniaudio); the files in `assets/audio/` are placeholders to replace |
| Video with voiceover | To do |
| OpenGL 3.3+ core, own shaders | Done (4.3 core, `#version 330 core`) |

**Deadline: Saturday, 12 December 2026, 11:59 PM.**
