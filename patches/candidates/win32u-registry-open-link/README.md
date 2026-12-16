# win32u: open an existing link key itself (display links after monitor changes)

Candidate, not in `patches/series`: cross review and the maintainer's L4
are still open.

<!-- winum-test: l3-only: win32u-internal registry helper; the Windows behaviour it follows is already covered by ntdll:reg and advapi32:registry test_symlinks -->

## Problem as the user saw it

Autodesk Inventor 2027.2 on KDE Plasma 6 (three monitors, NVIDIA): after
the monitors went to sleep and woke up, Inventor's window showed a black
block and the desktop through the rest, and it no longer responded. One
thread spun at 100% CPU.

## Cause

- `winedbg` (attach, `bt all`, detach): Inventor's main thread waited in
  `wpfgfx_cor3`; WPF's render thread looped in `wpfgfx_cor3`, calling
  user32/win32u DPI and monitor functions.
- A small program in the same session (`monitors.c`) showed Wine's monitor
  list was inconsistent: the primary monitor was a 1024x768 "WinDisc"
  monitor with handle 0, while `EnumDisplayDevices` listed DISPLAY1-3 as
  attached and every Direct3D 9 adapter reported "WinDisc" with no monitor.
- The registry behind it: the per-output links
  `...\Control\Video\{gpu}\NNNN` still pointed at the keys of output names
  that no longer existed; two outputs led to the same monitor and the
  primary monitor was linked to no output.

`write_source_to_registry()` creates each link with `REG_OPTION_CREATE_LINK`
and, when it exists, opens it with `REG_OPTION_OPEN_LINK` through win32u's
`reg_create_key()`, which passed no object attributes. At the NT level only
`OBJ_OPENLINK` opens a link itself (ntdll's `test_symlinks`: "REG_OPTION_OPEN_LINK
flag doesn't matter"; advapi32's `RegCreateKeyEx` maps the option to the
attribute). So `NtCreateKey` followed the old link, the new
`SymbolicLinkValue` landed in the old target key, and the link never moved.
New RandR output names after a wake (six names in the user's session)
then left outputs and monitors mismatched. Upstream master has the same code.

## Fix

`reg_create_key()` sets `OBJ_OPENLINK` when the options contain
`REG_OPTION_OPEN_LINK` (not for the intermediate keys it creates on the
way), as `RegCreateKeyEx` does.

## Reproducer

`docs/wine-repro/win32u-registry-open-link/`: `relink-test.sh RUNTIME`
switches the primary output of a hidden two-output KWin off and on while
Wine runs, then prints where the links point (`linktargets.c`).

| Runtime | Link 0001 after the primary came back |
| --- | --- |
| winum-11.23-1 (+ setredraw candidate) | still the old, gone output (`0424`, new one `0426`) |
| + this candidate | the new output (`0428`) |

## Validation

| Level | Result | Date |
| --- | --- | --- |
| L0 | official `wine-11.23.tar.xz` + `patches/series` of winum-11.23-1 + this patch, `--fuzz=0`; built locally (clang PE) - CI build pending | 2026-12-16 |
| L1 | l3-only: the change is inside win32u's registry helper; the NT semantics it follows are measured by ntdll's and advapi32's `test_symlinks` | - |
| L2 | user32 `sysparams` 0 failures on both sides; user32 `monitor`: the same 30 mode-change failures on both sides (the hidden Xwayland output cannot change modes) | 2026-12-16 |
| L3 | `relink-test.sh`, paired, see above | 2026-12-16 |
| L4 | the user's live, frozen Inventor 2027.2 session (DirectX 12, NVIDIA): a display rebuild (`dispchanged.c`) with the old win32u left "WinDisc"; with this one DISPLAY1 came back at 3840x2160 and Inventor's UI thread answered again. Maintainer's smoke test pending | 2026-12-16 |
| L5 | - | - |
| Cross review | pending (second assistant) | - |
