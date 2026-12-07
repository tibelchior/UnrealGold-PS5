#!/bin/bash
# Syncs the ut99dc source into the volume (build trees never touch the Mac folder).
source "$(dirname "$0")/common.sh"
log "sources"
mkdir -p "$TREE"
# Thirdparty is optional: it only holds libxmp-lite (music).
extra=; [ -d /ut99src/Thirdparty ] && extra=/ut99src/Thirdparty
rsync -a --delete --exclude Thirdparty/.git /ut99src/Source $extra "$TREE/"
ls "$TREE"
