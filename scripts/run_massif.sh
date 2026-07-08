#!/usr/bin/env bash
#
# Profila il picco di memoria heap (Valgrind Massif) delle due varianti
# dell'algoritmo di seam carving verticale (standard / Memory Rolling)
# sui file di test usati anche in benchmark.c.
#
# Ogni misura viene eseguita in un processo dedicato ("./main --massif
# std|opt <file>") cosi' che le due varianti non condividano l'arena di
# malloc: e' lo stesso problema di contaminazione discusso a proposito
# di getrusage, e Massif lo evita per costruzione lanciando un processo
# nuovo per ogni misura.
#
# Uso:
#   scripts/run_massif.sh
#
# Output:
#   - tabella riassuntiva (MB di picco, std vs opt) su stdout
#   - un file massif.out.* per variante/immagine in massif_out/, che si
#     puo' ispezionare in dettaglio con: ms_print massif_out/<file>

set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
BIN="$ROOT_DIR/main"
OUT_DIR="$ROOT_DIR/massif_out"

# Stessa lista di file usata da FILE_BENCHMARK in src/benchmark.c
FILES=(
    "test_benchmark/testLow.jpg"
    "test_benchmark/testMid.jpg"
    "test_benchmark/testHigh.jpg"
    "test_benchmark/testSHigh.jpg"
    "test_benchmark/prova.jpg"
    "test_benchmark/testSSHigh.jpg"
    "test_benchmark/testSSSHigh.jpg"
)

command -v valgrind >/dev/null 2>&1 || {
    echo "Errore: valgrind non trovato nel PATH." >&2
    exit 1
}

if [ ! -x "$BIN" ]; then
    echo "Errore: eseguibile $BIN non trovato. Lanciare 'make' prima." >&2
    exit 1
fi

mkdir -p "$OUT_DIR"

# Estrae il picco di memoria heap in byte (campo mem_heap_B) dal file
# di output di Massif: il picco e' per definizione il massimo tra tutti
# gli snapshot registrati.
peak_heap_bytes() {
    awk -F= '/^mem_heap_B=/ { v = $2 + 0; if (v > max) max = v } END { print max + 0 }' "$1"
}

to_mb() {
    awk -v b="$1" 'BEGIN { printf "%.2f", b / 1048576 }'
}

echo "Profiling con Valgrind Massif in corso (puo' richiedere qualche minuto)..." >&2
echo >&2

printf "%-20s | %10s | %10s | %10s\n" "File" "Std (MB)" "Opt (MB)" "Risparmio"
printf -- "-------------------------------------------------------------\n"

for f in "${FILES[@]}"; do
    name="$(basename "$f")"
    out_std="$OUT_DIR/massif.std.${name}.out"
    out_opt="$OUT_DIR/massif.opt.${name}.out"

    valgrind --tool=massif --pages-as-heap=no \
        --massif-out-file="$out_std" \
        "$BIN" --massif std "$f" >/dev/null 2>&1

    valgrind --tool=massif --pages-as-heap=no \
        --massif-out-file="$out_opt" \
        "$BIN" --massif opt "$f" >/dev/null 2>&1

    std_bytes=$(peak_heap_bytes "$out_std")
    opt_bytes=$(peak_heap_bytes "$out_opt")

    std_mb=$(to_mb "$std_bytes")
    opt_mb=$(to_mb "$opt_bytes")
    risparmio=$(awk -v s="$std_bytes" -v o="$opt_bytes" \
        'BEGIN { if (s > 0) printf "%.1f%%", (1 - o / s) * 100; else print "n/d" }')

    printf "%-20s | %10s | %10s | %10s\n" "$name" "$std_mb" "$opt_mb" "$risparmio"
done

echo
echo "File grezzi in: $OUT_DIR/ (ispezionabili con 'ms_print <file>')"
