# Automatic Xbox 360 title diagnostics

The DashLaunch resident worker records observed titles independently of AA availability.
It is native console code, not a PC simulator. Hardware operation remains unverified.

It polls at approximately 100 ms and writes metadata/heartbeat approximately every five seconds.
Polling can miss a very short launch or restart of the same ID; loader running transitions are also observed for UI scheduling.
Session timing is observed polling time, not a guaranteed exact game lifetime.

Structured events: boot, title_observed, title_end, state_changed, heartbeat, error.
Fields: uptime, sequence, Title ID, observed session duration, requested AA, confirmed status and optional render metrics.
The resident has no game renderer: requested AA On reports Unsupported, Off reports Disabled.
Zero frames/window and GPU cost -1 mean unavailable, not a measured zero.

Titles.log additionally records media ID, raw execution version/base version, available physical RAM and output size.
Raw versions do not identify a verified Title Update number.
Output size is not internal render resolution.
Game names, real game FPS, GPU cost, temperatures and crash dumps remain unavailable.

Paths under Hdd:/XenosAA:
- XenosAA.log / XenosAA.previous.log
- Titles.log / Titles.previous.log
- Plugin.log / Plugin.previous.log

Each stream rotates at 1 MiB. Writes are flushed and closed by the system worker.
No file I/O occurs on UI title threads or a GPU hook. No network upload exists.
An abrupt freeze may interrupt writes; an incomplete session is not proof of a particular cause.

The plugin automatically creates its internal-HDD folder and reads global/per-title configuration.
No diagnostics.enable marker is needed.
XenosAA.disable requests worker exit; restart requires removing the marker and rebooting.
UI failures and native notification requests are written to Plugin.log; request logging does not prove visible delivery.

See [resident design](RESIDENT.md), [installation](INSTALL-DASHLAUNCH.md) and [primary research](RESEARCH.md).
The desktop diagnostics suite runs through test.ps1; its counters are synthetic inputs, not console measurements.
