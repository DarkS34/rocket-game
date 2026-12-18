# Rocket Game

A small 3D game written in C++ and OpenGL. Fly a rocket over a river of lava and dodge the rocks by switching between three lanes.

![The rocket taking off and dodging rocks](docs/demo.gif)

## Requirements

- Windows 10 or 11
- A graphics card that supports OpenGL 3.3
- **MinGW-w64 GCC, 32-bit (i686)**. Tested with GCC 16.2.0

> [!IMPORTANT]
> The compiler must be the 32-bit version. The libraries included in this repository are 32-bit, so Visual Studio and 64-bit MinGW will not work.

You do not need to install any graphics library: GLFW, GLEW, GLM, Assimp and FreeImage are all included.

## 1. Install the tools

Open **PowerShell** and install Git and the compiler. The compiler package already includes CMake and Make.

```powershell
winget install --id Git.Git -e
```

```powershell
winget install --id BrechtSanders.WinLibs.POSIX.MSVCRT -e --version 16.2.0-14.0.0-r3 --architecture x86
```

`--id` and `-e` select the exact package, `--version` installs the tested release (GCC 16.2.0), and `--architecture x86` selects the 32-bit compiler.

**Close PowerShell and open it again** so it can find the new programs. Then check the compiler:

```powershell
g++ -dumpmachine
```

It must print `i686-w64-mingw32`. If it prints `x86_64-w64-mingw32`, you are using a 64-bit compiler (see [Troubleshooting](#troubleshooting)).

## 2. Download the game

```powershell
git clone https://github.com/DarkS34/rocket-game.git
cd rocket-game
```

## 3. Build it

```powershell
cmake --fresh -S . -B build -G "MinGW Makefiles"
cmake --build build
```

The first command prepares the build: it reads the project from the current folder (`-S .`), writes the build files to `build` (`-B build`) for MinGW (`-G`), and ignores any previous configuration (`--fresh`). The second one compiles the game.

This creates `binary\rocket_game.exe`.

## 4. Run it

The game must be started from inside the `binary` folder, because it loads its models and textures from there.

```powershell
cd binary
.\rocket_game.exe
```

Loading the textures takes a few seconds.

## 5. Fly the rocket

1. Press **I** to take off.
2. Press **←** and **→** to change lane and avoid the rocks.
3. Press **↑** to go faster and **↓** to slow down.
4. Press **C** to find the camera you like best.
5. If you hit a rock, the rocket goes back to its platform. Press **I** to try again.

### Flight controls

| Key | Action |
| --- | --- |
| `I` | Take off. Press it again while flying to land |
| `←` / `→` | Move one lane to the left / right |
| `↑` / `↓` | Speed up / slow down |
| `Esc` | Quit |

### Cameras

Press `C` to switch between the three cameras:

| Camera | Description |
| --- | --- |
| 1. Orbit | Drag with the left mouse button to rotate, use the wheel to zoom |
| 2. Cockpit | View from the nose of the rocket |
| 3. Chase | Fixed view from behind. Supports mouse control |

**Mouse control:** with the chase camera active, press `M` to turn it on or off. While flying, move the mouse left or right to choose the lane and use the wheel to change speed.

### Lights and extras

| Key | Action |
| --- | --- |
| `G` / `Shift + G` | Dim / brighten the global light |
| `D` / `Shift + D` | Dim / brighten the directional light |
| `F1`, `F2`, `F3` | Turn each platform spotlight on or off (only while landed) |
| `N` / `Shift + N` | Hold to open / close the nose of the rocket |
| `1` to `7` | Toggle wireframe: rocket, rocks, platform, sky, lava, walls, spotlights |

## Troubleshooting

| Problem | Solution |
| --- | --- |
| `g++` or `cmake` is not recognized | Close PowerShell and open it again after installing the compiler |
| `g++ -dumpmachine` prints `x86_64-w64-mingw32` | Another compiler comes first in your `PATH`. Remove it or move the `mingw32\bin` folder above it |
| `libgcc_s_dw2-1.dll` or `libstdc++-6.dll` was not found | The `mingw32\bin` folder of the compiler is not in your `PATH`. Open a new PowerShell window and run the game from there |
| `Could not open file resources/...` | Run the game from inside the `binary` folder |

## Project structure

| Folder | Contents |
| --- | --- |
| `src` | Source code of the game |
| `binary` | Shaders, models, textures and DLLs. The executable is created here |
| `libraries` | Third-party libraries |
| `raw` | Original Blender files and textures |
