# Rickshaw Rush: Lahore

A 3D arcade driving and passenger delivery game built in **C++** with **Raylib** and custom **Blender** 3D models, set on the streets of Lahore.

<img width="990" height="587" alt="Screenshot 2026-11-29 035547" src="https://github.com/user-attachments/assets/009dd1f0-33bb-4f64-a13c-8659da358291" />


## Features
- **3D Lahore Street Environment:** Custom-modeled Anarkali-inspired street map (`rickshaw_map.glb`), animated rickshaw chassis (`rickshaw_main.glb`), independent spinning/steering wheels (`left_wheel.glb`, `right_wheel.glb`), and 3D passenger models (`passenger_male.glb`, `passenger_female.glb`, `passengers.glb`).
- **5-Passenger Delivery Loop:** Pick up passengers across the map and drop them off at target destination zones before the timer expires.
- **Audio & Atmosphere:** Dynamic engine sound (`rickshaw_engine.mp3`), crash effects (`crash.ogg`), level completion audio (`level_completion.mp3`), custom GLSL fog shader, live minimap HUD, and a custom main menu screen (`main_menu.png`).
- **Collision & Road Guidance:** Boundary and obstacle collision system driven by `collision_walls.txt` alongside road centerline dashes (`centerline_dashes.txt`).
- **FullScreen Button** In settings a fullscreen button is available.

## Tech Stack
- **Language:** C++
- **Framework:** Raylib (3D rendering, audio, input, windowing)
- **3D Modeling & Texturing:** Blender (`.glb` binary exports tracked via Git LFS)
- **IDE:** Visual Studio 2022 (`rickshaw_rush.sln`)

## Project Structure
```text
├── assets/
│   ├── images/
│   │   └── main_menu.png
│   ├── sounds/
│   │   ├── rickshaw_engine.mp3
│   │   ├── crash.ogg
│   │   └── level_completion.mp3
│   ├── collision_walls.txt
│   ├── centerline_dashes.txt
│   ├── rickshaw_map.glb
│   ├── rickshaw_main.glb
│   ├── left_wheel.glb
│   ├── right_wheel.glb
│   ├── passenger_male.glb
│   ├── passenger_female.glb
│   └── passengers.glb
├── main.cpp
├── rickshaw_rush.cpp
├── rickshaw_rush.sln
├── Raylib1.vcxproj
└── Raylib1.vcxproj.filters
```

## Getting Started

### Prerequisites
- **Windows** (x64) with **Visual Studio 2022** (Desktop development with C++ workload)
- **Raylib** installed and linked in your Visual Studio project include/library paths
- **Git LFS** installed (`git lfs install`) so the `.glb` 3D models download properly instead of text pointer files

### Clone & Build
```bash
git lfs install
git clone https://github.com/BlazerUmer/Ricksaw-Rush-.PF-Project.git
cd Ricksaw-Rush-.PF-Project
git lfs pull
```

1. Open `rickshaw_rush.sln` in **Visual Studio 2022**.
2. Set the solution configuration to **Release** (or **Debug**) and platform to **x64**.
3. Build and run (`Ctrl + F5`).
4. Make sure the `assets/` folder remains in the same directory as the compiled `.exe` so models, textures, and audio files load cleanly.

### Just Want to Play?
Download the latest zip from the **Releases** page, extract it, and run the `.exe`. Keep the `assets` folder next to it.

## Controls
- **W / Up Arrow:** Accelerate
- **S / Down Arrow:** Brake / Reverse
- **A / D or Left / Right Arrows:** Steer
- **Mouse / Enter:** Menu navigation
- **P:** Pause

## License
Created as a Programming Fundamentals (PF) 3D game project.
Sound Effects were taken from Kennys and Pixabay, 2-3 royalty free models were taken from sketchfab. OSM map data was used.
Everything else was done by us.
