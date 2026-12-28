#!/bin/sh
# Run from the repository root on Linux x86-64 with i386 execution enabled.
set -eu
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT

# Keep the actual NON_MATCHING function. Let the test supply the two callees defined in the same file.
gcc -m32 -std=gnu89 -ffreestanding -fno-pie -ffunction-sections -Iinclude -DM2CTX -DNON_MATCHING -w \
    -c src/game/80029884.c -o "$tmp/game.o"
objcopy --weaken-symbol=func_8002A3B0 --weaken-symbol=func_8002A554 "$tmp/game.o"
gcc -m32 -ffreestanding -fno-pie -nostdlib -static -Wl,--gc-sections -Iinclude -DM2CTX \
    tools/test_8002B164.c "$tmp/game.o" -o "$tmp/test"
"$tmp/test" || {
    status=$?
    echo "func_8002B164: test exited with $status (see case rows)" >&2
    exit "$status"
}
echo "func_8002B164: all cases passed"
