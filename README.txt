RICKSHAW RUSH: LAHORE — FINAL (TIER 3) PORTABLE PROJECT
=======================================================

PROJECT CONTENTS
- rickshaw_rush.cpp : final game source (Tier 3)
- assets/           : models, map data, levels
- rickshaw_rush.sln / Raylib1.vcxproj : Visual Studio project

FEATURES (Tier 3)
- 3 levels with different time / deliveries / max speed
- Pause, crash fines, passenger patience
- Minimap + direction arrow
- High scores + lifetime stats (saved to highscores.txt / stats.txt)
- Beginner-friendly code: arrays, functions, loops, file I/O (no structs/vectors)

RUN IN VISUAL STUDIO
1. Install Visual Studio 2022 with "Desktop development with C++".
2. Install Raylib 6.0 for MSVC x64 (or set RAYLIB_PATH).
3. Open rickshaw_rush.sln.
4. Select Debug | x64 (or Release | x64), then build/run with F5.

RAYLIB LOCATION
The project first checks the RAYLIB_PATH environment variable.
Set it to the folder that contains Raylib's include and lib folders.
Example:
  RAYLIB_PATH=C:\Raylib\raylib-6.0_win64_msvc16

If RAYLIB_PATH is not set, it falls back to the path above.
You can also edit RaylibRoot inside Raylib1.vcxproj.

PORTABLE ASSETS
The game loads everything from the assets folder next to the running EXE.
A post-build step copies the whole assets folder next to the EXE automatically.
Keep the assets folder with the EXE when you share a built game.

ASSETS INCLUDED
- map_data.txt
- collision_walls.txt
- fog_config.txt
- level1.txt / level2.txt / level3.txt
- rickshaw.glb
- passengers.glb

MISSING (required)
- rickshaw_map.glb   ← city map model
  The game will not start without this file.
  Place it in the assets/ folder before building if you have it.

CONTROLS
W / S     = accelerate / brake (and reverse)
A / D     = steer
ENTER     = start / confirm
P         = pause
G         = end run (or use menu)
R         = restart after finishing
