# Alpha 50b client: build and test

This is editable source, not a prebuilt or immediately playable checkout. The public source defaults to **no hosted relay**. No game assets, protected saves, cached renders, production endpoints, passwords, or compiled modules are shipped here. Do not disable checksum or ABI checks to make other executables work.

## Client layout and dependencies

| Path | Role | Dependencies |
|---|---|---|
| `SixM-Rebuild/launchplan`, `adapter`, `sim`, `lab`, `cmd/sixm` | Runtime preparation, FreeWorld/profile/cache handling, relay adaptor and test lab | Go 1.25; dependencies in go.mod |
| `VI-Buddy-Entity-Repair` | Matching `vibuddy` Go module, protocol, simulations and local fixtures | Go 1.25, with its go.mod; retained beside SixM-Rebuild for the local module replacement. This copy does not configure the project’s deployed relay. |
| `SixM-Rebuild/cmd/sixm-gui` | Windows x64 launcher | Go, exact locally supplied embed assets below, and a compatible FreeWorld runner next to the EXE |
| `AppearanceInput/`, `SixM-Rebuild/native/`, `VI-Buddy-native-clip-check/` | Native RP/appearance bridge, Garage lifecycle, population and other hooks | Visual C++ compatibility or Zig C++20 Windows x64 build, matching ViceHook SDK; actual game required for live tests |
| `BBC-Wardrobe-Lab/` | Editable loader/provider and wardrobe lab | Windows Rust (edition 2024); this component carries its own GPL-3.0-or-later notices. Its edited source does not reconstruct the exact legacy T20 binary. |

Go and C++ tests below are independent of the game and of remote services. PostgreSQL integration tests with optional local test credentials are separate; basic tests use fixtures or loopback. Historical `build-alpha-*.sh` and earlier `ALPHA-*.md` files are archived references, not supported public build scripts.

## Reproducible local smoke tests

From this client directory (bash):

```bash
(cd SixM-Rebuild && go test -race ./...)
(cd VI-Buddy-Entity-Repair && go test -race ./...)
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
for name in garage_controls rp_route spawn_picker empty_world_lab sweep_exclusions; do
  c++ -std=c++20 -Wall -Wextra -Werror "AppearanceInput/${name}_test.cpp" -o "$tmp/$name"
  "$tmp/$name"
done
```

## Windows launcher build, with matching local inputs

From this client directory in PowerShell, provide these already lawfully acquired local inputs:

- A matching **ViceHook SDK** directory containing `inc/main.h`, `inc/natives.h` and `lib/ViceHook.lib`. Set `VICEHOOK_SDK` to it.
- In `SixM-Rebuild/cmd/sixm-gui/assets/`, supply the exact matching `SixM0254TBBCWardrobe.asi`, `xinput1_4.dll`, `bbc_mods.dll` and `ViceHook.dll`. The matching notices are here, not the files named above. Generate `SixMAppearanceInputPrototype.asi` from this tree using the command below. The launcher source contains the exact input validators in `launchplan/appearance.go`.
- Supply your local Alpha-50b-compatible FreeWorld runner as `larp-freeworld-rp.exe` in the client root for the build. Set `RUNNER_SHA` only from an independently verified build or release manifest; this preserves the launcher's runtime integrity pin. Keep the runner next to the output launcher when running. The modified runner is not in this client source tree; the compatible runtime and SDK must be acquired separately.
- On the test PC use its own supported game and Larp installation/profile. This launcher does not distribute them. The portable installer prompts before downloading official LarpCity 1.3.0-rc.1 Windows NVIDIA if not already staged. That path can require one-time game setup; non-NVIDIA support is not established.

```powershell
$ErrorActionPreference = 'Stop'
$assets = 'SixM-Rebuild/cmd/sixm-gui/assets'
$sdk = $env:VICEHOOK_SDK
if (-not $sdk) { throw 'Set VICEHOOK_SDK to your matching local SDK' }
$runner = (Get-FileHash .\larp-freeworld-rp.exe -Algorithm SHA256).Hash.ToLowerInvariant()
if ($runner -ne $env:RUNNER_SHA.ToLowerInvariant()) { throw 'Runner does not match its independently verified SHA256' }
zig c++ -fms-extensions -target x86_64-windows-gnu -std=c++20 -O2 -DNOMINMAX -DWIN32_LEAN_AND_MEAN -shared "-I$sdk/inc" AppearanceInput/wardrobe.cpp "$sdk/lib/ViceHook.lib" -luser32 -o "$assets/SixMAppearanceInputPrototype.asi"
if ($LASTEXITCODE -ne 0) { throw 'Appearance plugin build failed' }
$env:GOOS = 'windows'; $env:GOARCH = 'amd64'; $env:CGO_ENABLED = '0'
Push-Location SixM-Rebuild
try {
  go build -trimpath -buildvcs=false -ldflags "-s -w -H=windowsgui -X=main.windowTitle=SixM-Alpha-50b-Local-Garage -X=main.garageLabBuild=1 -X=main.londonAmbientMode=1 -X=sixm-rebuild/launchplan.FreeWorldRunnerSHA=$runner" -o ../SixM-Alpha-50b-Local-Garage.exe ./cmd/sixm-gui
  if ($LASTEXITCODE -ne 0) { throw 'Launcher build failed' }
} finally { Pop-Location }
```

For a matching **local** Garage relay, set `SIXM_GARAGE_LAB_RELAY` to its `ws://127.0.0.1:<port>` origin and open the output launcher from that PowerShell session. Use an isolated profile, a test-only password, and the server-side Garage lifecycle build, not the legacy fixture lane. The optional locally installed fallback profile can be set via `SIXM_FREEWORLD_FALLBACK_PROFILE`; prefer using the PC's verified normal profile setup or explicit `SIXM_FREEWORLD_PROFILE`. No personal profile belongs in the repository.

Operator-built hosted variants can set `sixm-rebuild/adapter.LondonProductionRelay` (main mode), `sixm-rebuild/adapter.HostedGarageRelay` (hosted Garage with `main.garageHostedBuild=1`), or `sixm-rebuild/adapter.Relay` (generic named-handoff build) using Go link flags. These settings take the operator’s own origin, not an endpoint path. Use `wss://` remotely. Garage also checks the health response before joining. Do not commit relay credentials; credentials are supplied at runtime.
