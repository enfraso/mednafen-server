#!/bin/sh
set -eu
cd "$(dirname "$0")"
./configure
make -j2
printf '\nBuilt: %s/src/mednafen-server.exe (Cygwin runtime required)\n' "$PWD"
