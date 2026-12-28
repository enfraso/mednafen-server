#!/bin/sh
set -eu
cd "$(dirname "$0")"
exec ./bin/linux-x86_64/mednafen-server ./standard.conf
