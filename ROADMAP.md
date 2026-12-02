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
