#!/bin/sh
set -eu
cd "$(dirname "$0")"
./configure
make -j"$(getconf _NPROCESSORS_ONLN 2>/dev/null || echo 2)"
printf '\nBuilt: %s/src/mednafen-server\n' "$PWD"
