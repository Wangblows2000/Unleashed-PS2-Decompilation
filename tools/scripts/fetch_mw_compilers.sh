#!/usr/bin/env bash
# Download wibo and every Metrowerks PS2 compiler build listed by decomp.me into tools/local/ (git-ignored).
set -euo pipefail
REPO="$(cd "$(dirname "$0")/../.." && pwd)"
T="$REPO/tools/local"; mkdir -p "$T/mwcps2"
[ -x "$T/wibo" ] || { curl -fsSL -o "$T/wibo" https://github.com/decompals/wibo/releases/download/1.0.1/wibo-x86_64; chmod +x "$T/wibo"; }
curl -fsSL https://raw.githubusercontent.com/decompme/compilers/main/values.yaml \
 | python3 -c 'import re,sys; t=sys.stdin.read(); [print(m.group(1)) for m in re.finditer(r"- id: mwcps2-[^\n]+\n\s+platform: ps2\n\s+template: [^\n]+\n\s+file: (\S+)", t)]' \
 | sort -u | while read -r url; do
  f="$T/mwcps2/$(basename "$url")"; [ -f "$f" ] || curl -fsSL -o "$f" "$url"
done
cd "$T/mwcps2"
for f in mwcps2-*.tar.gz; do d="${f%.tar.gz}"; [ -d "$d" ] || { mkdir -p "$d"; tar xzf "$f" -C "$d"; }; done
[ -d ps2_compilers ] || { mkdir ps2_compilers; tar xJf ps2_compilers.tar.xz -C ps2_compilers; }
ls -d "$T"/mwcps2/mwcps2-* "$T"/mwcps2/ps2_compilers/mwcps2-* | grep -v '\.tar'
