# Xbox Guide visibility — user-reported issue

Date: 2026-12-02. Status: open. Priority: high for usability; diagnose immediately, implement after confirming native UI lifecycle.

## Evidence
The user reported that XenosBoost360 did not appear in the Xbox 360 Guide. Their supplied photo shows the Portuguese Media blade with a selectable green-highlighted "GodStix Tools: conectado" row. No XenosBoost360 row is visible on that blade. This does not establish whether the resident loaded, whether a modal appeared, or whether another blade contains an entry. The installed binary version and logs have not been confirmed.

## Expected behavior
Press the center Xbox button. A persistent selectable "XenosBoost360" entry should appear in an appropriate native Guide blade. A opens its settings; B returns to original navigation. Keep GodStix and other stock/plugin entries intact. Use English plugin labels even on a Portuguese dashboard. Show actual applied/unsupported state honestly.

## Implementation and verification
1. Verify installed resident XEX, DashLaunch slot, kernel, startup notification and startup logs. Collect Report.txt if available.
2. Check Guide event detection, title thread dispatch and modal return codes separately; add bounded debug records if needed.
3. Research a verified XUI extension point and resource lifecycle on the target kernel. The GodStix photo is a user-experience reference, not evidence of its internal implementation.
4. Register a distinct entry without replacing other rows. Connect the existing scoped settings editor and ensure focus/back behavior. Retain a safe fallback if unsupported; avoid blind resource patches.
5. Test dashboard and in-game Guide, repeat open/close, title transitions and coexistence with GodStix. Capture screenshots and logs.

## Acceptance
A visible native row opens XenosBoost360 settings without breaking navigation or other plugins. Confirm with real-console evidence. The existing Guide-triggered modal is not equivalent. No native-row fix or new release is claimed by this note.

## Source-level follow-up
The resident now records `guide_native_row_not_registered`, Guide state changes and a read-only environment probe at startup and detected Guide opens. The probe mask (hex) identifies HUD module (01), HUD skin module (02), and named XAM exports XuiCreateObject (04), XuiElementAddChild (08), XuiElementGetChildById (10), XuiSceneCreate (20), XuiSendMessage (40). Export discovery does not establish the UI thread, parent scene, ABI or coexistence. Guide state bits are title running (1), system UI active (2), Guide-button origin (4). Menu dispatch/completion codes are logged separately, and a failed thread dispatch is retried at most once per request. No memory patches, XUI object creation or registration occur.

