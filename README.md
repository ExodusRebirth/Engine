A lightweight, modular C++ game engine designed to interface with multiple rendering backends (SDL2, OpenGL, Vulkan, etc.).
The goal is to provide a clean abstraction layer that allows games to be built once and rendered through different graphics APIs without changing game logic.

This project is in early development, but the core architecture is already forming.

🚧 Current Features
Core Architecture
Renderer abstraction interface  
A backend‑agnostic Renderer class defining the rendering contract for all backends.

SDLRenderer backend  
First concrete implementation of the renderer interface using SDL2.

InputManager (singleton)  
Centralized input handling with clean, frame‑safe state tracking.

TextureLoader  
Initial SDL‑only implementation for loading image files into backend textures.

TextureManager  
Simple caching system that loads textures on demand and returns stable handles/pointers for rendering.

Overall goal for the project
Backend‑neutral rendering pipeline

Clean separation between engine systems (rendering, input, resources, scenes)

Support for multiple rendering backends (SDL2 → OpenGL → Vulkan)

Modular, reusable architecture for multiple game projects

Minimal dependencies and simple build system (CMake)

personal gained understanding of lower-level systems and C++ expereience.

📦 Build Instructions (CMake)
Code
mkdir build
cd build
cmake ..
cmake --build .


🗺️ Roadmap (Short‑Term)
Add backend‑neutral texture handles

Expand resource management (audio, fonts, shaders)

Scene/State management system

Event system

Logging + diagnostics

OpenGL backend prototype