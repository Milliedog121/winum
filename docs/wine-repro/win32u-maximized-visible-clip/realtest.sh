#!/bin/bash
# realtest.sh RUNTIME SECONDS: run maxframe.exe on the REAL desktop (:0) in the throwaway prefix and print X geometry.
export WINEPREFIX=$HOME/.cache/inv-bugtest/plain WINUM_DIR=$1; export PATH=$WINUM_DIR/bin:/usr/bin:/bin DISPLAY=:0 WINEDEBUG=${WINEDEBUG:--all}
unset WAYLAND_DISPLAY
wineserver -k 2>/dev/null; sleep 1
(wine $(dirname $0)/maxframe.exe $2 $3 > /tmp/claude-1000/maxframe.out 2>${TRACE:-/dev/null} &)
sleep $(( $2 + ${EXTRA:-0} - 1 )); python3 -I $(dirname $0)/xgeom.py :0 "Claude test - closes by itself"; sleep 2; cat /tmp/claude-1000/maxframe.out; wineserver -k 2>/dev/null
