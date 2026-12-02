# 🩺 Diagnostics and report export

The resident system worker owns all file I/O. Native title UI threads return actions and never write logs or settings themselves. No upload is performed.

All native queries and visible UI delivery remain **hardware-unverified**. Desktop tests validate parsing, state/storage behavior and report bounds, not Xbox execution.

## Files under Hdd:/XenosBoost360

| File | Contents |
| --- | --- |
| Plugin.log / Plugin.previous.log | Startup, exports, Guide detection, saves/reset, report results and native UI failures |
| XenosBoost360.log / XenosBoost360.previous.log | Structured session/state/heartbeat events |
| Titles.log / Titles.previous.log | Title/execution IDs, raw versions, output size, available RAM, cached name, temperature replies and requested settings |
| Fault.log / Fault.previous.log | Best-effort worker/UI exception code, instruction address, title and context |
| Report.txt | Combined snapshot created by the native diagnostics page |
| Resident.running | Incomplete prior resident session/reboot marker, not a crash diagnosis |

Each log stream rotates at 1 MiB. Title polling is approximately 100 ms; metadata and heartbeat approximately five seconds. Polling can miss very short transitions. Session duration is observed time.

## Native data sources

- **Name:** `XamGetCachedTitleName`, xam ordinal 694, with an in/out character count and bounded UTF-16 validation/conversion. Invalid/missing/cache-error results stay Unknown. Logs include `name_source` and `name_result`; no Title ID/name table is guessed.
- **Temperatures:** kernel ordinal 41, read-only SMC command 0x07, at most every 10 seconds while enabled. Four little-endian 8.8 values map to CPU/GPU/eDRAM/chassis. Reply identity, length and range are checked. Zero/invalid channels stay unknown. Compare valid readings against a known-good console tool before relying on them. `ReadTemperatures=false` disables the query.
- **Presentation fingerprint:** kernel VdSwap ordinal 603, resolved entry plus four read-only instruction words. A match against the external 17559 research fingerprint is not hook installation, ABI validation, frame capture or a GPU-state guarantee. This is a startup snapshot.
- **Execution:** Media ID and raw version/base version are recorded. They are not a verified Title Update number.

Output resolution is not game internal resolution. **Actual game FPS, internal resolution, GPU processing time and Title Update number remain unknown.** Zero frames/window and GPU time -1 are unavailable metrics, not measured zero performance.

## Export one report

Open **More / close → Diagnostics / report → Export report**. The worker writes `Hdd:/XenosBoost360/Report.txt` and the next dialog reports success/failure. Include that file and a description of your console, game version, actions and visible result when reporting a test.

The snapshot includes a metadata summary, current/previous plugin/session/title/fault logs, global settings and current title settings. Each source is limited to its last 64 KiB, with a truncation marker; absent/unreadable files are identified. At most 12 sources plus an 8 KiB summary keep the report below 1 MiB. A failed write does not replace the old report. Original files are never modified.

The snapshot is collected sequentially; it is not an atomic filesystem image or a crash dump. It does not establish visible notification delivery or graphical improvements.

## Exception and interruption limits

First-fault mailboxes capture CPU exception code/address without file I/O inside the exception filter. The worker flushes available records to Fault.log. Exceptions in native UI tasks mark the job failed; worker exceptions stop that worker after a best-effort record.

This does not catch hard GPU/kernel hangs, repair arbitrary corruption, create full dumps or support dynamic unloading. Abrupt reboots can leave Resident.running even without a software crash. Remove the DashLaunch entry and reboot to unload; see [installation](INSTALL-DASHLAUNCH.md).

Structured event names remain boot, title_observed, title_end, state_changed, heartbeat and error. See [resident design](RESIDENT.md), [configuration](CONFIGURATION.md) and [research](RESEARCH.md).
