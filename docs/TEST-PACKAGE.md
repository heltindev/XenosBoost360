# 🎮 XenosBoost360 — read before testing

> **Current v1.1.1 release: boot isolation only.** The v1.1 feature build was reported to freeze at startup. See [boot recovery and diagnostics](https://github.com/heltindev/XenosBoost360/blob/main/docs/BOOT-RECOVERY.md). The information below describes the older research build, not enabled features in v1.1.1.

Experimental package for Xbox 360 RGH/JTAG, DashLaunch, kernel 2.0.17559.0 and a writable HDD or USB alias. Temporary exploit runtimes are unverified targets only.

> 🚧 Game AA and FPS patches are not implemented. This package tests loading, native dialogs, settings, metadata, sensor queries and report export. No real-console result has been confirmed.

## Package contents

| File | Purpose |
| --- | --- |
| `XenosBoost360.xex` | Resident DashLaunch plugin candidate |
| `XenosBoost360.ini` | Included runtime settings; rebuilding preserves an existing local copy |
| `XenosBoost360.example.ini` | Fresh defaults, including the optional temperature-query setting |
| `launch.example.ini` | One plugin entry; never replace your complete launch.ini with it |
| `INSTALL-DASHLAUNCH.md` | Installation, disabling and migration steps |
| `README.md` | This quick start |

The separate standalone demo is not included in this ZIP. The normal package does not install the experimental automatic XUI filter. A separately labeled experimental Guide package is for controlled hardware testing only; do not install both resident variants together.

## Quick start

1. Back up your console's existing `launch.ini`.
2. Copy the resident XEX and INI to `Hdd:/XenosBoost360/`.
3. Open DashLaunch → Plugins, choose an empty slot and select `Hdd:/XenosBoost360/XenosBoost360.xex`.
4. Save the existing configuration and reboot when ready.
5. Check the loading message and the dialog requested by the central Xbox button. These remain hardware tests, not confirmed behavior.

In the menu, **More / close → Settings scope** switches global/title editing and resets a title profile. **More / close → Diagnostics / report → Export report** writes `Hdd:/XenosBoost360/Report.txt`.

AA/Performance/Quality selections save requests only. Cached names can be unknown. Temperature replies need comparison with a known-good console tool; set `[Diagnostics] ReadTemperatures=false` to disable queries.

## Full documentation

- [Project overview](https://github.com/heltindev/XenosBoost360/blob/main/README.md)
- [Installation and removal](https://github.com/heltindev/XenosBoost360/blob/main/docs/INSTALL-DASHLAUNCH.md)
- [Configuration](https://github.com/heltindev/XenosBoost360/blob/main/docs/CONFIGURATION.md)
- [Logs and report export](https://github.com/heltindev/XenosBoost360/blob/main/docs/DIAGNOSTICS.md)
- [Developer checklist](https://github.com/heltindev/XenosBoost360/blob/main/CHECKLIST.md)
- [Glossary](https://github.com/heltindev/XenosBoost360/blob/main/docs/GLOSSARY.md)

`Hdd:/XenosBoost360/XenosBoost360.disable` requests worker shutdown. Remove the DashLaunch entry and reboot to unload the image; dynamic unload is unsupported. The installation guide covers migration from XenosAA.
