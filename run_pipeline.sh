#!/bin/bash

set -e

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
GRAMMAR_PROJECT="$SCRIPT_DIR"
DEFETITOR_PROJECT="/Users/misaculkov/CLionProjects/TAIFA_Defetitor"
PICTURES_PROJECT="/Users/misaculkov/PycharmProjects/taifa_september_pictures"

if [ -x "$PICTURES_PROJECT/.venv/bin/python" ]; then
    PYTHON_BIN="$PICTURES_PROJECT/.venv/bin/python"
elif command -v uv >/dev/null 2>&1; then
    PYTHON_BIN="uv run python"
else
    PYTHON_BIN="python3"
fi

OUTPUTS_DIR="$GRAMMAR_PROJECT/outputs"
mkdir -p "$OUTPUTS_DIR"

if [ ! -f "$GRAMMAR_PROJECT/inputs/input.txt" ]; then
    echo "Input file not found: $GRAMMAR_PROJECT/inputs/input.txt" >&2
    exit 1
fi

MAX_NUM=0
for d in "$OUTPUTS_DIR"/*/; do
    if [ -d "$d" ]; then
        dirname=$(basename "$d")
        if [[ "$dirname" =~ ^[0-9]+$ ]]; then
            if [ "$dirname" -gt "$MAX_NUM" ]; then
                MAX_NUM=$dirname
            fi
        fi
    fi
done
NEXT_NUM=$((MAX_NUM + 1))
OUTPUT_SUBDIR="$OUTPUTS_DIR/$NEXT_NUM"
mkdir -p "$OUTPUT_SUBDIR"

TEMP_NFA_RESULT=$(mktemp)
TEMP_DFA_RESULT=$(mktemp)
TEMP_DFA_INPUT=$(mktemp)
trap 'rm -f "$TEMP_NFA_RESULT" "$TEMP_DFA_RESULT" "$TEMP_DFA_INPUT"' EXIT

cp "$GRAMMAR_PROJECT/inputs/input.txt" "$OUTPUT_SUBDIR/grammar.txt"

echo "Step 1: Running grammar-to-automaton converter..."
cd "$GRAMMAR_PROJECT"
./cmake-build-debug/TAIFA_Grammar_To_Automat > "$TEMP_NFA_RESULT"
cp "$TEMP_NFA_RESULT" "$OUTPUT_SUBDIR/NFA_input.txt"

echo "Step 2: Drawing NFA..."
cp "$TEMP_NFA_RESULT" "$PICTURES_PROJECT/zmei/dist/input.txt"
cd "$PICTURES_PROJECT/zmei"
$PYTHON_BIN machine.py
mv "$PICTURES_PROJECT/zmei/Moore_Machine.png" "$OUTPUT_SUBDIR/${NEXT_NUM}_NFA.png"

echo "Step 3: Preparing determinizer input (stripping '*')..."
sed 's/\*//g' "$TEMP_NFA_RESULT" > "$TEMP_DFA_INPUT"
cp "$TEMP_DFA_INPUT" "$DEFETITOR_PROJECT/input/input.txt"

echo "Step 4: Running determinizer..."
cd "$DEFETITOR_PROJECT/cmake-build-debug"
./TAIFA_Defetitor > "$TEMP_DFA_RESULT"
cp "$TEMP_DFA_RESULT" "$OUTPUT_SUBDIR/DFA_input.txt"

echo "Step 5: Drawing DFA..."
cp "$TEMP_DFA_RESULT" "$PICTURES_PROJECT/zmei/dist/input.txt"
cd "$PICTURES_PROJECT/zmei"
$PYTHON_BIN machine.py
mv "$PICTURES_PROJECT/zmei/Moore_Machine.png" "$OUTPUT_SUBDIR/${NEXT_NUM}_DFA.png"

echo "Done. Results saved to $OUTPUT_SUBDIR"