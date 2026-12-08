#!/usr/bin/env bash
# idk-artix — One-Command Instant Setup for Fresh Artix Linux (OpenRC) + dwl + idk-shell
# Usage:
#   git clone https://github.com/TruongLangQuan/idk-artix.git && cd idk-artix && ./setup_instant.sh

set -euo pipefail

REPO_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
SRC_DIR="$HOME/src"
BIN_DIR="$HOME/.local/bin"

log()  { printf "\n\033[1;36m[idk-artix]\033[0m %s\n" "$*"; }
warn() { printf "\033[1;33m[warn]\033[0m %s\n" "$*"; }

if [ "$(id -u)" -eq 0 ]; then
  echo "Please run as your normal user (not root). sudo will be requested when needed."
  exit 1
fi

mkdir -p "$SRC_DIR" "$BIN_DIR" "$HOME/.dwl" "$HOME/.config" "$HOME/Videos/Recordings"

log "1/5 Installing core Artix / Wayland / dwl / idk-shell packages..."
PKGS=(
  base-devel git curl pkgconf meson ninja
  wayland wayland-protocols wlroots xorg-xwayland xorg-xhost
  foot wl-clipboard cliphist slurp grim wf-recorder
  wlr-randr wlsunset brightnessctl wireplumber playerctl
  swaybg polkit-kde-agent power-profiles-daemon
  rust go ttf-jetbrains-mono-nerd noto-fonts
)
sudo pacman -Syu --needed --noconfirm "${PKGS[@]}" || warn "Some optional packages skipped; continuing..."

log "2/5 Building & installing idk-shell + idk-shellctl..."
if [ ! -d "$SRC_DIR/idk-shell" ]; then
  git clone --depth 1 https://github.com/TruongLangQuan/idk-shell.git "$SRC_DIR/idk-shell"
else
  (cd "$SRC_DIR/idk-shell" && git pull --ff-only || true)
fi
(
  cd "$SRC_DIR/idk-shell"
  cargo build --release
  install -m 755 target/release/idk-shell "$BIN_DIR/idk-shell"
  cd cli
  go build -o "$BIN_DIR/idk-shellctl" .
)

log "3/5 Building & installing dwl (with 8px gaps, Super+M/N/D/F1, and 120Hz workspace slide animation)..."
if [ ! -d "$SRC_DIR/dwl" ]; then
  git clone --depth 1 https://codeberg.org/dwl/dwl.git "$SRC_DIR/dwl"
fi
sed "s|/home/truonglangquan|$HOME|g" "$REPO_DIR/dotfiles/dwl/config.h" > "$SRC_DIR/dwl/config.h"
if [ -s "$REPO_DIR/dotfiles/dwl/dwl-ws-anim.patch" ]; then
  (cd "$SRC_DIR/dwl" && git apply --check "$REPO_DIR/dotfiles/dwl/dwl-ws-anim.patch" 2>/dev/null && git apply "$REPO_DIR/dotfiles/dwl/dwl-ws-anim.patch" || true)
fi
(
  cd "$SRC_DIR/dwl"
  make clean && make
  sudo install -m 755 dwl /usr/local/bin/dwl.real
)

log "4/5 Deploying portable startup.sh, idk-wall-auto, and Polkit rules..."
install -m 755 "$REPO_DIR/dotfiles/dwl/startup.sh" "$HOME/.dwl/startup.sh"
install -m 755 "$REPO_DIR/dotfiles/bin/idk-wall-auto" "$BIN_DIR/idk-wall-auto"
if [ -f "$REPO_DIR/dotfiles/polkit/50-power-profiles.rules" ]; then
  sudo install -Dm644 "$REPO_DIR/dotfiles/polkit/50-power-profiles.rules" /etc/polkit-1/rules.d/50-power-profiles.rules
fi

log "5/6 Building & installing idk-wm (Rust/Smithay side-by-side SDDM session)..."
if [ ! -d "$SRC_DIR/idk-wm" ]; then
  git clone --depth 1 https://github.com/TruongLangQuan/idk-wm.git "$SRC_DIR/idk-wm" || true
fi
if [ -d "$SRC_DIR/idk-wm" ]; then
  (
    cd "$SRC_DIR/idk-wm"
    cargo build --release -p idk-wm
    install -m 755 target/release/idk-wm "$BIN_DIR/idk-wm"
    (cd cli && go build -o "$BIN_DIR/idk-wmctl" .)
    sed "s|/home/truonglangquan|$HOME|g" packaging/idk-wm.desktop | sudo tee /usr/share/wayland-sessions/idk-wm.desktop >/dev/null
  ) || warn "idk-wm build skipped"
fi

log "6/6 Enabling OpenRC services (best-effort)..."
for svc in NetworkManager bluetoothd power-profiles-daemon; do
  if [ -x "/etc/init.d/$svc" ]; then
    sudo rc-update add "$svc" default 2>/dev/null || true
    sudo rc-service "$svc" start 2>/dev/null || true
  fi
done

log "DONE! Reboot or start dwl."
echo "Keybinds: Super+D (Launcher) | Super+M (Left Sidebar: AI/Calc/Rec/Translate/Study) | Super+N (Right Sidebar) | Super+F1 (Help)"
echo "Note: For AI Chatbot, put your OmniRoute key in ~/.secrets/api_key.txt as: omniroute=sk-..."
