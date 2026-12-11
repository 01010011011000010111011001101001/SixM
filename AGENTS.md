# SixM development handoff

Run **python3 unpack_sources.py** (Windows: **py -3 unpack_sources.py**) from this repo. This extracts the public Alpha 50b snapshot to **sixm-source/**. It won't overwrite an existing checkout.

## Where to work

- **sixm-source/client/SixM-Rebuild/**: Go Windows launcher, launch plan, isolated profile/cache, relay integration and Garage adapter. Start with cmd/sixm-gui/main_windows.go, launchplan/freeworld.go, launchplan/clean_runtime.go and adapter/.
- **sixm-source/client/AppearanceInput/**: in-game mouse and RP bridge, spawn picker, wardrobe, Garage replicas and sweep experiments. Start with wardrobe.cpp and rp_bridge.hpp.
- **sixm-source/client/BBC-Wardrobe-Lab/**: editable wardrobe-provider sources and experiments. Don't treat a scan or preview as an in-game pass for all models.
- **sixm-source/server/**: Go source. production/ (main relay), garage/ (stationary Garage test), and sweep/ (solo canary) are separate modes.
- **sixm-source/freeworld/**: FreeWorld runner overlay, pinned LarpCity base, license and build instructions.
- The top-level Garage C++ files are standalone samples. Make project changes in the unpacked source.

## Local tests

- Go 1.25: from sixm-source/client/SixM-Rebuild run **go test -race ./launchplan ./adapter**.
- Go 1.25 and Bash: from this repo run **bash sixm-source/server/test-local.sh**.
- C++20: compile and run each top-level Garage test with **c++ -std=c++20 -Wall -Wextra -Werror**.
- Windows packaging needs compatible local ViceHook SDK/runtime, launcher embed inputs and the FreeWorld runner. The original T20 menu is binary-only. Read the client dependency notes. Test placeholders are not usable in a game build.

Use local/synthetic fixtures by default. Keep credentials, profile data and game files out of commits. Preserve version and checksum guards. Report software tests, native compilation and real GTA runs separately.

## Next useful tests

1. Repeat setup and two successive GTA launches on another PC; compare actual cache use.
2. Run two real GTA clients with both players taking turns spawning and despawning their own car; confirm exact visibility and repeat after reconnect.
3. Make an editable RP menu replacement. Preserve the current spawn and appearance flow. Leave shared sweep off until exact player-car identity and cleanup are proven.
