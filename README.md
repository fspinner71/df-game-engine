# 3D Game Engine

A custom 3D game engine built from scratch in C++ and OpenGL, with an integrated Dear ImGui-based level editor. Components are defined with a lightweight reflection system, so any component's fields can be inspected and edited live in the editor without hand-writing UI for each one. Scenes are fully serializable to JSON, so levels can be built in the editor, saved, and reloaded.

![basic render](screenshots/render.png)
![custom lighting](screenshots/light.png)
![basic gameplay and physics](screenshots/physics.gif)

## Features

- **Entity-component architecture** — GameObjects composed of reusable components (Transform, MeshRenderer, PhysicsBody, Colliders, Cameras, Lights, Character Controller, etc.)
- **Reflection-based component fields** — components declare their editable fields once; the editor UI, and JSON save/load, are both generated from that declaration
- **In-engine editor** — Viewport, scene hierarchy (Workspace), and object Inspector (Editor) panels, built with Dear ImGui
- **Play / Pause / Stop** — run and iterate on gameplay directly inside the editor without a separate build step
- **Physics & collision** — capsule-vs-mesh and capsule-vs-capsule collision detection with penetration depth and contact normal resolution
- **Asset pipeline** — Assimp-based model/animation import (FBX) with a central asset manager for meshes, textures, and materials
- **Multiple camera modes** — FPS camera, third-person camera, and a free-fly developer camera for scene navigation
- **Scene serialization** — full scenes (GameObjects, transforms, components) saved and loaded as JSON

## Requirements

- C++20-compatible compiler (this project is built with g++)
- OpenGL-capable GPU/drivers
- Linked libraries: GLFW, GLM, Assimp, zlib (prebuilt libraries included under `lib/`)

## Building

```bash
make
```

This compiles all engine sources and Dear ImGui, and produces the executable at `bin/out`.

## Running

```bash
./bin/out
```

This launches the editor with the default scene (`assets/scenes/scene.json`) loaded in the Viewport.

## Controls

**Editor / dev camera (free-fly)**

| Key | Action |
|---|---|
| `W` `A` `S` `D` | Move forward / left / back / right |
| `Q` `E` | Move down / up |
| Mouse | Look around (in Viewport) |

**In-game (character controller, while Playing)**

| Key | Action |
|---|---|
| `W` `A` `S` `D` | Move |
| `Space` | Jump |
| `I` / `O` | Zoom third-person camera in / out |

**Editor panels**

- **Viewport** — live render of the scene
- **Workspace** — scene hierarchy; add/select/delete GameObjects
- **Editor (Inspector)** — view and edit the selected object's components and fields
- **Play / Pause / Stop** — from the top menu, run the scene live and step through it

## Project Structure

```
src/          Entry point
lib/          Engine source (rendering, physics, components, editor, scene system)
include/      Engine headers + third-party headers (GLM, Assimp, ImGui, nlohmann/json, ...)
assets/       Models, textures, shaders, and saved scenes
lib/imgui/    Dear ImGui source (vendored)
```

## Status / Roadmap

- [x] ECS-style component architecture with reflection
- [x] In-engine editor (viewport, hierarchy, inspector)
- [x] Scene save/load via JSON
- [x] Capsule/mesh collision and physics
- [x] Asset import pipeline (Assimp)
- [ ] Lighting/shadow improvements
- [ ] Animation playback
- [ ] Audio system
