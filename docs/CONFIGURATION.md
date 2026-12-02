# Persistent configuration

The demo reads and saves `game:\XenosBoost360.ini`, beside the launched XEX.
Controls A, Left/Right, X, Back and the native dialog save the complete settings snapshot.
Demo defaults are AA Off, Medium quality and native notifications Off.
Plugin defaults are AA Off, Medium quality, native notifications On and automatic Guide/boot UI enabled.

```ini
[Graphics]
Enabled=false
Quality=Medium

[Interface]
Notifications=false

[Performance]
Profile=Original
```

The three Graphics/Interface fields are required. Optional Plugin fields OpenOnGuide and StartupNotification default to true, accept the same boolean syntax, reject duplicates/invalid values and survive every save. Values are case-insensitive; booleans accept true/false or 1/0.
Optional Performance/Profile accepts Original, Performance or Quality (case-insensitive), defaults to Original for old files and rejects duplicates or unknown values. Every save preserves it, including demo saves.
This is a requested game profile, independent of Graphics/Quality (AA filter level). No game patches are applied; Performance and Quality are unsupported, Original is unchanged.
Comments, CRLF/LF, UTF-8 BOM and unknown future sections/keys are supported.
Invalid known values, duplicate known keys, embedded NUL, oversized lines, files over 8 KiB and missing fields are rejected without partially changing settings.

A save writes, flushes, closes and validates a same-directory .tmp file before MoveFileEx replacement with REPLACE_EXISTING and WRITE_THROUGH.
The previous valid settings snapshot is similarly kept at .bak.
A missing/corrupt primary falls back to the valid .bak; an invalid primary never replaces a good backup.
Only one storage owner may write a given path. No parent directory is implicitly created.
PC tests exercise replacement and recovery; filesystem durability on the console still needs testing.

The resident diagnostics candidate polls the following every five seconds and on observed title changes:
- Global settings: `Hdd:\XenosBoost360\XenosBoost360.ini`
- Optional full title profile: `Hdd:\XenosBoost360\Titles\XXXXXXXX.ini`, uppercase eight-digit hexadecimal Title ID.

Missing title profiles use global settings. Invalid title profiles use global settings and report their error.
Missing/invalid global settings use safe defaults; settings never carry from one title to another.
Config result values in Titles.log: 0 Loaded, 1 Recovered, 2 Missing, 3 Invalid, 4 I/O error.
The resident records requested quality/state, but reports Unsupported for AA On because it has no game renderer.
Its Guide-triggered native dialog saves a complete profile for the observed Title ID. Global settings remain editable in the INI.
The overview opens Graphics / AA or Performance / FPS; the latter cycles the saved profile and lists planned options.
Titles.log records requested_profile, performance_state and game_fps=unknown. No polling rate is reported as game FPS.
Notifications=true enables automatic native toast requests; Plugin/StartupNotification controls the loading toast and Plugin/OpenOnGuide controls automatic modal opening.
The worker creates a private internal-HDD mapping and required folders at startup. A XenosBoost360.disable marker stops the worker; diagnostics.enable is no longer used.

Demo recovery: `XenosBoost360.running` remains after an unclean exit. The next launch starts with AA Off for that session and logs the recovery.
This is an interruption marker, not a crash dump or a guarantee against a GPU hang.
