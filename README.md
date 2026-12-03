# FarmFrenzy

A Windows desktop farm-management game written in C++ using the bundled CMUgraphics library. The source is organized into core game, entity, manager, and UI components.

## Requirements

- Windows, because the graphics library uses the Win32 API.
- CMake 3.16 or newer.
- A C++11-compatible compiler and the Windows graphics libraries used by the build.

The project is Windows-specific and does not currently build on Linux without replacing or porting the graphics layer.

## Build

From the repository root, configure with a Windows CMake generator such as Visual Studio:

```powershell
cmake -S . -B build
cmake --build build --config Release
```

Run `FarmFrenzy.exe` from the generated build output. The build copies the required `images` directory beside the executable.

## Repository layout

- `src/Core/` — game and drawable base classes.
- `src/Entities/` — game entities.
- `src/Managers/` — supporting game services.
- `src/UI/` — interface components.
- `src/CMUgraphicsLib/` — bundled graphics and image support.

There is no automated test suite. `src/Readme.txt` contains upstream CMUgraphics package notes.
