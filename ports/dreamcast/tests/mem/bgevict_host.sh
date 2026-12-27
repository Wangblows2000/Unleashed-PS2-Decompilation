#!/bin/sh
# Host test of the background evictor's loop (src/mem/dc_vmem.c anon_evict): sh tests/mem/bgevict_host.sh  (from the port root)
# DC_VMEM=file: another dc_vmem.c (a mutation)
set -e
cd "$(dirname "$0")/../.."
mkdir -p build-mem
awk '/^#define PIN_HELD |^static inline int fpinned\(/{print} /^static int ready_cb\(/{f=1} f{print} f&&/^static void \*anon_evict\(/{g=1} g&&/^}/{exit}' "${DC_VMEM:-src/mem/dc_vmem.c}" > build-mem/bgevict_body.inc
grep -q 'zr_store_p(v, 1' build-mem/bgevict_body.inc
gcc -O1 -w -Ibuild-mem tests/mem/bgevict_host.c -o build-mem/bgevict_host
build-mem/bgevict_host
