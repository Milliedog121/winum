import sys
from Xlib import display, X
d = display.Display(sys.argv[1]); r = d.screen().root
CL = d.intern_atom('_NET_CLIENT_LIST'); NAME = d.intern_atom('_NET_WM_NAME'); UTF8 = d.intern_atom('UTF8_STRING')
for wid in r.get_full_property(CL, X.AnyPropertyType).value:
    w = d.create_resource_object('window', wid); n = w.get_full_property(NAME, UTF8)
    if n and n.value.decode() == sys.argv[2]:
        g = w.get_geometry(); t = w.translate_coords(r, 0, 0); print(f'X window {g.width}x{g.height} at {-t.x},{-t.y}')
