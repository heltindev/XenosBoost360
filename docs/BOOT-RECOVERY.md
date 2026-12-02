# v1.1.1 — Boot isolation and diagnostic procedure

The owner reported severe freezes and failure to boot after installing v1.1. The exact variant and failure stage are unknown. Do not reinstall v1.1. Recover the console by disabling/removing the old plugin in the loader configuration; use the loader's recovery method if the dashboard cannot boot. Keep your existing configuration and other plugins intact. Never write NAND or hot-unload a resident DLL.

The v1.1.1 default resident is a deliberately reduced, diagnostic-only candidate. It does not install an XUI filter, open menus, send notifications, query XAM/SMC/title metadata, inspect GPU memory, mount drives or perform continuous polling. Those features remain in the research source, not the published XEX. It creates one system worker, delays disk I/O for 10 seconds, tries existing installation aliases up to three times, writes and flushes bounded checkpoints, then stops after two 15-second checkpoints. No external INI is required.

Install only one plugin in an empty loader slot, after the console boots normally without the old version. The requested installation folder is Hdd1:/APLICATIVOS/XenosBoost360/; DashLaunch may label the same disk Hdd:. Copy XenosBoost360.xex there. Verify the loader path points to that exact file. Back up launch.ini. Do not replace the whole file.

## Logs

- Boot.log in the installation directory (Hdd1 or Hdd alias preferred, existing USB aliases also tried).
- Boot.previous.log preserves the previous boot log when rotation succeeds.
- Early DbgPrint messages record DLL attach, thread creation status and worker entry if a compatible debug listener captures them. Retail systems may not expose them.
- Disk logs cannot record failures before DLL entry, thread creation failure, early hard hangs before storage is accessible, or unavailable drive aliases. A missing log is itself useful but not proof of a particular fault.
- Each checkpoint is flushed; power loss or a hard device/kernel hang can still prevent persistence. Exception code and address are best effort, not a complete crash dump.
- Worker completion means the diagnostic worker finished, not that the dashboard/game is verified.

After a single controlled boot, send Boot.log and Boot.previous.log if present. If the console freezes again, disable the plugin and send the last log; do not keep power cycling with the failing plugin enabled. Record the loader, console model/kernel and whether v1.1 normal or ExperimentalGuide had been installed.

No successful hardware validation has been recorded.

Local build evidence: source `3beb1f3285066b8cae7ec161546d9cf62a4e36b6`, eight portable suites passed, Retail/unencrypted DLL inspection passed, 69,632 bytes, SHA-256 `F38830CDF28B13C7F0EB30E3826DF51A319574C07FFCA99A27F4974785A2D775`.

Owner evidence: v1.1.1 logs show two successful attach/thread/logging sequences, one completed run. A missing menu is intentional in this recovery build. See [menu probe](MENU-PROBE.md) for a separate incremental test.
