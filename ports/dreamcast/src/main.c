/* Dreamcast port entry point.
 * Platform bring-up shell: initialises KOS, PVR, Maple and the CD
 * filesystem, then hands control to the retained game code once the
 * game-facing interfaces (platform/) are implemented. */
#include <kos.h>
#include <stdio.h>
#include "platform/dc_platform.h"
#include "platform/dc_disc.h"
#include "platform/cri_adxf_dc.h"
#include "platform/dc_psmem.h"
#include <string.h>
#include <malloc.h>
#include <stdlib.h>

KOS_INIT_FLAGS(INIT_DEFAULT);

int main(int argc, char **argv) {
    (void)argc; (void)argv;
    dc_platform_init();
    printf("UNLEASHED-DC: platform init ok\n");
    dc_platform_selftest();
    printf("UNLEASHED-DC: selftest done\n");
    {   /* GD-ROM + ADXF check: AFS partition, file ids 0 and 1842 must start with "one." */
        unsigned char *buf = memalign(32, 2048 * 200);   /* temporary: freed before the PS2 heap is sized */
        int ok = buf && dc_disc_init() == 0;
        ok = ok && ADXF_LoadPartitionNw(0, "ONEPS2.AFS", 0, 0) == 0 && ADXF_GetPtStat(0) == ADXF_STAT_READEND;
        printf("UNLEASHED-DC: disc %s, AFS files %d\n", ok ? "ok" : "FAIL", ok ? (int)ADXF_GetPtNumFiles(0) : -1);
        if (ok) {
            int ids[2] = {0, 1842}, i;
            for (i = 0; i < 2; i++) {
                ADXF f = ADXF_OpenAfs(0, ids[i]);
                int n = f ? ADXF_GetFsizeSct(f) : -1;
                int r = (n > 0 && n <= 200) ? ADXF_ReadNw(f, n, buf) : -1;
                printf("UNLEASHED-DC: id %d sct %d read %d magic %s\n", ids[i], n, r,
                       (r == n && !memcmp(buf, "one.", 4)) ? "one." : "BAD");
                ADXF_Close(f);
            }
        }
        free(buf);
    }
    if (dc_psmem_init("PSDATA.BIN") == 0) {
        /* GetFileIdByPath table at 0x00811DA0: {char* path; int id}; pointers are original PS2 addresses. */
        const uint32_t *t = (const uint32_t *)0x00811DA0u;
        printf("UNLEASHED-DC: psmem path[0] %s -> %d, path[1020] %s -> %d\n",
               (const char *)t[0], (int)t[1], (const char *)t[2040], (int)t[2041]);
        extern int func_004DEE60(const char *); /* original GetFileIdByPath (decomp, compiled for SH-4) */
        printf("UNLEASHED-DC: GetFileIdByPath adventure %d, test_tes_npc %d, bogus %d\n",
               func_004DEE60("load_etc/adventure.one"), func_004DEE60("load_etc/test_tes_npc.one"),
               func_004DEE60("load_etc/none.one"));
        /* Original game main (asm fallback 0x004FF610, translated by tools/mips2c.py). */
        extern unsigned func_004FF610(void);
        printf("UNLEASHED-DC: entering original main\n");
        { extern void dc_watchdog_start(void); extern void dc_fault_hook_install(void); dc_watchdog_start(); dc_fault_hook_install(); extern void dc_stack_guard_main(void); dc_stack_guard_main(); }
        func_004FF610();
        printf("UNLEASHED-DC: original main returned\n");
    }
    {
        extern int showcase_run(int afs_id, const char *music, int frames);
        showcase_run(3479, "ADX\\SYS\\MENU.ADX", 600);
    }
    /* Frame loop: clear screen, poll input, exit on START+A. */
    for (int frame = 0; frame < 600; frame++) {
        dc_platform_begin_frame();
        dc_platform_end_frame();
        if (dc_platform_exit_requested()) break;
    }
    printf("UNLEASHED-DC: exit\n");
    return 0;
}
