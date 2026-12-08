#!/bin/sh
# Stack-argument slot regression test (mips2c volatile stack parameters; docs/COMPATIBILITY.md).
# SH-4 GCC passes int args 5-8 in the CALLER's outgoing area and lets the callee write them. Translated functions use
# the universal 8+8 signature; decomp callers often declare fewer args and reserve no area, so any callee store there
# overwrites the caller's frame (MAutoSave: func_004FDCE0 wrote 0x10 into FC550's saved PR -> FAULT pc 0x10).
# usage, from ports/dreamcast after `. ./env.sh`:   sh tests/vmu/stackarg/run.sh [ELF]
#  1 fixture: fx_func_004FDCE0.cpp = the b5 translation that faulted (built byte-identical to the b5 object).
#    As generated, the scanner must flag its two t0_ slot stores (proves the check sees the bug). With stack params
#    volatile (what the patched mips2c emits), it must find none.
#  2 generator: every build/game/mips2c definition declares its int slots 4+ volatile (after the mips2c patch).
#  3 ELF (optional): no translated function in the linked ELF stores into its incoming stack-arg slots.
# Output: build-vmu/stackarg/. Exit status 0 = all checks pass.
set -u
cd "$(dirname "$0")/../../.."
T=tests/vmu/stackarg; O=build-vmu/stackarg; mkdir -p $O
MG="tools/memguard.sh 1200"
FL="-c -Os -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -w"   # tools/gamelink.py FLAGS (mips2c units)
fail=0
vol() {   # volatile on int slots 4+ of the function definition (same text as the patched tools/mips2c.py)
  python3 - "$1" "$2" <<'EOF'
import re, sys
t = open(sys.argv[1]).read()
def fix(m):
    out, ni = [], 0
    for p in m.group(2).split(', '):
        if p.startswith('u32 '): out.append(('volatile ' if ni >= 4 else '') + p); ni += 1
        else: out.append(p)
    return m.group(1) + ', '.join(out) + m.group(3)
open(sys.argv[2], 'w').write(re.sub(r'^(extern "C" \w+ \w+\()([^)]*)(\) \{)$', fix, t, flags=re.M))
EOF
}
# 1 fixture
cp $T/fx_func_004FDCE0.cpp $O/fx_plain.cpp; vol $T/fx_func_004FDCE0.cpp $O/fx_vol.cpp
for v in plain vol; do
  $MG kos-c++ $FL $O/fx_$v.cpp -o $O/fx_$v.o || { echo "FAIL compile fx_$v"; exit 1; }
  sh-elf-objdump -d $O/fx_$v.o > $O/fx_$v.dis
  python3 $T/inarg_scan.py $O/fx_$v.dis --all > $O/fx_$v.hits 2>&1
done
np=$(grep -c ' -> in+' $O/fx_plain.hits); nv=$(grep -c ' -> in+' $O/fx_vol.hits)
if [ "$np" -ge 1 ] && grep -q '_func_004FDCE0 .*-> in+0' $O/fx_plain.hits; then echo "PASS fixture: unpatched translation stores into its t0_ slot (scanner sees the bug)"
else echo "FAIL fixture: scanner did not flag the known-bad translation"; cat $O/fx_plain.hits; fail=1; fi
if [ "$nv" -eq 0 ]; then echo "PASS fixture: volatile stack params -> no incoming-slot store"
else echo "FAIL fixture: volatile build still stores into incoming slots"; cat $O/fx_vol.hits; fail=1; fi
# 2 generator
if [ -d build/game/mips2c ]; then
  python3 - build/game/mips2c > $O/gen.txt <<'EOF'
import os, re, sys
d = sys.argv[1]; bad = []; n = 0
# only translations of units in the current link (build/game/mips2c keeps outputs of units no longer linked)
cur = {os.path.basename(l.split('\t')[0]) for l in open(os.path.join(os.path.dirname(d), 'units.list'))}
for f in sorted(os.listdir(d)):
    if not f.endswith(('.cpp', '.c')) or f not in cur: continue
    for m in re.finditer(r'^extern "C" \w+ (\w+)\(([^)]*)\) \{$', open(os.path.join(d, f), errors='replace').read(), re.M):
        ints = [p for p in m.group(2).split(', ') if re.match(r'(volatile )?u32 ', p)]
        if len(ints) > 4:
            n += 1
            if any(not p.startswith('volatile ') for p in ints[4:]): bad.append(m.group(1))
print(f'{n} definitions with stack int params, {len(bad)} without volatile')
for b in bad[:20]: print(' ', b)
sys.exit(1 if bad else 0)
EOF
  if [ $? -eq 0 ]; then echo "PASS generator: $(head -1 $O/gen.txt)"; else echo "FAIL generator: $(head -1 $O/gen.txt) (tools/mips2c.py patch not applied?)"; fail=1; fi
else echo "SKIP generator: no build/game/mips2c"; fi
# 3 ELF
if [ $# -ge 1 ]; then
  sh-elf-objdump -d "$1" | nice python3 $T/inarg_scan.py - > $O/elf.hits 2> $O/elf.sum
  if [ $? -eq 0 ]; then echo "PASS elf: $(cat $O/elf.sum)"; else echo "FAIL elf: $(cat $O/elf.sum); list: $O/elf.hits"; head -5 $O/elf.hits; fail=1; fi
fi
exit $fail
