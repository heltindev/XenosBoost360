# Changelog

## v1.1.2-test.2 — offline UI delivery experiment

- Restore local console notification request after boot checkpoints, using console-message type rather than friend-online type. Record calls and local profile/controller status without requiring Xbox Live.
- Add intentional LB+RB+BACK hold/release fallback independent of Guide detection, title change notification requests, bounded polling and heartbeat logs. Native Media row still not implemented in this candidate. Keep v1.1.1 recovery build available.


## v1.1.2-test.1 — one-shot native menu delivery probe

- Owner hardware logs confirm v1.1.1 loading, disk writes and one completed diagnostic run.
- Separate candidate restores only a deferred user-triggered native dialog after opening and closing Guide; adds per-stage logging, five-minute bounded observation and one attempt per boot. No stock Media row, no global filter or graphics features. Recovery default unchanged. See [test procedure](docs/MENU-PROBE.md).


## v1.1.1 — Boot isolation hotfix (2026-12-02)

- Owner reported severe startup freezes in v1.1; root cause and variant are not established.
- Default resident now uses a minimal diagnostic worker, no Guide/XUI, notifications, SMC, XAM/title probes, GPU inspection, drive mounting or continuous polling.
- Boot.log and Boot.previous.log in the existing Hdd1:/APLICATIVOS/XenosBoost360/ installation directory (Hdd/USB aliases also considered); bounded and flushed checkpoints, early debug output, best-effort exception codes.
- Deferred disk access, limited storage retries, two timed checkpoints and worker exit. No INI required.
- Local PowerPC compilation and Retail/unencrypted DLL inspection passed; eight portable suites passed. XEX size reduced from 132 KiB to 68 KiB. Hardware validation pending; see [recovery guide](docs/BOOT-RECOVERY.md). Only one XEX is distributed in this release.


## v1.1 — Development update (2026-12-02)

### Added and changed
- English native notification request once per observed non-system title session; avoids repeated notifications during a title and honors notification settings.
- HDD-first storage selection with existing writable USB aliases as fallback.
- Normal resident: explicit Guide-triggered settings selector.
- Separate experimental resident: automatic XUI Media focus discovery, vacant-row checks, native XenosBoost360 button, reciprocal navigation guard, A press routing, B/cancellation and stale-title protection, scene lifecycle observation, and a fault latch.
- Corrected experimental XEX export container (IM1034/IM1040); seven desktop test suites passed.
- Hardware test matrix and recovery guidance.

### Validation and limitations
Build source: `c392f6c778a214e20817959ad5636291ecdc070b`. Both resident variants compiled; Retail/unencrypted DLL format checks passed. Actual loading, notification display, native Guide visibility, A/B navigation, GodStix coexistence, USB/HDD behavior and RGH/JTAG/Bad Update/ABadAvatar compatibility remain unverified on hardware. Game framebuffer capture, AA, FPS unlock, resolution/effects patches and game FPS/GPU timing are not implemented. Settings save requests only. The experimental filter can fail or conflict; keep recovery available, never hot-unload, and install only one resident variant.

## v1.0 — First public development release

See [v1.0 release notes](https://github.com/heltindev/XenosBoost360/releases/tag/v1.0).
