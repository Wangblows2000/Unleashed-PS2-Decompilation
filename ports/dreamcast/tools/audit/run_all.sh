#!/bin/sh
# ABI audit, all classes. Read-only over build/ (snapshots it into build-abi/ first). Run from ports/dreamcast:
#   . ./env.sh && sh tools/audit/run_all.sh [-j N]
# Outputs: build-abi/*.tsv|txt (see docs/ABI_AUDIT.md). Incremental: abidump outputs are keyed on compiler input.
set -e
J=${2:-2}
PY=$HOME/src/venv/bin/python
MG="tools/memguard.sh"   # docs/AGENT_RULES.md: every heavy job runs memory-capped (children inherit the scope)
mkdir -p build-abi
cp build/game/objs.list build/game/nmcache.pickle build/game/argmask.txt build/game/funcaddrs.txt build/game/syms.ld build/game/stubs.c build-abi/
sh-elf-nm build/unleashed.elf > build-abi/elf.nm   # final symbol values for dshadow.py (snapshot of the same link)
cp build/game/argmask.txt build-abi/argmask_w.txt   # ret_abi.py: argmask 'w' rows before / after the C/C++-callee drop
[ -f build/game/argmask_eff.txt ] && cp build/game/argmask_eff.txt build-abi/argmask_eff.txt
D=$(sh-elf-g++ -print-file-name=plugin)
GMP=""; [ -d "$HOME/src/gmpdev/root/usr/include" ] && GMP="-I$HOME/src/gmpdev/root/usr/include/x86_64-linux-gnu -I$HOME/src/gmpdev/root/usr/include"
[ build-abi/abidump.so -nt tools/audit/abidump.cc ] || g++ -shared -fPIC -fno-rtti -O2 -I"$D/include" $GMP -o build-abi/abidump.so tools/audit/abidump.cc
# definite (direct-path) argument liveness: argmask.py without indirect-call unions / unknown-callee FULL
[ build-abi/argmask_def.txt -nt build-abi/funcaddrs.txt ] || \
  $MG 1000 env ARGMASK_NOFULL=1 ARGMASK_NOINDIRECT=1 $PY tools/argmask.py build-abi/argmask_def.txt src/game/sdk_map.txt build-abi/funcaddrs.txt
[ build-abi/argmask_exact.txt -nt build-abi/funcaddrs.txt ] && [ build-abi/argmask_exact.txt -nt tools/audit/argmask_exact.py ] || \
  $MG 1000 $PY tools/audit/argmask_exact.py
$MG 800 $PY tools/audit/mw_probe.py > /dev/null
$MG 1000 $PY tools/audit/abi_sweep.py -j "$J"
$MG 1000 $PY tools/audit/passthru_exact.py
$MG 1000 $PY tools/audit/jalr_wide.py
$MG 1000 python3 tools/audit/abi_layout.py
$MG 1000 python3 tools/audit/dshadow.py || true
$MG 1000 $PY tools/audit/fdiv_scan.py
$PY tests/audit/eediv/run.py > build-abi/eediv_test.txt   # builds build-abi/eediv/mwret.so (patched plugin)
$PY tools/audit/eediv_cost.py -j "$J"   # each compile memguarded inside
$MG 1000 $PY tools/audit/sig_short.py     # class 1b: decomp signatures dropping pass-through argument registers
$PY tools/audit/matherrno_cost.py -j "$J"  # measurement: -fno-math-errno (each compile memguarded inside)
python3 tools/audit/make_patches.py
$MG 1000 $PY tools/audit/ret_abi.py       # section 11: return-value ABI (fret.txt, ret_abi.tsv, ret_abi_forcebin.txt)
python3 tools/audit/ret_patch.py          # -> tools/audit/patches/ret_abi.patch, ret_abi_forcebin.patch
# section 12: decomp layout fidelity (memdump plugin over every linked decomp unit, original-side dataflow, coverage compare)
[ build-abi/memdump.so -nt tools/audit/memdump.cc ] || $MG 1000 g++ -shared -fPIC -fno-rtti -O2 -I"$D/include" $GMP -o build-abi/memdump.so tools/audit/memdump.cc
$MG 1000 $PY tools/audit/layout_sweep.py -j "$J" --addrs 00504B80 > build-abi/layout_sweep.log
$MG 1000 $PY tools/audit/layout_audit.py  # -> build-abi/layout.tsv, layout_forcebin.txt (verdicts: build-abi/layout_confirmed.tsv)
python3 tools/audit/layout_patch.py        # -> tools/audit/patches/layout_check.patch, layout_forcebin.patch
# section 13: heap allocation sizes (layout_audit heap rows, verdicts build-abi/heap_confirmed.tsv -> abi_b8_forcebin.patch)
# and MW base-class tail padding: every linked decomp unit with / without the tailpad rewrite, then the memdump sweep +
# audit of the rewritten units (expected: no alloc-smaller left)
$MG 1000 $PY tools/audit/tailpad.py -j "$J"                    # -> build-abi/tailpad.tsv
$MG 1000 $PY tools/audit/layout_sweep.py --tailpad -j "$J" > build-abi/layout_sweep_tp.log
$MG 1000 $PY tools/audit/layout_audit.py --tsv build-abi/mdump_tp.tsv > build-abi/layout_tp.tsv
python3 tools/audit/tailpad_patch.py       # -> tools/audit/patches/mw_tailpad.patch (against the current gamelink.py)
