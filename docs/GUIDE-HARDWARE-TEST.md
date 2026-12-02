# Guide hardware test batch (pending)

Use a recovery-capable console and keep the original launch configuration. Experimental XEX is not release-ready. Test on 17559 RGH/JTAG and ABadAvatar/Bad Update separately. No hot unload. Keep a backup and remove plugin from loader on failure.

- [ ] Boot without GodStix. Open Guide, navigate to Media, verify row once and no changes to stock rows.
- [ ] Navigate Up/Down into and out of the row; select it with A. Verify overview opens only once.
- [ ] Press B on the overview; no changes should be saved. Reopen Guide, verify focus and repeat A/B.
- [ ] Change a setting with A, confirm only intended profile changes; B must not save a change.
- [ ] Close Guide, reopen ten times, switch titles and repeat. Confirm no stale rows, duplicate dialogs or freezes.
- [ ] Repeat with GodStix enabled. If absent or conflicting, stop and collect logs; do not overwrite its controls.
- [ ] Repeat HDD and USB configurations; confirm launch notification and report export.
- [ ] Test recovery: create GuideAuto.disable before reboot to select fallback; remove experimental module from loader and reboot if Guide is unstable.

Collect Plugin.log, Titles.log, Fault.log and Report.txt where available, kernel version, loader type, GodStix version, and a photo of Media. Record actual results independently; automated desktop suites do not prove native controller behavior.
