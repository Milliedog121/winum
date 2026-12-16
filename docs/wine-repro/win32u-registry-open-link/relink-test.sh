#!/bin/bash
# relink-test.sh RUNTIME_DIR: primary monitor off/on on the hidden KWin; show where Wine's output links point.
H=$(dirname $0); RUN=$XDG_RUNTIME_DIR/inv-test.run; export WINUM_DIR=$1
kd() { DBUS_SESSION_BUS_ADDRESS=$(cat $RUN/bus) WAYLAND_DISPLAY=inv-test kscreen-doctor "$@" >/dev/null 2>&1; }
links() { WINEDEBUG=-all $H/pw wine $(dirname $0)/linktargets.exe 2>/dev/null | tr '\n' ' '; echo; }
srcs() { WINEDEBUG=-all $H/pw wine reg query 'HKLM\System\CurrentControlSet\Hardware Profiles\Current\System\CurrentControlSet\Control\Video' /s 2>/dev/null | tr -d '\r' | grep -o 'Sources\\[0-9a-f]*$' | tr '\n' ' '; echo; }
WINEDEBUG=-all $H/pw wineserver -k 2>/dev/null; sleep 1; kd output.Virtual-0.enable output.Virtual-1.enable; sleep 2
(WINEDEBUG=-all setsid $H/pw wine notepad >/dev/null 2>&1 &); sleep 6
echo "start:   links $(links)"
kd output.Virtual-0.disable; sleep 4; kd output.Virtual-0.enable; sleep 5
echo "after:   links $(links)"; echo "keys:    $(srcs)"
WINEDEBUG=-all $H/pw wineserver -k 2>/dev/null
