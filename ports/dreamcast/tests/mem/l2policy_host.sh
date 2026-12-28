#!/bin/sh
# Host tests of the L2 page cache in src/mem/dc_cold.c: sh tests/mem/l2policy_host.sh
#  l2policy_host: victim-slot policy (floor, grow margin from the measured peak)
#  l2file_host:   slot bookkeeping (l2_file, l2_drop, l2_done, l2_get, l2_lend, l2_unlend, l2_reclaim, ph_trade, file keys, grow /
#                 release) under random sequences with other threads running inside every copy; invariants after each step
# DC_COLD=file: another dc_cold.c (an older version, a mutation).
set -e
cd "$(dirname "$0")/../.."
mkdir -p build-mem
C=${DC_COLD:-src/mem/dc_cold.c}
{ awk '/^static inline void l2_drop\(/{f=1} f{print} f&&/^}/{exit}' "$C"
  awk '/^static void l2_held\(/{f=1} f{print} f&&/^}/{exit}' "$C"
  awk '/^static uint32_t l2_gfail_free, l2_gfail_flip;/{f=1} f{print} f&&/^uint32_t dc_cold_l2_release_keep/{exit}' "$C"; } > build-mem/l2policy_body.inc
sed -i '/^static void pk_grow(/,/^}/d' build-mem/l2policy_body.inc                 # packed pages: l2file_host.c
grep -q 'l2_pressed(got)' build-mem/l2policy_body.inc
{ awk '/^#define L2_HEAD /{f=1} /^\/\* Stage play page-ins per page/{exit} f{print}' "$C"
  awk '/^static uint32_t l2_sum\[L2_MAX\];/{print} /^static uint32_t l2_bad_r,/{sub(", pg_nsum", ""); print} /^#define FT_PART /{f=1} f{print} f&&/^}/{exit}' "$C"
  awk '/^static uint16_t ov_sum\[/{f=1} f{print} /^static void l2_write\(/{w=1} w&&/^}/{exit}' "$C"
  echo '#include "../src/mem/dc_coldpk.h"'
  echo 'static void l2_count(void) {}'
  awk '/^static void l2_whole\(/||/^static inline void l2_drop\(/||/^static uint32_t l2_lent, lend_pg;/{f=1} /^\/\* texture backend thread \(owner of pvr_mem/{exit} f{print}' "$C"
  awk '/^static uint32_t l2_gfail_free, l2_gfail_flip;/{f=1} /^\/\* dc_cold_init, before the region is added/{exit} f{print}' "$C"
  awk '/^#define PH_MAX /{f=1} /^static void play_hot\(/{exit} f{print}' "$C"
  awk '/^static uint8_t next_try\[32 /{f=1} /^#define PW_MAX /{exit} f{print}' "$C"; } > build-mem/l2file_body.inc
grep -q '^static int ph_trade' build-mem/l2file_body.inc && grep -q '^static int l2_get' build-mem/l2file_body.inc && grep -q '^static void next_keep' build-mem/l2file_body.inc
gcc -O1 -Wall -Werror -Ibuild-mem tests/mem/l2policy_host.c -o build-mem/l2policy_host
build-mem/l2policy_host
awk '/^unsigned dc_pvrmem_span\(/{f=1} f{print} f&&/^}/{exit}' src/mem/dc_pvrmem.c > build-mem/pvrspan_body.inc
gcc -O1 -g -Wall -Wno-address -Wno-unused -Wno-misleading-indentation -fsanitize=address,undefined -Ibuild-mem tests/mem/l2file_host.c -o build-mem/l2file_host
build-mem/l2file_host ${L2SEEDS:-300}
build-mem/l2file_host 7                                                          # an odd number: with microcode pages in the event sweep
