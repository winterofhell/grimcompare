# Build

Every push builds and tests on Windows and Linux in GitHub Actions (`.github/workflows/ci.yml`). The Windows job
uploads `gdc_tests.exe`, `gdc_bench.exe` and `gdc_calibrate.exe` (static CRT, they run without redistributables);
the Linux job uploads the release zip.

## Windows

Visual Studio 2022 or later with "Desktop development with C++" and its "C++ Clang tools", CMake 3.25+, Ninja and
Python 3. In a Developer PowerShell for VS:

```powershell
cmake --workflow --preset win           # core, setup, tools and tests (clang-cl, static CRT); runs the tests
cmake --workflow --preset win-adapter   # build/win-adapter/adapter/GDCompare.asi (dynamic CRT, as the game)
```

Use the `clang-cl` that comes with Visual Studio: its STL refuses an older clang.

## Running the tests and tools against the game

Tests that need the game look for it in `GD_DIR`, else where setup finds it (Steam, GOG). Without the game they print
a skip message. Test and tool binaries read the repo's fixtures from the source tree they were built from;
`GDC_SOURCE_DIR` points them at another checkout.

```powershell
$env:GD_DIR = "C:\Program Files (x86)\Steam\steamapps\common\Grim Dawn"
$env:GDC_SOURCE_DIR = "C:\path\to\grimcompare"
.\gdc_tests.exe
.\gdc_bench.exe BEFORE.json AFTER.json [--preset FILE.toml]   # tooltip time per changed slot
.\gdc_calibrate.exe --damage SNAPSHOT.json...                  # engine damage check of saved snapshots
```

`test_real_binaries` checks our PE reader against `re/Game.exports.tsv` and every planned hook target in both `x64/`
and `compat/`.

## Linux (nix)

Everything runs inside `nix-shell` (`shell.nix`: cmake, ninja, gcc for core; clang-cl + lld-link for the adapter).
The release zip is built this way.

```sh
nix-shell --run 'xwin --accept-license --arch x86_64 --variant desktop --sdk-version 10.0.22621 \
  --cache-dir ~/.cache/xwin splat --output ~/.local/share/xwin'   # once: MSVC CRT + Windows SDK
nix-shell --run 'cmake --workflow --preset core'      # core library and tests
nix-shell --run 'cmake --workflow --preset adapter'   # build/adapter/adapter/GDCompare.asi
scripts/package.sh                                    # dist/GrimCompare-<version>.zip
```

`--sdk-version` is needed: xwin 0.9.0 fails on the default SDK 10.0.26100 ("unable to find x86_64 headers").
Override the location with `XWIN_DIR`. The version comes from `project()` in `CMakeLists.txt`.

## Adapter CRT

`/MD` (dynamic), because Game.dll/Engine.dll import MSVCP140/VCRUNTIME140/ucrt. Proton's prefix ships a 2016
`msvcp140.dll`, so after changing STL usage check that every import of the `.asi` exists there (`winedump -j import`).
Avoid `std::mutex` (newer headers need a newer msvcp140); use SRWLOCK.
The build fails if the `.asi` imports `_Mtx_*` / `_Cnd_*` (`cmake/check_imports.cmake`): `std::mutex` from current
headers faulted on its first lock against that 2016 DLL (adapter 0.4.0, `arz::Database` cache).

## Deploy / uninstall (Linux, development)

```sh
scripts/deploy.sh                # builds, installs dinput8.dll (Ultimate ASI Loader v9.7.4, hash-pinned) + dinput8.ini + GDCompare.asi into compat/
scripts/deploy.sh --loader-only  # loader + ini only; removes our .asi
scripts/uninstall.sh             # removes only what deploy installed and is unchanged
```
Both print the exact Steam launch options string. `GD_SUBDIR=x64` targets the non-compat launch entry. On Windows,
install a CI or release zip with `install.bat` instead.

`adapter/ual/dinput8.ini` sets `dontloadfromdllmain=0`. Without it the loader crashes the game before the main menu (it defers loading the real `dinput8.dll`, and the game calls `DirectInput8Create` first; see the ini comment). Never deploy the loader without it.

### Safe-mode test (after every loader change, or any crash before the main menu)
1. Install the loader and `dinput8.ini` only (`scripts/deploy.sh --loader-only`), start the game. Must reach the main menu. No `GDCompare.log` appears.
2. Install everything, start the game. Must reach the main menu. Send `GDCompare.log` (next to the `.asi`).
3. Only if step 1 crashes: remove other injectors (ReShade, OptiScaler) and send the crash zip from the game root.

Kill switch: `GDCompare.disable` next to the `.asi`, or `GDCOMPARE_DISABLE=1` in the environment: the .asi does nothing (no log written).
