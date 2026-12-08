#!/usr/bin/env bash
# Auto-start idk-wall-auto and idk-shell once dwl + Xwayland are ready
(
  export XDG_RUNTIME_DIR="${XDG_RUNTIME_DIR:-/run/user/$(id -u)}"
  for _ in $(seq 1 40); do
    if [ -S "$XDG_RUNTIME_DIR/wayland-0" ]; then
      export WAYLAND_DISPLAY=wayland-0
      # Wait briefly for Xwayland socket & dwl-session-master (which spawns swaybg)
      for _ in $(seq 1 20); do
        xsock=$(ls /tmp/.X11-unix/X* 2>/dev/null | head -n 1)
        if [ -n "$xsock" ]; then
          export DISPLAY=":${xsock##*X}"
          break
        fi
        sleep 0.2
      done
      export DISPLAY="${DISPLAY:-:1}"
      sleep 1.2
      $HOME/.local/bin/idk-wall-auto >/tmp/idk-wall-auto.log 2>&1 &
      pkill -x idk-shell 2>/dev/null || true
      exec $HOME/.local/bin/idk-shell >/tmp/idk-shell.log 2>&1
    fi
    sleep 0.2
  done
) &

exec /usr/local/bin/dwl-session-master "$@"
