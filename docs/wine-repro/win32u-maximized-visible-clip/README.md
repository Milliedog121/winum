# Maximized window geometry (win32u-maximized-visible-clip)

Original AI-assisted (Claude), LGPL-2.1-or-later.

`maxframe.c`: a window with a self-drawn frame, shown maximized; `place` then sets
the Windows-style maximized rect itself (work area plus sizing borders), like
Inventor; `restore` restores it afterwards. `realtest.sh RUNTIME SECONDS [place|restore]`
runs it in a throwaway prefix on the desktop and prints the X window geometry
(`xgeom.py`, python-xlib). Results are in the candidate README.
