#!/bin/bash
# opb_est.sh DIR : builds tests/pvr/opb_est.c for the host (runs it) and, with KOS in the environment, DIR/opb_est.elf (run until "OPB DONE"; needs "0 differ")
set -e
cd "$(dirname "$0")/../.."; O=$1; mkdir -p $O
x() { grep -h '^#define TA_OPB_FAR' $1 || true; sed -n '/^uint32_t ta_opb_est(/,/^}/p' $1 | sed "s/ta_opb_est/$2/"; }
git show 4abcc0902:./src/pvr/pvr_ta.c > $O/ref.c; x $O/ref.c est_old > $O/old.inc; x src/pvr/pvr_ta.c est_new > $O/new.inc
gcc -O2 -w -fno-strict-aliasing -I$O tests/pvr/opb_est.c -o $O/opb_est; $O/opb_est | tee $O/out.txt; grep -q ' 0 differ' $O/out.txt
[ -z "$KOS_CFLAGS" ] || kos-cc $KOS_CFLAGS -g0 -w -I$O tests/pvr/opb_est.c -o $O/opb_est.elf
