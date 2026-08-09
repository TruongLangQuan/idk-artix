#!/usr/bin/env bash
# DWL Startup Script for Artix
pkill -x swaybg 2>/dev/null || true
swaybg -i "$HOME/.config/wallpaper.webp" -m fill &
pipewire &
wireplumber &
fcitx5 -d &
