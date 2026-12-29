#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
printf '.section .rodata,"a",@progbits\n.global template_start,template_end\ntemplate_start:\n.incbin "%s/assets/startup.template"\ntemplate_end:\n.section .note.GNU-stack,"",@progbits\n' "$PWD" > "$tmp/template.S"
gcc -std=c11 -O2 -fshort-wchar -ffunction-sections -fdata-sections -Wl,--gc-sections tests/core_test.c "$tmp/template.S" -o "$tmp/core_test"
"$tmp/core_test"
# Test navigation, popups and permissions of the separate WebView2 host.
gcc -std=c11 -O2 -fshort-wchar -ffunction-sections -fdata-sections -Wl,--gc-sections tests/widget_host_test.c -o "$tmp/widget_host_test"
"$tmp/widget_host_test"
gcc -std=c11 -O2 -fshort-wchar -ffunction-sections -fdata-sections -Wl,--gc-sections tests/widget_dock_test.c -o "$tmp/widget_dock_test"
"$tmp/widget_dock_test"
