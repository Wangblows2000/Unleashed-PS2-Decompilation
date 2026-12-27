#!/bin/sh
# Host test of the GD-ROM command layer (src/platform/dc_gdread.h) against a fake BIOS, then its controls. From ports/dreamcast.
T=$(mktemp -d "${TMPDIR:-/dev/shm}/gdread.XXXXXX") || exit 1
trap 'rm -rf "$T"' EXIT INT TERM
H=src/platform/dc_gdread.h
b() { cc -O1 -Wall -Wno-unused-function -DGDREAD="\"$1\"" tests/gdrom/gdread_host.c -o "$T/t"; }
b "$PWD/$H" && "$T/t" || exit 1
ctl() {   # name, sed expression
    sed "$2" $H > "$T/c.h"; cmp -s $H "$T/c.h" && { echo "control $1: nothing changed"; exit 1; }
    b "$T/c.h" 2>/dev/null || { echo "control $1: does not compile"; exit 1; }
    if timeout 60 "$T/t" > "$T/o"; then echo "control $1: NOT caught"; exit 1; else echo "control $1: caught ($(grep -c BAD "$T/o") x, $(grep -m1 -E 'BAD|DEADLOCK' "$T/o" | cut -c1-90))"; fi
}
NF='s/rc = gd_res == CD_CMD_COMPLETED ? GD_OK/rc = gd_res == CD_CMD_COMPLETED || gd_res == CD_CMD_NOT_FOUND ? GD_OK/'
Q2='s/gd_res = r; gd_cs = cs; gd_hnd = 0;/gd_res = r; gd_cs = cs; if (r == CD_CMD_NOT_FOUND) gd_hnd = 0; else return 0;/'
MK='s/if (i < 8) { rc = GD_OK; break; }/rc = GD_OK; break;/'
ctl "as KOS: asked twice, not found = good, no mark" "$NF;$Q2;$MK"
ctl "no mark at the end" "$MK"
ctl "DMA left on" 's/GD_REG(GD_DMA_EN) = 0;//'
ctl "DMA enable not given back" 's/if (!(GD_REG(GD_DMA_ST) & 1u)) GD_REG(GD_DMA_EN) = en;//'
ctl "nothing at a DMA end before the BIOS is ready" 's/else if (data && !gd_end) gd_end = 1;//'
ctl "second query overwrites the answer" "$Q2"
ctl "no BIOS reset" 's/syscall_gdrom_reset(); syscall_gdrom_init();//'
ctl "bus not given back" 's/^    sem_signal(&_g1_ata_sem);$//'
ctl "no answer is a failure, whatever arrived" 's/return rc == GD_LOST || (rc == GD_FAILED \&\& gd_cs.err1 == 1);/return 0;/'
ctl "a running DMA is given up" 's/ \&\& (dt > 200000 || !(GD_REG(GD_DMA_ST) \& 1u))//'
ctl "no pauses" 's/if (dt < pause\[k\])/if (0)/'
ctl "waits for the interrupt alone" 's/sem_wait_timed(&gd_sem, 20)/while (sem_wait_timed(\&gd_sem, 1000)) if (timer_ms_gettime64() - t0 >= ms) break/; s/vblank_handler_add(gd_irq, NULL);//'
ctl "an interrupt ends the read" 's/else if (data \&\& !gd_end) gd_end = 1;/else if (data) { gd_res = CD_CMD_COMPLETED; gd_hnd = 0; }/'
echo "gdread: all controls caught"
