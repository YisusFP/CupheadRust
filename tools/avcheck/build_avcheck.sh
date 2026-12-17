#!/bin/sh
# Compila tools/avcheck con g++ (Linux/WSL/MSYS) y opcionalmente lo corre:
#   sh build_avcheck.sh run [jefe]            corre sobre todas las trazas trace_<jefe>_*.csv que tengan _av.jsonl
#                                              (jefe por defecto: blimp) y falla si alguna categoria empeora
#                                              contra su linea base (<traza>_avcheck_baseline.txt).
#   sh build_avcheck.sh baseline [jefe]       igual, pero reescribe las lineas base con los conteos actuales.
# Para un jefe nuevo: agregar sus render_*.cpp abajo (RENDER_<jefe>) y sus tablas en av_port.cpp.
# En Windows con MSVC usa build_avcheck.bat.
set -e
HERE=$(cd "$(dirname "$0")" && pwd)
REPO=$(cd "$HERE/../.." && pwd)
GAME="$REPO"
OUT="$GAME/build/avcheck"
mkdir -p "$OUT"
(cd "$GAME/core" && cargo build --release --features avcheck --target-dir target/avcheck)
CXX=${CXX:-g++}
$CXX -O2 -std=c++17 -w -I"$GAME/shared" -I"$GAME/third_party/SDL2/include" -I"$HERE" \
    -Ddraw_blimp_background=avreal_draw_blimp_background -Ddraw_blimp_foreground=avreal_draw_blimp_foreground \
    -c "$GAME/shared/render_blimp_bg.cpp" -o "$OUT/render_blimp_bg.o"
$CXX -O2 -std=c++17 -w -I"$GAME/shared" -I"$GAME/third_party/SDL2/include" -I"$HERE" \
    "$GAME/shared/render_blimp.cpp" "$GAME/shared/render_blimp_objects.cpp" "$OUT/render_blimp_bg.o" \
    "$HERE"/sdl_shim.cpp "$HERE"/av_port.cpp "$HERE"/av_steam.cpp "$HERE"/av_audio.cpp \
    "$HERE"/av_compare.cpp "$HERE"/av_capture.cpp "$HERE"/av_compare_pairs.cpp "$HERE"/av_report.cpp "$HERE"/av_main.cpp \
    "$GAME/core/target/avcheck/release/libcuphead_core.a" -lpthread -ldl -lm -o "$OUT/avcheck"
echo "OK: $OUT/avcheck"
if [ "$1" = "run" ] || [ "$1" = "baseline" ]; then
    BOSS=${2:-blimp}
    T="$GAME/core/src/tests/traces"
    FAIL=0
    for av in "$T"/trace_"$BOSS"_*_av.jsonl; do
        [ -f "$av" ] || { echo "sin trazas _av.jsonl para $BOSS"; exit 2; }
        csv="${av%_av.jsonl}.csv"
        name=$(basename "${csv%.csv}")
        "$OUT/avcheck" "$csv" --out "$OUT" > "$OUT/$name.log" || true
        # Conteos por categoria: "  BX falta   16 grupos   288  (primero: 288)" -> "BX falta 288"
        awk '/^Resumen/{p=1;next} p&&/^$/{exit} p{n=split($0,w," "); g=0; for(i=1;i<=n;i++) if(w[i]=="grupos"){g=i}; if(g){c=""; for(i=1;i<g-1;i++) c=c (i>1?" ":"") w[i]; print c "\t" w[g+1]}}' \
            "$OUT/$name.log" > "$OUT/$name.counts"
        base="$T/${name}_avcheck_baseline.txt"
        if [ "$1" = "baseline" ] || [ ! -f "$base" ]; then
            cp "$OUT/$name.counts" "$base"
            echo "$name: linea base escrita ($(awk -F'\t' '{s+=$2} END{print s+0}' "$base") divergencias)"
            continue
        fi
        if awk -F'\t' 'NR==FNR{b[$1]=$2; next} { if(($2+0) > (b[$1]+0)) { printf "  EMPEORA %s: %d -> %d\n", $1, b[$1], $2; bad=1 } } END{exit bad}' "$base" "$OUT/$name.counts"; then
            echo "$name: OK ($(awk -F'\t' '{s+=$2} END{print s+0}' "$OUT/$name.counts") divergencias, linea base $(awk -F'\t' '{s+=$2} END{print s+0}' "$base"))"
        else
            echo "$name: REGRESION (reporte: $OUT/${name}_avcheck.txt)"; FAIL=1
        fi
    done
    exit $FAIL
fi
