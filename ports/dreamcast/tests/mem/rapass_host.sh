#!/bin/sh
# Host test of the read-ahead of file pages in play (tests/mem/rapass_host.c, on the shipped code): sh tests/mem/rapass_host.sh
# DC_VMEM / DC_ADXF=file: another version, a mutation
set -e
cd "$(dirname "$0")/../.."
mkdir -p build-mem
V=${DC_VMEM:-src/mem/dc_vmem.c} A=${DC_ADXF:-src/platform/cri_adxf_dc.c}
printf '#stage 0x01\n0:0 65536\n0:0 131072\n0:0 262144\n0:1 65536\n' > build-mem/ra_order.txt
python3 tools/file_order.py build-mem/ra_order.txt build-mem/ra_order.inc
{ awk '/^static mutex_t ra_mtx;/{f=1} f{print} /^static int ra_give\(void\);/{exit}' "$V"
  awk '/^static mutex_t g_rtc_mtx;/{next} /^int adxf_dc_refill_on\(/{f=1} f{print} f&&/^}/{exit}' "$A"
  awk '/^extern int dc_cold_code_due\(/{f=1} f&&/^static int file_refill_\(/{exit} f{print}' "$V"; } > build-mem/rapass_body.inc
grep -q '^static void ra_pass' build-mem/rapass_body.inc && grep -q '^int adxf_dc_refill_on' build-mem/rapass_body.inc
gcc -O1 -g -Wall -Wno-unused -Wno-int-to-pointer-cast -fsanitize=address,undefined -Ibuild-mem tests/mem/rapass_host.c -o build-mem/rapass_host
build-mem/rapass_host
