\# Rickshaw Rush: Lahore



A 3D arcade driving and passenger delivery game built in \*\*C++\*\* with \*\*Raylib\*\* and custom \*\*Blender\*\* 3D models, set on the streets of Lahore.



\## Features

\- \*\*3D Lahore Street Environment:\*\* Custom-modeled Anarkali-inspired street map (`rickshaw\_map.glb`), animated rickshaw chassis (`rickshaw\_main.glb`), independent spinning/steering wheels (`left\_wheel.glb`, `right\_wheel.glb`), and 3D passenger models (`passenger\_male.glb`, `passenger\_female.glb`, `passengers.glb`).

\- \*\*5-Passenger Delivery Loop:\*\* Pick up passengers across the map and drop them off at target destination zones before the timer expires.

\- \*\*Audio \& Atmosphere:\*\* Dynamic engine sound (`rickshaw\_engine.mp3`), crash effects (`crash.ogg`), level completion audio (`level\_completion.mp3`), custom GLSL fog shader, live minimap HUD, and a custom main menu screen (`main\_menu.png`).

\- \*\*Collision \& Road Guidance:\*\* Boundary and obstacle collision system driven by `collision\_walls.txt` alongside road centerline dashes (`centerline\_dashes.txt`).



\## Tech Stack

\- \*\*Language:\*\* C++

\- \*\*Framework:\*\* Raylib (3D rendering, audio, input, windowing)

\- \*\*3D Modeling \& Texturing:\*\* Blender (`.glb` binary exports tracked via Git LFS)

\- \*\*IDE:\*\* Visual Studio 2022 (`rickshaw\_rush.sln`)



\## Project Structure

```text

├── assets/

│   ├── images/

│   │   └── main\_menu.png

│   ├── sounds/

│   │   ├── rickshaw\_engine.mp3

│   │   ├── crash.ogg

│   │   └── level\_completion.mp3

│   ├── collision\_walls.txt

│   ├── centerline\_dashes.txt

│   ├── rickshaw\_map.glb

│   ├── rickshaw\_main.glb

│   ├── left\_wheel.glb

│   ├── right\_wheel.glb

│   ├── passenger\_male.glb

│   ├── passenger\_female.glb

│   └── passengers.glb

├── main.cpp

├── rickshaw\_rush.cpp

├── rickshaw\_rush.sln

├── Raylib1.vcxproj

└── Raylib1.vcxproj.filters



Getting Started

Prerequisites

Windows (x64) with Visual Studio 2022 (Desktop development with C++ workload)



Raylib installed and linked in your Visual Studio project include/library paths



Git LFS installed (git lfs install) so the .glb 3D models download properly instead of text pointer files



git lfs install

git clone \[https://github.com/BlazerUmer/Ricksaw-Rush-.PF-Project.git](https://github.com/BlazerUmer/Ricksaw-Rush-.PF-Project.git)

cd Ricksaw-Rush-.PF-Project

git lfs pull



Open rickshaw\_rush.sln in Visual Studio 2022.



Set the solution configuration to Release (or Debug) and platform to x64.



Build and run (Ctrl + F5).



Make sure the assets/ folder remains in the same directory as the compiled .exe so models, textures, and audio files load cleanly.



Controls

W / Up Arrow: Accelerate



S / Down Arrow: Brake / Reverse



A / D or Left / Right Arrows: Steer



Mouse / Enter: Menu navigation



License

Created as a Programming Fundamentals (PF) 3D game project.

