# 📖 Glossary

| Term | Meaning in this project |
| --- | --- |
| Plugin / resident | A background program loaded by DashLaunch and intended to remain available across title launches. |
| RGH/JTAG | Console modifications required to run this plugin. |
| DashLaunch | The loader used to register the resident XEX in an existing plugin slot. |
| Dashboard / Guide | The console's home interface / system UI opened with the central Xbox button. |
| XEX / INI | Xbox 360 executable / text configuration file. Resident and Demo XEXs have different roles. |
| AA | Anti-aliasing: reducing jagged edges and related sampling artifacts. |
| FXAA / SMAA | Image-based AA methods. The current demo uses an original experimental directional FXAA-style filter. |
| MSAA | Multisampling during rendering; it requires compatible targets, depth and resolves. |
| Temporal AA | Uses previous-frame information, with motion/history handling, to improve stability. |
| Alpha-to-coverage | Maps suitable material alpha to multisample coverage; not a final-image toggle. |
| AF / mipmaps | Anisotropic texture filtering / prefiltered texture levels for minification. |
| SSAA / DoF | Supersampling / depth-of-field blur. DoF is an artistic effect, not an AA repair. |
| FPS / frame time / pacing | Frame rate / time between frames / regularity of presentation. The measurement source matters. |
| Output / internal resolution | Video sent to the display / size of the image rendered by a game before scaling. |
| CPU / GPU / RAM / eDRAM | Main processor / graphics processor / system memory / graphics-related embedded memory. |
| Engine / framebuffer / shader | Game rendering system / image memory / GPU program. |
| Render adapter | Code that accesses and processes a supported rendering path correctly. |
| VdSwap | A kernel presentation routine. Inspecting its signature does not capture or filter a frame. |
| Title ID / Media ID / TU | Game identifier / edition identifier / Title Update. Raw execution versions are not a verified TU number. |
| Patch | A change to a specific game's behavior, requiring exact-build validation. |
| Kernel / SDK / XDK | Console system core / development kit used to build native software. |
| Log / report / exception record | Execution record / bounded combined snapshot / best-effort CPU fault details. None is a complete crash dump. |
| SMC | System Management Controller. This build only sends the read-temperature getter, not control commands. |
| Compiled / hardware-validated | Built successfully on a PC / actually tested on the console. These are separate milestones. |
| Unsupported / unknown | Requested functionality is unavailable / no valid measurement or metadata was obtained. |

See the [README](../README.md) and [developer roadmap](../ROADMAP.md).
