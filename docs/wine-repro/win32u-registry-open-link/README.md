# Display links after a monitor change (win32u-registry-open-link)

Original AI-assisted (Claude), LGPL-2.1-or-later.

- `nested-x.sh start` (with `OUTPUTS=2`): a hidden KWin with Xwayland on the
  Intel iGPU; `pw CMD`: runs CMD in a throwaway prefix on it.
- `relink-test.sh RUNTIME_DIR`: switches the primary output off and on while
  Wine runs and prints where `...\Control\Video\{gpu}\NNNN` points before
  and after (`linktargets.c`, build it next to the script as `linktargets.exe`).
- `monitors.c`: what `GetSystemMetrics(SM_CMONITORS)`, `EnumDisplayMonitors`,
  `EnumDisplayDevices` and Direct3D 9 report - shows the "WinDisc" ghost.
- `dispchanged.c 6`: asks win32u to rebuild the display list
  (`NtUserCallNoParam_DisplayModeChanged`), as winex11 does on RandR events.

Build: `x86_64-w64-mingw32-gcc -municode -o X.exe X.c -luser32 -ladvapi32 -ld3d9 -lwin32u`
(or Wine's winegcc). Results are in the candidate's README.
