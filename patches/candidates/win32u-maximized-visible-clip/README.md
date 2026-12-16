# Maximized windows stay on their monitor

Candidate (two patches, `series`), not in `patches/series`. **Not ready: it
failed its L4 in Inventor (2026-12-16, see L4 below) and was taken out of
the user's runtime again.**

<!-- winum-test: l3-only: X window geometry and window-manager decorations have no Windows counterpart; reproducer in docs/wine-repro/win32u-maximized-visible-clip -->

## Problem as the user saw it

Autodesk Inventor 2027 maximized on the primary monitor (KDE Plasma 6,
Xwayland, scale 1.5, a portrait monitor to the right): while Inventor had
the focus, a thin strip of it showed on the edge of the portrait monitor.

## Cause

Inventor's window: maximized, own frame (client area reaches into the
title area), window rect (0,-10)-(3850,2100) on a 3840x2100 work area; its X
window 3850x2110 at 10 pixels above the work area, `_NET_WM_STATE_MAXIMIZED`,
no decorations. Inventor places its maximized window itself with the sizing
borders outside the work area, as Windows' own maximize does. win32u's
`get_visible_rect()` returns the whole window rect for a self-drawn frame,
so winex11 asked KWin for the oversized geometry; KWin kept it maximized
but aligned it left and bottom, and 10 pixels (border plus client area)
ended on the neighbouring monitor. Wine's own maximize of the same kind of
window comes out at the work area, an application that places the window
itself does not.

## Fix

1. `win32u-maximized-visible-clip.patch`: the visible rect of a maximized
   top-level window is clipped to its monitor's work area; window and client
   rects are unchanged.
2. `winex11-decorations-self-drawn-frame.patch`: winex11 decided "the window
   manager draws the frame" from "visible rect differs from window rect";
   with the clip that turned decorations on, KWin added a title bar and the
   window crept down on every configure. A client rect reaching outside the
   visible rect now counts as a self-drawn frame.

## Why it failed in Inventor (next steps)

Inventor maximizes while it still has a normal caption: Wine asks for
decorations, KWin places the maximized client below its title bar (42
pixels at scale 1.5), and only then does Inventor switch to its own frame.
With the clipped visible rect the window/visible offset depends on where
the window is, and a configure from that decorated phase moved the window
rect down for good. The test window maximizes after its frame is set and
does not see this. A fix has to keep the X geometry of a maximized window
at the work area across decoration changes (winex11 configure handling),
not only clip the visible rect; reproduce it by turning the self-drawn
frame on after maximizing.

## Reproducer

`docs/wine-repro/win32u-maximized-visible-clip/`: `maxframe.c` is a window
with a self-drawn frame shown maximized; with `place` it then sets the rect
Windows uses for a maximized window (work area plus sizing borders), like
Inventor; with `restore` it is restored afterwards. `realtest.sh RUNTIME
SECONDS [place|restore]` runs it in a throwaway prefix on the desktop and
prints the X window geometry (`xgeom.py`).

| Runtime (KDE Plasma 6, work area 3840x2100 at y=360) | normal | place | restore |
| --- | --- | --- | --- |
| winum-11.23-1 + earlier candidates | 3840x2100 at 0,360 | 3848x2108 at 0,352 (spills right and up) | - |
| + clip only | 3840x2058 at 0,402 (title bar, creeps down) | same | - |
| + clip and decorations | 3840x2100 at 0,360, window (-4,-4)-(3844,2104) | same | 800x600 at its old place |

## Validation

| Level | Result | Date |
| --- | --- | --- |
| L0 | both patches on the official 11.23 tarball + `patches/series` of winum-11.23-1, `--fuzz=0`; built locally - CI build pending | 2026-12-16 |
| L1 | l3-only (X11 geometry and decorations) | - |
| L2 | user32 `win`, paired: no new failures (10 without, 8 with: two flaky hit-test checks) | 2026-12-16 |
| L3 | reproducer table above, on the user's KDE Plasma 6 desktop | 2026-12-16 |
| L4 | **failed**, Inventor 2027.2: the strip was gone, but Inventor came up 42 px too low (X window 3840x2058 at the work area's top + 42, window rect (-5,42)-(3845,2105)), its own title row hidden above the screen; restore and maximize did not move it back | 2026-12-16 |
| Cross review | pending (second assistant) | - |
