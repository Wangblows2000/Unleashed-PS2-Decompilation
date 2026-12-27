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
#include <dc/fs_dcload.h>

/* Of KOS's file systems: the console descriptors (INIT_FS_PTY: src/platform/dc_console.c) and /dev/null. Nothing opens /rd, /ram or
 * /dev/urandom. All maple drivers stay (dc_maple_quiet says why) */
KOS_INIT_FLAGS((INIT_DEFAULT & ~INIT_FS_ALL) | INIT_FS_PTY | INIT_FS_NULL);

/* No loader to return to (docs/ABI_AUDIT.md section 19). A KOS exit returns to the boot loader (ARCH_EXIT_RETURN);
 * without dcload the boot ROM re-enters 1ST_READ.BIN with .data as this run left it. KOS re-initialises, one-shot
 * in-place fixups do not: sndfi_relocate (irx2c) rebases SNDFI.IRX's R_MIPS_32 words a second time and static init
 * faults (b18, after 'computed call to PS2 code 00351c90 not linked': SNDFI printf %s of va 0x185345c4 = 2 x image
 * base 0x8c290b40 + 0x12F44). Every exit / arch_exit (the fatal port traps) halts instead, so the trap stays the last
 * line of the log (tools/run_flycast.sh stops on "UNLEASHED-DC: exit"); a warm re-entry (arch_abort) halts in main. */
static void dc_halt(const char *why) {
    /* screen first, then serial without stdout's lock (another thread may hold it; IRQs are masked from here) */
    irq_disable();
    { extern void dc_hw_fatal(const char *, uint32_t) __attribute__((weak)); if (dc_hw_fatal) dc_hw_fatal(why, 0); }
    dbgio_write_str("UNLEASHED-DC: exit -> halted ("); dbgio_write_str(why); dbgio_write_str(")\n");
    { extern void dc_dbgio_sync(void); dc_dbgio_sync(); }   /* queued console text onto the line (dc_dbgio.c) */
    for (;;) __asm__ volatile("sleep");
}
static void dc_exit_halt(void) { if (dcload_type == DCLOAD_TYPE_NONE) dc_halt("no loader to return to"); }
/* The game reads no keyboard, mouse or microphone, but each of these KOS drivers looks through all 24 maple units at every vblank with
 * interrupts masked. Only that hook goes (maple_irq.c tests it); the drivers stay: without one for a device that is plugged in, KOS's
 * detection reads its missing entry (vbl_chk_subdevs, dev NULL). */
static void dc_maple_quiet(void) {
    maple_driver_t *d;
    LIST_FOREACH(d, &maple_state.driver_list, drv_list)
        if (d->functions & (MAPLE_FUNC_KEYBOARD | MAPLE_FUNC_MOUSE | MAPLE_FUNC_MICROPHONE)) d->periodic = NULL;
}
static volatile int dc_first_entry = 1;   /* .data: still 0 when the boot ROM re-enters without reloading */

int main(int argc, char **argv) {
    (void)argc; (void)argv;
    /* console first: race-free SCIF write/flush (src/platform/dc_dbgio.c). KOS's scif_flush clears TEND and waits for
     * it; preempted past the FIFO drain it clears TEND with the transmitter idle and disables serial for good. */
    { extern int dc_dbgio_init(void); dc_dbgio_init(); }
    if (!dc_first_entry) dc_halt("warm re-entry without reload: .data is the previous run's");
    dc_first_entry = 0;
    dc_maple_quiet();
    atexit(dc_exit_halt);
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
    { extern void dc_kosfast_init(void); dc_kosfast_init(); }   /* Holly interrupt dispatcher and uptime clock (dc_kosfast.c) */
    { extern void dc_mmu_check(void); dc_mmu_check(); }
    { extern void dc_hw_watch_start(void); dc_hw_watch_start(); }   /* on-screen hang report (dc_hwwatch.c) */   /* SH-4 TLB-miss exceptions present, else message + halt (dc_mmucheck.c) */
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
#ifdef DC_FPU_DETECT
        { extern void dc_fpu_ee_syms(void); dc_fpu_ee_syms(); }
#endif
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
        /* The game's thread makes a third of all data accesses to this stack, most of them to its top 2 to 10 KB, and the operand cache is direct mapped: 384 bytes further down
         * those lines meet less of what else is used all the time (PS2 0x873000, dc_vu1, constants).  tools/prof/stk.c works it out from traces; 43.7 of the 64 KB were ever used */
        __asm__ volatile("" : : "r"(__builtin_alloca(384)) : "memory");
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
