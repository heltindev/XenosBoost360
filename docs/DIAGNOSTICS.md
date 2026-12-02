# Automatic title diagnostics

The portable writer records all observed title IDs, including unknown or
unsupported titles, regardless of whether anti-aliasing is enabled. No network
access or profile identifiers are required.

Proposed console paths (storage mount must be verified):
- Hdd:\\XenosAA\\XenosAA.log
- Hdd:\\XenosAA\\XenosAA.previous.log

The writer appends and flushes each event. At 1 MiB it rotates the current
file into the previous file. No disk I/O takes place inside the GPU hook.
A future worker should create the directory, verify storage and poll at
250-1000 ms; heartbeats are emitted every five seconds. Polling cannot
guarantee detection of titles that launch and exit between samples, or
distinguish a restart of the same ID without an additional lifecycle event.
If a write fails, the caller receives false; the renderer must continue
unaffected and report the storage failure separately.

Events: boot, title_observed, title_end, state_changed, heartbeat, error.
Records include uptime in milliseconds, sequence, title ID, session duration,
requested AA state, confirmed status, optional frame count and measurement
window, optional GPU cost in microseconds, and numeric error code.
Zero frames/window and GPU cost -1 mean unavailable, not a measured zero.
FPS can be calculated from frames / window when both are supplied by a
validated renderer. A hard freeze may leave an incomplete final session;
this does not capture a crash dump or prove the cause of a freeze.
Never upload diagnostics automatically. Review logs before sharing.

The Xbox title probe is an experimental adapter, not a running plugin.
It resolves the community-documented XamGetCurrentTitleId ordinal 463
at runtime only after an explicit kernel validation flag. ABI, storage
mount, worker lifecycle, same-ID restarts, name/media-ID/title-update
lookup and real console operation still require validation.

References:
- https://github.com/FreshLabs-Interactive/XNotify-Tweaks
- https://github.com/xenia-project/xenia/blob/master/src/xenia/kernel/xam/xam_table.inc

Desktop test (Visual Studio 2010 developer command prompt):
`cl /EHsc tests/diagnostics_test.cpp && diagnostics_test.exe`

## Resident candidate

`src/resident.cpp` now calls the title and execution ID exports from an experimental system worker, gated by a marker file and kernel 17559. It records output resolution, available physical memory and raw execution ID versions in a separate rotating Titles.log. It has no render adapter, so it records AA disabled and no actual FPS or GPU timing. See [resident status](RESIDENT.md). No real hardware operation has been verified.
