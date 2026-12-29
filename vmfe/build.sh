#!/bin/sh
# NIC-SDK — VMFE's side in C built for the browser and put into the page, on the line after
# <script id="wasm" …>. Needs clang with WASI's libc; on Debian and Ubuntu: clang, lld, wasi-libc
# and libclang-rt-dev-wasm32. PAGE names another page to put it into.
set -e
cd "$(dirname "$0")"
page=${PAGE:-vmfe.html}
out=$(mktemp -d)
names=$(cat vmfe.c ../muf/muf_view.h | grep -oE '\b(vmfe|view)_[a-z_]+\(' | tr -d '(' | sort -u |
	grep -v '^view_read$' | sed 's/^/-Wl,--export=/')
clang --target=wasm32-wasi --sysroot=/usr -std=c11 -Wall -Wextra -Werror -O2 -nostartfiles \
	-Wl,--no-entry -Wl,--allow-undefined -Wl,--strip-all -Wl,-z,stack-size=65536 $names \
	-I../muf -I../mlf -o "$out/vmfe.wasm" \
	vmfe.c ../muf/muf_view.c ../muf/muf_read.c ../mlf/mlf.c
base64 < "$out/vmfe.wasm" | tr -d '\n' > "$out/line"
awk -v line="$out/line" '
	skip { getline text < line; print text; skip = 0; next }
	{ print }
	/^<script id="wasm"/ { skip = 1 }' "$page" > "$out/page.html"
cat "$out/page.html" > "$page"
echo "the C $(wc -c < "$out/vmfe.wasm") B, the page $(wc -c < "$page") B"
rm -r "$out"
