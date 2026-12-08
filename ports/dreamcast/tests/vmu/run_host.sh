#!/bin/sh
# Host tests for src/vmu (LZ, crash-safe VMU fs, virtual PS2 card incl. power-loss injection). Output: build-vmu/host_test
set -e
cd "$(dirname "$0")/../.."
mkdir -p build-vmu
cc -std=c11 -O2 -g -Wall -Wextra -fsanitize=address,undefined -o build-vmu/host_test tests/vmu/host_test.c src/vmu/vmu_card.c src/vmu/vmu_fs.c src/vmu/vmu_util.c
./build-vmu/host_test
