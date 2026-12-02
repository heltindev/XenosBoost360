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
A visible native row opens XenosBoost360 settings without breaking navigation or other plugins. Confirm with real-console evidence. The existing Guide-triggered modal is not equivalent. No fix, binary change or new release is claimed by this note.
