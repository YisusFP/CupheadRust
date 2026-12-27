#!/bin/bash
# Uso (Linux o WSL, con g++ y python3-lz4):
#   bash tools/psp_cache_test/run.sh carpeta_con_bancos [semillas] [cuadros]
# La carpeta necesita los .lz4, isle_detail_N.bin y, si se quieren probar, los .bnd.
set -e
here=$(cd "$(dirname "$0")" && pwd)
root=$(cd "$here/../.." && pwd)
assets=$(cd "$1" && pwd)
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
mkdir -p "$work/src/platforms" "$work/run/assets"
cp -r "$root/shared" "$work/src/"
mkdir "$work/src/platforms/psp"
cp "$root"/platforms/psp/*.{h,cpp,inc} "$work/src/platforms/psp/"
cp "$here/sim.cpp" "$work/src/platforms/psp/"
python3 "$here/referencia.py" "$assets" "$work/run"
cp "$assets"/*.lz4 "$work/run/assets/"
cp "$assets"/isle_detail_*.bin "$work/run/assets/" 2>/dev/null || true
cp "$assets"/*.bnd "$work/run/assets/" 2>/dev/null || true
cp "$assets"/head_v2_*.gu "$assets"/atk_v1_*.gu "$work/run/assets/" 2>/dev/null || true
cd "$work/src/platforms/psp"
# The VFPU copy is replaced and the bank is opened up for the test.
cat > vector_copy.h <<'X'
#pragma once
bool vector_copy=false,vector_failed=false;
void toggle_vector_copy(){}
static unsigned vectorBytes=0;
static void copy_pixels(unsigned char* d,const unsigned char* s,unsigned n){memcpy(d,s,n);}
X
sed -i 's/^class DevilBank {/struct DevilBank {/' devil_bank.h
g++ -std=gnu++17 -g -O1 -w -fsanitize=address,undefined -fno-sanitize=alignment,shift,signed-integer-overflow \
    -fno-exceptions -I"$here/stub" -I. -DCUPHEAD_PSP_OPT -o "$work/simrun" sim.cpp
cd "$work/run" && "$work/simrun" "${2:-3}" "${3:-400}"
