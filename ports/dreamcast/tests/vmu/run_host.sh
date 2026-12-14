#!/bin/sh
# Host tests for src/vmu (LZ, crash-safe VMU fs, virtual PS2 card incl. power-loss injection). Output: build-vmu/host_test
# Real save contents: VMU_REAL_IMAGE = a 128 KiB VMU image the game wrote (SYS + DAT0, e.g. the --system DIR of a
# b19_save.pad run: DIR/dc/vmu_save_A1.bin); default build-vmu/real/vmu_save_A1.bin when present.
set -e
cd "$(dirname "$0")/../.."
mkdir -p build-vmu
[ -z "${VMU_REAL_IMAGE+x}" ] && [ -f build-vmu/real/vmu_save_A1.bin ] && VMU_REAL_IMAGE=build-vmu/real/vmu_save_A1.bin
export VMU_REAL_IMAGE
cc -std=c11 -O2 -g -Wall -Wextra -fsanitize=address,undefined -o build-vmu/host_test tests/vmu/host_test.c src/vmu/vmu_card.c src/vmu/vmu_fs.c src/vmu/vmu_util.c
./build-vmu/host_test
