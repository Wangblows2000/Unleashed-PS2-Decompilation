/* dc_mmucheck: boot-time check that the SH-4 MMU translates (src/platform; called from main before dc_psmem_init).
 * The port needs real UTLB translation with TLB-miss exceptions: .cold code at 0x40000000 is paged on misses
 * (dc_cold), the PS2 heap is demand-backed (dc_vmem ANON) and the PS2 data window lives at its original P0 addresses.
 * Emulators without SH-4 MMU emulation run P0 untranslated (0x40000000 -> boot ROM / flash, 0x00700000 -> AICA),
 * which crashes in garbage code ("SH4 branch instruction in delay slot", illegal instruction). Hardware passes.
 *  - Probe: LDTLB a dummy 1 KiB page (Flycast >= 2.7 switches to full MMU at the first non-store-queue mapping),
 *    then read the unmapped P0 alias of buffer B with a temporary miss handler that maps it to buffer A.
 *    Pass = exactly one miss and A's word; no MMU = B's word (untranslated); a swallowed miss = anything else.
 *  - TTB guard: Flycast's fast MMU first resolves a P0 miss through a Windows CE page-table walk rooted at TTB.
 *    TTB has no hardware function; pointing it at a table of zero entries makes that walk fail, so every miss
 *    reaches dc_vmem as on hardware.
 *  - Failure: a message on screen (BIOS font) and serial, then halt. No fallback: the paging design stays. */
#include <kos.h>
#include <arch/cache.h>
#include <arch/irq.h>
#include <arch/mmu.h>
#include <dc/biosfont.h>
#include <dc/video.h>
#include <stdio.h>
#include <stdint.h>

#define MMUCR (*(volatile uint32_t *)0xFF000010u)
#define PTEH  (*(volatile uint32_t *)0xFF000000u)
#define PTEL  (*(volatile uint32_t *)0xFF000004u)
#define TTB   (*(volatile uint32_t *)0xFF000008u)
#define PTEA  (*(volatile uint32_t *)0xFF000034u)

#define TEA   (*(volatile uint32_t *)0xFF00000Cu)

static uint32_t probe_a[256] __attribute__((aligned(1024))), probe_b[256] __attribute__((aligned(1024)));
static uint32_t ttb_tab[64] __attribute__((aligned(32)));      /* WinCE-walk root: 64 x pointer to a zero block */
static uint32_t ttb_zero[512] __attribute__((aligned(32)));    /* 2 KiB of zero second-level entries */
static volatile int probe_misses;

static void ldtlb1k(uint32_t va, uint32_t pa) {
    PTEH = (va & 0xFFFFFC00u) | (PTEH & 0xFFu);
    PTEL = (pa & 0x1FFFFC00u) | 0x100u /* V, 1 KiB */ | 0x60u /* PR rw */ | 0x4u /* D */ | 0x2u /* SH */;   /* C=0 */
    PTEA = 0;
    __asm__ volatile("ldtlb\n\tnop" ::: "memory");
}
static void probe_miss(irq_t code, irq_context_t *ctx, void *d) {   /* the probe page only: map it to probe_a */
    (void)code; (void)ctx; (void)d;
    probe_misses++;
    ldtlb1k(TEA, (uintptr_t)probe_a);
}
/* own function, called through a pointer: Flycast switches to full MMU at the dummy LDTLB, but the code block that
 * executed the LDTLB keeps its untranslated accesses (measured: same-block read returns probe_b) */
__attribute__((noinline)) static uint32_t probe_read(uint32_t va) { return *(volatile uint32_t *)va; }

static void mmucheck_fail(uint32_t got) {
    static const char *l[] = {
        "This emulator does not emulate the SH-4 MMU.",
        "Sonic Unleashed DC needs it (code paging, heap).",
        "Use real hardware or Flycast 2.7 or newer.",
        "Emulators without TLB emulation cannot run it." };
    printf("UNLEASHED-DC: MMU check FAILED (probe read %08lx, misses %d): no SH-4 TLB-miss exceptions\n", (unsigned long)got, probe_misses);
    pvr_shutdown();
    vid_set_mode(DM_640x480, PM_RGB565);
    vid_clear(0, 0, 0);
    for (int i = 0; i < 4; i++) bfont_draw_str(vram_s + (180 + i * 30) * 640 + 32, 640, 1, l[i]);
    printf("UNLEASHED-DC: exit -> halted (no MMU)\n"); fflush(stdout);
    irq_disable();
    for (;;) __asm__ volatile("sleep");
}

void dc_mmu_check(void) {
    if (!(MMUCR & 1u)) mmu_init_basic();                   /* MMU on + SQ entries (dc_vm_init skips it when AT is set) */
    for (int i = 0; i < 64; i++) ttb_tab[i] = (uint32_t)(uintptr_t)ttb_zero;
    dcache_wback_range((uintptr_t)ttb_tab, sizeof ttb_tab); dcache_wback_range((uintptr_t)ttb_zero, sizeof ttb_zero);
    TTB = (uint32_t)(uintptr_t)ttb_tab;
    probe_a[0] = 0x4D4D5521u; probe_b[0] = 0x0BADF00Du;
    dcache_wback_range((uintptr_t)probe_a, 32); dcache_wback_range((uintptr_t)probe_b, 32);
    /* IRQs masked (SR.IMASK=15, BL stays 0, so the probe's own TLB miss is still taken) from the handler swap to its
     * restore: no interrupt handler or thread switch runs while probe_miss owns the 0x040 vector or the dummy LDTLB
     * entry is being loaded (a P0 read miss of anything else would be mapped to probe_a). */
    uint32_t (*volatile rd)(uint32_t) = probe_read;
    int o = irq_disable();
    irq_cb_t prev = irq_get_handler(EXC_ITLB_MISS);
    irq_set_handler(EXC_ITLB_MISS, probe_miss, NULL);      /* 0x040: DTLB read miss too */
    ldtlb1k((uint32_t)(uintptr_t)probe_a & 0x1FFFFFFFu, (uintptr_t)probe_a);   /* dummy non-SQ mapping */
    uint32_t got = rd((uint32_t)(uintptr_t)probe_b & 0x1FFFFFFFu);   /* unmapped P0 page: must miss; untranslated = probe_b */
    irq_set_handler(EXC_ITLB_MISS, prev.hdl, prev.data);
    irq_restore(o);
    if (got != probe_a[0] || probe_misses != 1) mmucheck_fail(got);
    printf("UNLEASHED-DC: MMU check ok\n");
}
