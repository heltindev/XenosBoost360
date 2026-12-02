# Roadmap

- [x] Define Guide settings and native notification requirements.
- [x] Implement portable requested/applied state model.
- [x] Run portable unit tests (Visual Studio 2010 x86; passed).
- [ ] Build standalone Xbox 360 shader demo and validate A/B images on hardware.
- [ ] Measure GPU cost and inspect resolve/presentation paths.
- [ ] Implement a verified title-specific render adapter; default to bypass.
- [ ] Verify Guide XUI lifecycle and add a non-destructive settings entry.
- [ ] Verify native notification ABI and eligible UI thread on target kernel.
- [ ] Implement persistent configuration and recovery.
- [ ] Test game transitions, Guide reopening and coexistence with other plugins.
- [ ] Validate offline on real hardware before releasing any XEX.

- [x] Implement portable title diagnostics and bounded log rotation.
- [x] Run diagnostics tests (VS2010 x86) and compile-check Xbox title probe (Xbox SDK PowerPC; object only).
- [ ] Integrate diagnostics worker, storage and real title lifecycle events on Xbox 360.
- [ ] Connect verified renderer metrics and game metadata to diagnostics.

- [x] Implement and compile standalone directional FXAA-style shader and Direct3D demo (XDK 21256).
- [x] Build and inspect standalone XEX title module (not a plugin).
- [x] Compile optional experimental native notification call in demo; hardware delivery unverified.
- [ ] Validate demo on real console, including optional native notification ABI.
- [ ] Validate submitted-frame count, memory query and local log storage on real console.

- [x] Compile a distinct system DLL candidate with a gated title diagnostics worker (XDK 21256; encrypted SDK output only).
- [x] Compile a texture-sampling directional AA filter and two-pass standalone Direct3D resolve path.
- [x] Compile native XShowMessageBoxUI settings dialog in demo (Y button; not Guide integration).
- [x] Compile resident execution ID, video output mode and memory telemetry queries; hardware unverified.
- [ ] Verify resident image format conversion and base address compatibility, worker lifecycle and safe loading on hardware.
- [ ] Validate actual resolve, native dialog and notification delivery on console.
- [ ] Integrate game framebuffer and GPU timing; add Guide menu and verified title names and temperatures.
