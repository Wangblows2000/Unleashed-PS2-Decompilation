#!/bin/sh
# Host test of the L2 victim-slot policy (floor, grow margin hysteresis) in src/mem/dc_cold.c: sh tests/mem/l2policy_host.sh
set -e
cd "$(dirname "$0")/../.."
mkdir -p build-mem
awk '/^static uint32_t l2_gfail_free, l2_gfail_flip;/{f=1} f{print} f&&/^uint32_t dc_cold_l2_release_keep/{exit}' src/mem/dc_cold.c > build-mem/l2policy_body.inc
grep -q 'l2_pressed(got)' build-mem/l2policy_body.inc
gcc -O1 -Wall -Werror -Ibuild-mem tests/mem/l2policy_host.c -o build-mem/l2policy_host
build-mem/l2policy_host
