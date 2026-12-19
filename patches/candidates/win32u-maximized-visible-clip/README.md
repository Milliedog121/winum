# Maximized Inventor stays on its monitor and remains draggable

Candidate patch series, kept outside `patches/series`. Validated by hand with
Inventor 2027 on KDE Plasma 6, Xwayland, a 3840×2160 primary monitor and a
portrait monitor to its right. Cross review, CI and the maintainer's L4 are
still open.

<!-- winum-test: l3-only: X window geometry, shapes and window-manager behaviour have no Windows counterpart -->

## Observed issues

- When Inventor maximized its own framed window, its sizing borders extended
  past the primary monitor. KWin kept the X window maximized but aligned the
  extra pixels to the screen edge, exposing a narrow strip on the neighbouring
  monitor.
- Inventor also kept a window region at its old restored size after
  maximizing, so the monitor-sized X window showed only part of the program.
- A maximized client frame hidden from KWin prevented dragging the title to
  restore the window.
- With v2 of the win32u patch, selecting anything in Inventor made the lower
  part of the 3D view flash grey for a moment (fixed in v3, below).

## Patches (`series`)

1. `server-surface-region-without-window-region.patch`: `get_window_region`
   with `surface = 2` returns the surface region (visible rect minus children
   that draw themselves) without the window region; 0 and 1 are unchanged.
2. `win32u-maximized-visible-clip.patch`: clips a maximized window's visible
   rect to its monitor's work area; while it is maximized its surface gets no
   shape, and its clip comes from the server's region without the window
   region.
3. `winex11-maximized-config-and-shape.patch`: keeps a same-monitor maximized
   window's origin stable while accepting its new size, and resets a stale X
   bounding shape on maximize. KWin's own decorations stay enabled, which gives
   a real draggable title bar.

Earlier files are in `docs/archive/candidates/win32u-maximized-visible-clip-v2/`
(the four patches of v2; they did not apply to a clean tree with `--fuzz=0`,
one had a wrong hunk header) and in the git history
(`winex11-decorations-self-drawn-frame.patch` of v1, which hid KWin's title
bar and left Inventor's title row undraggable).

## v3 (2026-12-20): grey flash on selection

Seen as: in maximized Inventor (Graphics driver DirectX 11), every selection
turned the lower part of the 3D view flat grey for about half a second.

Found by sampling pixels of Inventor's X window every ~20 ms (python-xlib
`GetImage`) while selecting a part: the three points in the lower part of the
view turned the same flat (48,55,68) for 60-90 ms, the point near the top of
the view and the ribbon/browser did not, and no other window mapped at that
time. v2 called `window_surface_set_clip( surface, 0 )` for maximized windows
to get rid of the stale region; that also dropped the clip around the 3D view
(a child that presents through Vulkan, not through the window surface). A
selection repaints a browser row and the status bar; the flush of their
bounding rectangle then copied the surface's stale background over the lower
part of the view until Inventor rendered the next frame.

v3 keeps the stale shape out but takes the surface clip from the server's
surface region without the window region (patch 1).

A stand-in with an OpenGL child (`glflash.c`, not committed) did not flash
with v2 either: Wine composites GL frames into the window surface, Vulkan
presents do not, so the reproducer needs a Vulkan child.

## Validation

| Level | Result | Date |
| --- | --- | --- |
| L0 | the three patches apply to the official 11.23 tarball + `patches/series` of winum-11.23-1 with `--fuzz=0`; built locally (clang PE) together with other local candidates - CI build pending | 2026-12-20 |
| L1 | l3-only (see above) | - |
| L2 | v1 (clip only): user32 `win` paired without new failures; v2/v3 not run | 2026-12-16 |
| L3 | v1 reproducer `docs/wine-repro/win32u-maximized-visible-clip/` (self-drawn-frame window that places its maximized rect itself) | 2026-12-16 |
| L4 | v2 by hand (no model open): maximized Inventor filled the primary monitor without spilling onto the portrait monitor; dragging the title bar restored and moved it; maximizing again filled the monitor (X bounding shape 3840×2058); dragging restored it again. v3: the user confirmed the grey flash is gone, Inventor 2027.2, DirectX 11 (DXVK), NVIDIA | 2026-12-16, 2026-12-20 |
| Cross review | pending (second assistant) | - |
