# ⚙️ Persistent configuration

Global file: `Hdd:/XenosBoost360/XenosBoost360.ini`.
Optional complete title override: `Hdd:/XenosBoost360/Titles/XXXXXXXX.ini` (uppercase eight-digit hexadecimal Title ID).

The native dialog now supports **More / close → Settings scope**. Select global defaults or the current title; subsequent AA/profile/notification edits save to that scope. Valid title snapshots override global defaults, including Guide/notification/sensor options. **Reset this title** removes its INI and `.tmp`/`.bak`/`.bak.tmp` siblings; successful reset restores inheritance.

Global editing starts from the global file or safe defaults, never another title's snapshot. Missing title profiles inherit global settings. Invalid title profiles fall back to global settings and report the error. UI results from observed previous title sessions are rejected, including same-ID relaunches.

## Defaults

```ini
[Graphics]
Enabled=false
Quality=Medium

[Interface]
Notifications=true

[Plugin]
OpenOnGuide=true
StartupNotification=true

[Performance]
Profile=Original

[Diagnostics]
ReadTemperatures=true
```

| Field | Accepted values | Meaning |
| --- | --- | --- |
| Graphics/Enabled | true/false or 1/0 | Requested AA state; game processing is not implemented |
| Graphics/Quality | Low/Medium/High | Requested AA filter preset |
| Interface/Notifications | true/false or 1/0 | Plugin toasts only; system preferences are unchanged |
| Plugin/OpenOnGuide | true/false or 1/0 | Allow the Guide-triggered native dialog |
| Plugin/StartupNotification | true/false or 1/0 | Loading toast, also gated by Notifications |
| Performance/Profile | Original/Performance/Quality | Saved game preference; no performance patches are applied |
| Diagnostics/ReadTemperatures | true/false or 1/0 | Enable the read-only SMC query, at most once per 10 seconds |

`Graphics/Quality` and `Performance/Profile=Quality` are separate settings. Original means unchanged game behavior. Performance/Quality are unsupported until real game adapters exist. Saving a request never proves applied rendering.

The current menu exposes AA, quality, profile, notifications, scope, reset and diagnostics/report export. Guide/startup/sensor switches remain editable in the INI.

## Compatibility and validation

The original Graphics Enabled/Quality and Interface Notifications fields are required. Plugin fields default true, Profile defaults Original and ReadTemperatures defaults true when omitted. Known duplicate or invalid values are rejected. Values are case-insensitive. Comments, LF/CRLF, UTF-8 BOM and unknown future fields are accepted.

Embedded NUL, files above 8 KiB, lines above 255 bytes and missing required fields are rejected without partial application. Old files need no migration for the new optional field. Rebuilding preserves existing local runtime INIs and supplies a fresh example.

## Storage and recovery

One system worker owns writes. Saves flush/close/validate a same-directory `.tmp`, then replace the primary with `MoveFileExA` using replacement/write-through flags. The previous valid snapshot is kept as `.bak`; a corrupt primary does not replace a good backup. Host-only sharing/lock conflicts receive bounded retries; permanent errors remain failures. Console durability is unverified.

Title/global settings are reloaded on observed title changes, after edits, and approximately every five seconds. Config result codes in Titles.log: 0 Loaded, 1 Recovered, 2 Missing, 3 Invalid, 4 I/O error.

The standalone demo uses `game:\XenosBoost360.ini`, defaults notifications Off, and preserves Profile/ReadTemperatures without using them for game telemetry. Its `.running` interruption marker forces AA Off after an unclean demo exit.

The resident's separate `Resident.running` marker records an interrupted/rebooted previous session; it is not proof of a crash. `XenosBoost360.disable` requests worker exit. See [installation](INSTALL-DASHLAUNCH.md) and [diagnostics](DIAGNOSTICS.md).
