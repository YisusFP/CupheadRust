#!/bin/bash
# Prueba las reglas y el guardado del modo 1 HP (shared/challenge_mode.cpp y menu_profile.cpp). Linux o WSL, con g++:
#   bash tools/challenge_test/run.sh
set -e
here=$(cd "$(dirname "$0")" && pwd); root=$(cd "$here/../.." && pwd)
work=$(mktemp -d); trap 'rm -rf "$work"' EXIT
g++ -std=gnu++17 -Wall -fsanitize=address,undefined -I"$root/shared" -I"$root/third_party/SDL2/include" \
    "$here/test.cpp" "$root/shared/challenge_mode.cpp" "$root/shared/menu_profile.cpp" -o "$work/test"
cd "$work" && ./test
