#include "mem/dc_cold.h"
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
    /* EE COP1 semantics (docs/ABI_AUDIT.md classes 2 and 8): rounds toward zero, flushes denormals. KOS boots with
     * FPSCR 0x00040000 (DN=1, RM=nearest). RM=01 (and DN=1 explicitly) before any thread exists: KOS threads inherit
     * the creator's FPSCR (irq.c thread context init), thdswitch saves/restores it per thread, and exception entry
     * runs on its own FPSCR and restores the interrupted one, so every EE thread keeps the EE rounding. */
    __builtin_sh_set_fpscr(__builtin_sh_get_fpscr() | 1u | (1u << 18));
#ifdef DC_FPU_DETECT
    /* dev (make FPUDETECT=1): trap invalid / div-by-zero / overflow, log each site once, resume with the EE result
     * (src/fpu/dc_fpu_ee.c; needs real SH-4: flycast raises no FPU exceptions) */
    { extern void dc_fpu_ee_init(unsigned); dc_fpu_ee_init(0xE00u); }
#endif
    dc_platform_init();
#ifdef DC_RELEASE
    /* release (make dist): no self-tests or boot diagnostics. dc_disc_init starts the GD-ROM reader; the original game
     * loads the ONEPS2.AFS partition itself. */
    if (dc_disc_init() != 0) { printf("UNLEASHED-DC: GD-ROM init failed\n"); return 1; }
#else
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
#endif
    if (dc_psmem_init("PSDATA.BIN") == 0) {
        dc_cold_init("COLD.BIN", DC_COLD_FRAMES);   /* .cold code pager (no-op without COLD=1); before the first call into game code */
#ifndef DC_RELEASE
        /* GetFileIdByPath table at 0x00811DA0: {char* path; int id}; pointers are original PS2 addresses. */
        const uint32_t *t = (const uint32_t *)0x00811DA0u;
        printf("UNLEASHED-DC: psmem path[0] %s -> %d, path[1020] %s -> %d\n",
               (const char *)t[0], (int)t[1], (const char *)t[2040], (int)t[2041]);
        extern int func_004DEE60(const char *); /* original GetFileIdByPath (decomp, compiled for SH-4) */
        printf("UNLEASHED-DC: GetFileIdByPath adventure %d, test_tes_npc %d, bogus %d\n",
               func_004DEE60("load_etc/adventure.one"), func_004DEE60("load_etc/test_tes_npc.one"),
               func_004DEE60("load_etc/none.one"));
#endif
        /* Original game main (asm fallback 0x004FF610, translated by tools/mips2c.py). */
        extern unsigned func_004FF610(void);
#ifdef DC_RELEASE
        { extern void dc_fault_hook_install(void); dc_fault_hook_install(); }   /* also emulates PS2 hardware registers */
#else
        printf("UNLEASHED-DC: entering original main\n");
        { extern void dc_watchdog_start(void); extern void dc_fault_hook_install(void); dc_watchdog_start(); dc_fault_hook_install(); extern void dc_stack_guard_main(void); dc_stack_guard_main(); }
#endif
        func_004FF610();
        printf("UNLEASHED-DC: original main returned\n");
    }
#ifdef DC_RELEASE
    else printf("UNLEASHED-DC: PSDATA.BIN not loaded\n");
    return 1;   /* the original main does not return */
#else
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
#endif
}
