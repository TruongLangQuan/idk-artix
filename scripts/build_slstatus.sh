#!/usr/bin/env bash
# scripts/build_slstatus.sh - Safe slstatus Building & Customization Script
# Version: 1.0

set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$(cd "$SCRIPT_DIR/.." && pwd)"

source "${SCRIPT_DIR}/lib/logging.sh"
source "${SCRIPT_DIR}/lib/checkpoint.sh"
source "${SCRIPT_DIR}/lib/validation.sh"
source "${SCRIPT_DIR}/lib/backup.sh"

show_help() {
    cat << EOF
Usage: $(basename "$0") [OPTIONS]

Options:
  -d, --dry-run    Show slstatus build steps without cloning or compiling.
  -h, --help       Show this help message.

Description:
  Clones slstatus source code to ~/src/slstatus, applies custom config.h for
  RAM, CPU, Temperature, Disk, Network, Date/Time monitoring, compiles and installs binary.
EOF
}

check_dry_run_flag "$@"

for arg in "$@"; do
    if [ "$arg" = "--help" ] || [ "$arg" = "-h" ]; then
        show_help
        exit 0
    fi
done

log_info "Starting slstatus build process..."

if checkpoint_exists "slstatus"; then
    log_info "slstatus build checkpoint exists (slstatus.done). Skipping..."
    exit 0
fi

BUILD_DIR="$HOME/src/slstatus"
DOTFILES_CONFIG="${PROJECT_ROOT}/dotfiles/slstatus/config.h"

if [ "$IS_DRY_RUN" = true ]; then
    log_info "[DRY-RUN] Target source directory: ${BUILD_DIR}"
    log_info "[DRY-RUN] Config header source: ${DOTFILES_CONFIG}"
    log_info "[DRY-RUN] Would clone https://git.suckless.org/slstatus"
    log_info "[DRY-RUN] Would compile slstatus with make clean install"
    exit 0
fi

mkdir -p "$HOME/src"

if [ ! -d "$BUILD_DIR" ]; then
    log_info "Cloning slstatus repository..."
    git clone https://git.suckless.org/slstatus "$BUILD_DIR"
else
    log_info "slstatus source already present at ${BUILD_DIR}. Updating..."
    cd "$BUILD_DIR"
    git pull || log_warning "Failed to git pull slstatus repository."
fi

cd "$BUILD_DIR"

log_info "Patching components/ram.c to match btop MemAvailable calculation..."
cat << 'EOF_RAM' > components/ram.c
/* See LICENSE file for copyright and license details. */
#include <stdio.h>
#include <stdint.h>
#include "../slstatus.h"
#include "../util.h"

#if defined(__linux__)
	const char *
	ram_free(const char *unused)
	{
		uintmax_t free;
		if (pscanf("/proc/meminfo", "MemFree: %ju kB\n", &free) != 1)
			return NULL;
		return fmt_human(free * 1024, 1024);
	}

	const char *
	ram_perc(const char *unused)
	{
		uintmax_t total, avail;
		if (pscanf("/proc/meminfo", "MemTotal: %ju kB\nMemFree: %*ju kB\nMemAvailable: %ju kB\n", &total, &avail) != 2)
			return NULL;
		if (total == 0)
			return NULL;
		return bprintf("%d", (int)(100 * (total - avail) / total));
	}

	const char *
	ram_total(const char *unused)
	{
		uintmax_t total;
		if (pscanf("/proc/meminfo", "MemTotal: %ju kB\n", &total) != 1)
			return NULL;
		return fmt_human(total * 1024, 1024);
	}

	const char *
	ram_used(const char *unused)
	{
		uintmax_t total, avail;
		if (pscanf("/proc/meminfo", "MemTotal: %ju kB\nMemFree: %*ju kB\nMemAvailable: %ju kB\n", &total, &avail) != 2)
			return NULL;
		return fmt_human((total - avail) * 1024, 1024);
	}
#endif
EOF_RAM

if [ -f "config.h" ]; then
    backup_target "${BUILD_DIR}/config.h"
fi

if [ -f "$DOTFILES_CONFIG" ]; then
    log_info "Deploying repository config.h to slstatus source..."
    cp -f "$DOTFILES_CONFIG" "${BUILD_DIR}/config.h"
fi

log_info "Compiling slstatus..."
make clean
make

log_info "Installing slstatus..."
sudo make install
sudo cp -f slstatus /usr/bin/slstatus 2>/dev/null || true

create_checkpoint "slstatus"
log_success "slstatus built and installed successfully."