Public research references: [XAM export catalog](https://github.com/emoose/xbox-reversing/blob/master/x360_imports.py), [Guide resource research](https://github.com/Trinculo54/XB360_DASH). These identify candidate APIs/resources, not a verified insertion point.

Next: build with VS2010/XDK, collect Plugin.log on the real console with GodStix active, identify the Media blade parent scene and verified UI-thread lifecycle, then implement additive registration and activation. Source changes are uncompiled until the XDK machine is available.

## Cross-runtime target and selector fallback

RGH/JTAG and temporary Bad Update/ABadAvatar sessions on 17559 are target environments. The latter requires an already working compatible resident loader each session. Source now supports existing USB storage aliases when HDD is unavailable and a default-focused XenosBoost360 selector before settings. The actual Media blade row and native activation callback remain unimplemented: no verified scene ownership/insertion contract has been established. Do not claim GodStix coexistence or universal console support. Validate both runtime types and HDD/USB independently.

## Native Media bridge prototype

The SDK-backed bridge creates an XuiButton named XenosBoost360Entry in a caller-owned Tab3 scene using XAM exports. It consumes only its own XN_PRESS and posts a title-epoch request to the resident's existing settings worker. The host must provide a verified vacant rectangle, native visual, focus navigation, scene creation/destruction notifications and normal notify forwarding. Exports: XenosBoostGuideAttach, XenosBoostGuideNotify, XenosBoostGuideDetach. There is intentionally no automatic hook or registration in stock HUD yet. This is a partial implementation, not a visible row on a stock Guide. GuideMain.xur Media Tab3 evidence: https://github.com/Trinculo54/XB360_DASH/blob/main/XURs/guide_build.py . Verify exports, XUI visual, layout, event delivery and coexistence on hardware before enabling a host integration.

Build result: commit c0bdf2d compiled and all six pre-existing portable suites passed, but ImageXex warned IM1034 (missing export container for system module) and IM1040 (final image may not run properly). The default build now omits the experimental exports; build_resident.ps1 -ExperimentalGuideBridge explicitly generates a separate research image. Do not install the experimental binary until export-container and host lifecycle issues are resolved. The ordinary image still has the native selector fallback, not a stock Media entry.

## Export container and scene-ready prototype

The experimental build now uses config/resident-guide.xml with an explicit exportcontainer name matching XenosBoost360.xex. A local probe eliminated IM1034/IM1040; the build checks for those warnings. The new XenosBoostGuideSceneReady function resolves Tabscene/Tab3/btnPlaylist and finds an unoccupied row with bounded geometry checks. The bridge checks reciprocal Up/Down navigation before accepting attachment; no stock links are rewritten. A failed fit or focus check skips registration. The stock HUD still needs a verified scene lifecycle/event adapter; this callback is not installed automatically by the resident. Portable geometry tests are not physical controller validation.

Local validation at `cb1cdd7`: experimental SDK XEX built without IM1034/IM1040, import library contains all four bridge symbols, seven desktop suites passed, and the normal Retail DLL passed format inspection. Experimental SDK image SHA-256: `4A14A5D0E98DB00BD3860D0EADF5943016387AE313B25F051210AE2803799324`. No console execution or actual controller test was performed. The scene-ready function remains host-driven; do not treat this image as an automatically registered stock Guide extension.

## Experimental automatic host (next hardware batch)

Experimental build installs the SDK Xam XuiSetMessageFilter once from the resident worker, chains any previous filter and observes focus notifications for a structurally verified Media Tab3, reads the playlist control's Visual property and calls SceneReady. It consumes only the plugin's own XN_PRESS and forgets scene handles on destruction. The normal build does not install the filter. In the experimental image the automatic selector fallback is suppressed while the filter is installed, so it cannot prevent navigating to Media. Create GuideAuto.disable in the selected XenosBoost360 storage directory before boot to use the old selector instead. No NAND changes or hardcoded HUD addresses. Filter context, return semantics, reentrancy, layout, coexistence and real delivery remain unverified; do not hot unload the plugin. If the filter faults, the resident requests fallback and logs the error. Plugin.log guide_auto_event codes: 2 attach success; 3 own press; 4 scene forgotten; FFFFFFFF visual missing; FFFFFFFE attach refused; FFFFFFFD exception. A/B policy now ignores cancellation, invalid button indexes and stale titles. Actual controller test is deferred at user request.

A filter exception permanently disables our observation for the current boot, and a pending native press is cancelled if the Guide closes before dispatch. The previous filter remains chained; do not unload the experimental DLL while the filter may reference it.

## Owner test evidence and native host integration gate

The supplied Boot(2).log matches test.1, not test.2: Guide flags 3 at 149845 ms, then 0 at 160038 ms, dashboard title FFFE07D1, title-thread result 0, XShowMessageBoxUI return 997 (ERROR_IO_PENDING), overlapped result 996 (ERROR_IO_INCOMPLETE). Neither a permanent row nor the newer notification/chord path was executed in this log. The owner reports those UI features still fail. Do not substitute another shortcut for the requested native row.

The new XenosBoostGuideOnSceneCreated export accepts only GuideMain.xur on the owning UI thread after original scene creation and visual initialization, discovers the Media parent/anchor, reads its visual, and calls the bounded registration routine. Button text is applied after insertion and a failed rollback retains the child handle to prevent duplication. Native stage/HRESULT diagnostics distinguish scene/geometry/attachment/text/navigation failure. The automatic global filter is now opt-in via GuideAuto.enable and still not validated. A real stock HUD import/callback adapter remains missing. Do not distribute the experimental build as a working row or patch hardcoded HUD addresses.

Required evidence: the exact user-owned hud.xex and, if present, huduiskin.xex and xam.xex from the console's Flash: directory (read-only copy; never modify Flash), dashboard/kernel version, loader type, and whether GodStix is enabled. Put copies in a local directory outside the repository. Run tools/inspect_hud.ps1 -HudDirectory <local-directory> -XexTool <local-XexTool.exe> to generate hashes and module/import inspection files. Do not commit or publish the proprietary input files. This identifies the actual HUD build before designing a verified scene creation/event adapter. No automatic stock hook is claimed.
