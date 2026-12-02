# Xbox 360 DashLaunch resident plugin

## Em palavras simples

“Residente” é a versão do programa preparada para continuar carregada enquanto você troca de jogo. O DashLaunch inicia esse plugin; ele tenta abrir o menu quando você usa o botão Xbox e guarda preferências e registros no HD.

Essa base foi compilada, mas ainda precisa ser testada no console. Ela ainda não processa a imagem dos jogos nem aumenta FPS. Para copiar os arquivos e preparar um teste, use o [guia de instalação](INSTALL-DASHLAUNCH.md).

As seções seguintes explicam as tarefas em segundo plano e outros detalhes de programação. As siglas estão no [glossário](GLOSSARIO.md).

This is a native PowerPC system DLL for a real Xbox 360 RGH/JTAG console.
Target kernel: 2.0.17559.0. Current image base: 0x91C00000.
Build and Retail/unencrypted format checks pass locally. Hardware operation remains unverified.

## Startup and storage

DashLaunch calls the DLL entry point, which creates a low-priority system worker.
The kernel ExCreateThread suspended flag is 0x1, not Win32 CREATE_SUSPENDED (0x4).
The worker waits for initialization, verifies the target kernel and mounts a private global XB360Hdd alias for the internal HDD.
It never replaces the dashboard's Hdd mapping.
It creates XenosBoost360 and Titles folders on that HDD and creates default settings only when missing.
There is no diagnostics.enable requirement. XenosBoost360.disable requests worker exit.

## Native UI dispatch

XNotify* and the native message box run on short title-execution threads, not on the system worker.
The worker waits for loader state 5 and a stable title before dispatch.
Kernel thread objects remain referenced until signaled; a job's payload is never reused while its thread is running.
The UI thread rechecks process type, loader state and Title ID.
Results from cancelled/killed threads or changed titles are discarded.

The automatic loading toast distinguishes plugin loading from AA activation.
Game AA always reports Disabled or Unsupported because there is no renderer.
An "AA active" toast can only be selected after a renderer confirms applied work in the shared state model.

Guide detection uses runtime-resolved XamIsUIActive (748) and XamIsSysUiInvokedByXenonButton (746).
With OpenOnGuide enabled, a Guide opening schedules a native XShowMessageBoxUI modal.
The debounce latch survives the modal's temporary change of UI origin.
This is not an embedded Guide XUI row and does not hook or alter existing Guide resources.
Stacking, routing and visible delivery are untested; failed API calls are logged.

The overview opens Graphics / AA or Performance / FPS. The dialog saves the current Title ID's AA request, filter quality and requested Original / Performance / Quality profile through the system worker.
The performance page also lists planned FPS/resolution/effect options. No game patch is applied; non-Original profiles remain unsupported.
Only the worker accesses configuration/log files. Per-title snapshots fall back to global settings.

## Diagnostics

Title ID polling: 100 ms; heartbeat and metadata: approximately five seconds.
Metadata: execution media ID/raw version/base version, output resolution and available physical memory.
Titles.log includes requested_profile, performance_state (unchanged/unsupported) and game_fps=unknown.
Output resolution is not internal game resolution. Actual game FPS, GPU cost, game names, temperatures and crash dumps are unavailable.

Hdd:/XenosBoost360 contains:
- Plugin.log / Plugin.previous.log: startup, Guide detection, UI failures and notification requests.
- XenosBoost360.log / XenosBoost360.previous.log: structured session and state events.
- Titles.log / Titles.previous.log: title metadata and requested settings.
- XenosBoost360.ini and optional Titles/XXXXXXXX.ini profiles.

Each log stream rotates at 1 MiB. No network transmission.

## Lifetime

Boot-resident only; dynamic unload is unsupported, especially while a native UI job is active.
A disable marker stops the worker but does not unload the image.
Remove the DashLaunch entry and reboot for unloading.
Base-address coexistence, global storage mapping, title switches, Guide routing, native notifications and long sessions still need console tests.

See [installation](INSTALL-DASHLAUNCH.md), [research references](RESEARCH.md) and [configuration](CONFIGURATION.md).
