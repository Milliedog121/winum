#!/bin/bash
# Hidden KWin with Xwayland on the Intel iGPU, for Wine tests (never the real desktop).
set -euo pipefail
SOCK=inv-test; RUN=${XDG_RUNTIME_DIR}/inv-test.run
case "${1:-}" in
start)
    mkdir -p "$RUN/config"; ig=""; igpci=""
    for d in /sys/class/drm/card[0-9]*; do case "$d" in *-*) continue ;; esac
        [ "$(cat "$d/device/vendor" 2>/dev/null)" = 0x8086 ] && ig="/dev/dri/${d##*/}" && igpci=$(basename "$(readlink -f "$d/device")"); done
    export __EGL_VENDOR_LIBRARY_FILENAMES=/usr/share/glvnd/egl_vendor.d/50_mesa.json __GLX_VENDOR_LIBRARY_NAME=mesa
    export __NV_PRIME_RENDER_OFFLOAD=0 DRI_PRIME="pci-${igpci//[:.]/_}" VK_DRIVER_FILES=/usr/share/vulkan/icd.d/intel_icd.json
    [ -n "$ig" ] && export KWIN_DRM_DEVICES="$ig"
    ls /tmp/.X11-unix > "$RUN/x-before"
    setsid dbus-run-session -- bash -c 'echo "$DBUS_SESSION_BUS_ADDRESS" > "'"$RUN"'/bus"; export XDG_CONFIG_HOME="'"$RUN"'/config"
        exec kwin_wayland --no-lockscreen --virtual --xwayland --socket '"$SOCK"' --width 2560 --height 1440 --scale 1.5 --output-count ${OUTPUTS:-1} 2>"'"$RUN"'/kwin.log"' >/dev/null 2>&1 < /dev/null &
    for i in $(seq 100); do [ -S "${XDG_RUNTIME_DIR}/$SOCK" ] && break; sleep 0.1; done; sleep 2
    comm -13 "$RUN/x-before" <(ls /tmp/.X11-unix) | sed 's/^X/:/' > "$RUN/display"; echo "display=$(head -1 "$RUN/display")" ;;
stop) pkill -f "kwin_wayland.*--socket $SOCK" || true ;;
esac
