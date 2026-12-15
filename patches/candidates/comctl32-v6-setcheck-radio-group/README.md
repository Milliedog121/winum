# BM_SETCHECK leaves the other auto radio buttons alone (comctl32 v6)

Candidate, not in `patches/series`: its Windows values (L1) and the cross
review are still open.

## Problem as the user saw it

Autodesk Inventor 2027.2, assembly, Constrain: the Place Constraint dialog
opens with Type "Mate" but Solution "Flush" selected, every time. On
Windows it opens on Mate/Mate; the user had to click Mate for each
constraint.

## Cause

Reading the open dialog's buttons from outside (`BM_GETCHECK`, styles):
the Solution buttons "Mate" (3806) and "Flush" (3803) are auto radio
buttons in one `WS_GROUP` group together with the hidden options of the
other constraint types ("Mate Opposed", "Directed", "Inside", "Opposed",
"Forward", ...). After the dialog opened, "Mate Opposed" (hidden) and
"Flush" were checked and "Mate" was not.

comctl32 v6's `BM_SETCHECK` called `BUTTON_CheckAutoRadioButton()` for an
auto radio button it checked, which unchecks every visible auto radio
button of the group. So when Inventor set the hidden "Mate Opposed", Wine
unchecked the Solution "Mate", and the dialog ended on Flush. Wine's
user32 buttons do not do this: user32's `test_autoradio_BM_CLICK`, which
passes on Windows, shows that `BM_SETCHECK` checks only its own button and
only a click unchecks the rest of the group. Upstream master still has the
call in `dlls/comctl32_v6/button.c`.

## Fix

Move `BUTTON_CheckAutoRadioButton()` from `BM_SETCHECK` to the click path
(`WM_LBUTTONUP` of an auto radio button, which `BM_CLICK` goes through as
well), as in user32. `BM_SETCHECK` still sets or clears `WS_TABSTOP`.

## Wine test

`dlls/comctl32/tests/button.c`, `test_autoradio_group`: three visible auto
radio buttons in one group and a hidden one; `BM_SETCHECK` on two of them
and on the hidden one leaves the others checked; `BM_CLICK` on the third
unchecks the first two. The expected values follow user32's measured test;
comctl32 v6 on Windows is **not measured yet** (L1).

## Validation

| Level | Result | Date |
| --- | --- | --- |
| L0 | official `wine-11.23.tar.xz` + `patches/series` of winum-11.23-1 + this patch, `--fuzz=0`; built x86_64 and i386 locally with clang as the PE compiler - CI build pending | 2026-12-15 |
| L1 | pending: comctl32 `button` test on the offline Windows 10 VM | - |
| L2 | comctl32 tests, paired (winum-11.23-1 vs + candidate): `button` 3 failures without (the new checks) and 0 with; `propsheet`, `taskdialog`, `misc`, `listview`, `toolbar` 0 failures on both sides | 2026-12-15 |
| L4 | Inventor 2027.2 (Graphics driver DirectX 12), user's own installation with this patch and `win32u-setredraw-show-repaint`: Place Constraint opens on Mate/Mate (`BM_GETCHECK`: Solution Mate 1, Flush 0), was Mate/Flush before. Maintainer's smoke test pending | 2026-12-15 |
| L5 | - | - |
| Cross review | pending (second assistant) | - |
