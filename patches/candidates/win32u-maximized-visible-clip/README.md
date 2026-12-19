# Maximized Inventor stays on its monitor and remains draggable

Candidate patch series for the local Wine 11.23 runtime. It is kept outside
`patches/series` and was manually validated with Inventor 2027 on KDE Plasma 6,
Xwayland, with a 3840×2160 primary monitor and a portrait monitor to its right.

## Observed issue

When Inventor maximized its own framed window, its sizing borders extended past
the primary monitor. KWin kept the X window maximized but aligned the extra
pixels to the screen edge, exposing a narrow strip on the neighboring monitor.
Inventor also kept a window region at its old restored size after maximizing,
so the monitor-sized X window displayed only part of the application. A
maximized client frame hidden from KWin also prevented dragging the title to
restore the window.

## Fixes

1. `win32u-maximized-visible-clip.patch` clips a maximized window's visible
   rectangle to that monitor's work area.
2. `win32u-maximized-clear-stale-region.patch` clears the old surface shape and
   clip while the window is maximized.
3. `winex11-maximized-ignore-wm-config.patch` keeps a same-monitor maximized
   window's origin stable while accepting its new size.
4. `winex11-reset-maximized-shape.patch` clears the stale X bounding shape on
   maximize. Native KWin decorations stay enabled, providing a real draggable
   title bar.

The former `winex11-decorations-self-drawn-frame.patch` hid KWin's title bar.
That approach made Inventor's title row undraggable and is no longer in `series`.

## Manual validation

On the user's desktop, with no model file open:

- maximized Inventor occupied the full primary monitor and did not spill onto
the portrait monitor;
- dragging the title bar restored and moved the window;
- maximizing again filled the monitor, and the X bounding shape measured
  3840×2058;
- dragging the title bar restored it again.

The manual checks used the isolated `runtime-maxclip2` Wine build. Automated
Wine test suites and CI have not been run for this final candidate.
