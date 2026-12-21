#!/bin/sh
# Host test of the PVR VRAM allocator src/mem/dc_pvrmem.c: sh tests/mem/pvrmem_host.sh  (from the port root)
set -e
cd "$(dirname "$0")/../.."
mkdir -p build-mem
gcc -O1 -Wall -Werror -Itests/mem/pvrmem_stub tests/mem/pvrmem_host.c -o build-mem/pvrmem_host
build-mem/pvrmem_host
