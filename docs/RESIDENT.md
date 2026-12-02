# Resident diagnostics candidate

Build with `./build_resident.ps1` using a legally obtained Xbox 360 SDK. Output: `Release/Resident/XenosAA.xex`. This is a separate DLL image, not the standalone demo.

## Verified locally
- XDK 21256 compiler and linker succeeded.
- SDK dumper identified DLL module (flags 0xA), 4 KB pages, image base 0x91C00000, file size 69632 bytes.
- The XEX is encrypted SDK output. No retail conversion was performed; no xextool was found in the checked locations.
- The texture shader and updated standalone demo also compiled.

## Do not install as a boot plugin yet
This image has not been loaded on a real console. The base address is an experimental build choice, not checked against the user's other plugins. The resident worker is not designed for dynamic unload; its lifetime must be tested. Do not enable automatic loading until the format, address, storage mapping and worker lifecycle are verified. No NAND changes or game patches are implemented.

The worker checks for `Hdd:\XenosAA\diagnostics.enable` and kernel 2.0.17559 before polling title IDs. Removing the marker requests worker exit. It requires an existing writable folder and HDD mount. The marker is an opt-in safeguard, not proof of safe loading.

## Diagnostics
The worker is designed to poll every 500 ms, log title changes, and write heartbeat and metadata approximately every five seconds. It records title ID, execution ID media/version/base version (raw values, not an inferred TU number), output width and height (not internal render resolution), available physical memory and uptime. A title may change before metadata becomes available; the worker checks ID consistency. Game names, temperatures, actual FPS, internal resolution, GPU timing and crash dumps are not implemented.

Log destinations: XenosAA.log, XenosAA.previous.log, Titles.log, Titles.previous.log (1 MiB rotation per stream). No network transmission.

## References
- https://github.com/bobber360/XPatch360 (system DLL build structure and title worker research)
- https://github.com/xenia-project/xenia/blob/master/src/xenia/kernel/xam/xam_table.inc (title and execution ID ordinals)
- https://github.com/xenia-project/xenia/blob/master/src/xenia/kernel/xboxkrnl/xboxkrnl_table.inc (kernel export ordinals)
- https://github.com/SGCSam/XUIHelper (Guide resource research; no integration yet)

No binaries or SDK files are published.
