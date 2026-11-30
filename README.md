# Input Buffer — Geode mod

Practice-oriented input buffer for Geometry Dash 2.2. Keeps early presses alive for a few frames so they still trigger orbs, pads and rings that arrive slightly later.

## Build

### Prereqs

1. Install the Geode CLI: https://docs.geode-sdk.org/getting-started/
2. Run `geode sdk install` and `geode sdk install-binaries`. The CLI sets the `GEODE_SDK` env var and drops the SDK into `%LOCALAPPDATA%\Geode\sdk`.
3. Install a recent **Visual Studio 2022** with the "Desktop development with C++" workload (MSVC v143, Windows SDK). Optional: CMake GUI if you prefer it to the command line.

### Compile

From this folder:

```powershell
geode build
```

That's it. The CLI runs CMake, builds `InputBuffer.dll`, packages it with `mod.json` into `sotired.input-buffer.geode`, and drops it into `build/`.

If you want to drive CMake manually:

```powershell
cmake -B build -DCMAKE_BUILD_TYPE=RelWithDebInfo
cmake --build build --config RelWithDebInfo
```

The packaged `.geode` ends up in `build/`.

## Install

Two options:

- **Inside GD:** open the Geode button on the main menu → *Install from file* → pick the `.geode`.
- **Manually:** drop `sotired.input-buffer.geode` into `%LOCALAPPDATA%\GeometryDash\geode\mods\`.

Restart the game, open the Geode mod menu, and configure it from the gear icon on the mod's row.

## Tuning

Start at buffer-frames = 3. If you still feel presses slipping, bump to 4–5. Above 6 the game starts feeling mushy — every press "holds" for a long time and you'll feel it on rapid wave sections.

For pure cube practice, enable **Jump Button Only** to keep swing/ball/robot directional inputs un-buffered.

## Files

- `src/main.cpp` — all hooks and buffer logic.
- `mod.json` — Geode manifest + settings schema.
- `CMakeLists.txt` — standard Geode CMake template.
- `about.md` — in-game mod description.
