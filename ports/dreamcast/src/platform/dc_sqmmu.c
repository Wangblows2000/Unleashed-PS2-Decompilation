/* dc_sqmmu: store-queue destination with the MMU on, done the way the SH-4 requires (ld --wrap=mmu_set_sq_addr).
 *
 * With MMUCR.AT = 1 the store queues translate through UTLB entries 62-63 (1 MiB each, wired by mmu_init_basic), and
 * KOS sq_lock() retargets them by writing the UTLB data array (0xF7000000) from ordinary P1 code. The SH-4 only
 * guarantees memory-mapped TLB array writes made by a program running in P2, and a translation change is only certain
 * to be used by accesses issued after the pipeline has moved past the write. KOS's version can therefore let the next
 * store-queue flush (PREF) use the previous destination: TA vertex data lands in texture VRAM, texture/AICA data goes
 * to the TA. Flycast applies the write at once, so no emulator run shows it; on hardware it corrupts VRAM (the .cold
 * L2 code slots, the VRAM compressed store, textures) and feeds the TA garbage (render timeouts), at random times.
 * Every SQ user goes through sq_lock / sq_unlock (pvr_prim, pvr_txr_load, sq_cpy / sq_set, spu, snd_stream, dc_sq_copy),
 * so fixing this one function covers them all. Here: IRQs masked, the two data-array words written from P2, read back,
 * then 8 nops before returning to cached code (as dc_vmem.c tlb_flush_keep_wired_p2).
 *
 * The same place keeps the bus rules for the TA / texture port (0x10000000-0x13FFFFFF): no CPU burst there while a ch2 DMA
 * runs, or the DMA loses data, and none before the port's FIFO is empty (dc_dma_sq). The texture packs could break the
 * first: a record under 4 KiB by store queues right behind larger ones still on their way by DMA (gs_pvr.c rec_vram, not
 * waited for), or a list opened after them.
 *
 * Nearly every sq_lock names the megabyte the entries lead to already (the TA, 28 times an update), and the P2 code costs
 * about 1000 cycles there, each instruction being fetched from RAM: the same destination again writes nothing. Only this
 * function and mmu_init_basic (boot; wrapped below) change the data of entries 62-63: LDTLB replaces entries under
 * MMUCR.URB, and dc_vmem.c's flush puts the wired ones back before it lets an interrupt in. */
#include <kos.h>
#include <arch/irq.h>
#include <stdint.h>
#include <arch/mmu.h>
#include <dc/sq.h>
#include "../dma/dc_dma.h"
#include "../pvr/pvr_ta.h"
#include "dc_sqrun.h"

static void __attribute__((noinline)) sq_set_p2(uint32_t ppn1) {
    volatile uint32_t *d62 = (volatile uint32_t *)(0xF7000000u | (0x3Eu << 8));
    volatile uint32_t *d63 = (volatile uint32_t *)(0xF7000000u | (0x3Fu << 8));
    *d62 = ppn1 | 0x1FEu;                               /* V, 1 MiB, RW (PR 11), C, D, SH: as KOS mmu_set_sq_addr */
    *d63 = (ppn1 + 0x00100000u) | 0x1FEu;
    (void)*d62; (void)*d63;
    __asm__ volatile("nop\n\tnop\n\tnop\n\tnop\n\tnop\n\tnop\n\tnop\n\tnop" ::: "memory");
}
static volatile uint32_t sq_now = 1;                    /* ppn1 in the entries; 1 = none (KOS's store queue mutex held) */
void __wrap_mmu_set_sq_addr(void *addr) {
    uint32_t ppn1 = (uint32_t)(uintptr_t)addr & 0x1FF00000u;
    dc_dma_sq(ppn1);
    if (ppn1 == sq_now) return;
    irq_mask_t o = irq_disable();
    ((void (*)(uint32_t))((uintptr_t)sq_set_p2 | 0xA0000000u))(ppn1);
    sq_now = ppn1;
    irq_restore(o);
}
/* ---- the window onto the TA pool (dc_sqrun.h) ----
 * One wired entry more (two if the pool lies across a megabyte), right below 62: store-queue addresses from SQ_WIN on lead to the pool's megabyte for good, so a run
 * of strips neither turns entries 62-63 nor waits for those who do.  Every mmu_init_basic wires 62-63 anew and counts from there, so this belongs behind it. */
#define SQ_WIN 0xE0200000u
#pragma weak ta_pool
dc_sqs_t dc_sqs = { .m = RECURSIVE_MUTEX_INITIALIZER };
extern void __real_mmu_init_basic(void);
void __wrap_mmu_init_basic(void) {
    sq_now = 1;
    dc_sqs.k = 0;
    __real_mmu_init_basic();                            /* writes both entries itself */
    const uint32_t a = (uint32_t)(uintptr_t)ta_pool, e = a + TA_NCHUNKS * TA_CHUNK * 32u - 1u, mb = a & ~0xFFFFFu;
    if (a >> 29 != 4 || e - mb >= 2u << 20) return;    /* (not in P1: pvr_ta.c stops there; 0: a test without a pool) */
    for (uint32_t o = 0; mb + o <= e; o += 1u << 20)
        if (mmu_page_map_static(SQ_WIN + o, (mb + o) & 0x1FFFFFFFu, PAGE_SIZE_1M, MMU_KERNEL_RDWR, false)) return;
    dc_sqs.k = SQ_WIN - mb;
}

/* ---- KOS's sq.c, with its mutex where dc_sq_run can look at it and a count of its users (KallistiOS kernel/arch/dreamcast/hardware/sq.c, C. A. Kieschnick, F. Girgis,
 * A. Barajas, R. Rostovtsev, D. Haase; KOS licence).  All of that file's functions are here, so the library's object is not linked. */
#define QACR ((volatile uint32_t *)0xFF000038u)
#define NEST 8
static void *sq_to[NEST];
static void sq_aim(void *dest) {
    if (mmu_enabled()) mmu_set_sq_addr(dest);
    else QACR[0] = QACR[1] = (uint32_t)(uintptr_t)dest >> 24 & 0x1Cu;
}
uint32_t *sq_lock(void *dest) {
    mutex_lock(&dc_sqs.m);
    dc_sqs.gen++;
    if (dc_sqs.m.count > NEST) { printf("sq_lock: %d deep\n", dc_sqs.m.count); arch_abort(); }
    sq_to[dc_sqs.m.count - 1] = dest;
    sq_aim(dest);
    return (uint32_t *)(MEM_AREA_SQ_BASE | ((uintptr_t)dest & (mmu_enabled() ? 0x000FFFE0u : 0x03FFFFE0u)));
}
void sq_unlock(void) {
    if (!dc_sqs.m.count) return;
    if (dc_sqs.m.count > 1) sq_aim(sq_to[dc_sqs.m.count - 2]);
    mutex_unlock(&dc_sqs.m);
}
void sq_wait(void) { volatile uint32_t *d = (volatile uint32_t *)MEM_AREA_SQ_BASE; dc_sqs.gen++; d[0] = d[8] = 0; }
void *sq_cpy(void *dest, const void *src, size_t n) {
    const uint32_t *s = src;
    uint8_t *to = dest;
    for (n >>= 5; n;) {
        const size_t nb = n > 0x8000 ? 0x8000 : n;     /* (the window is 2 MiB, dest anywhere in its first) */
        uint32_t *d = sq_lock(to);
        to += nb * 32; n -= nb;
        if ((uintptr_t)s & 7) for (size_t i = nb; i--; d += 8, s += 8) {
            dcache_pref_line(s + 8);
            for (int k = 0; k < 8; k++) d[k] = s[k];
            sq_flush(d);
        } else { sq_fast_cpy(d, s, nb); s += nb * 8; }
        sq_unlock();
    }
    return dest;
}
void *sq_set32(void *dest, uint32_t c, size_t n) {
    uint8_t *to = dest;
    for (n >>= 5; n;) {
        const size_t nb = n > 0x8000 ? 0x8000 : n;
        uint32_t *d = sq_lock(to);
        to += nb * 32; n -= nb;
        for (size_t i = nb; i--; d += 8) { for (int k = 0; k < 8; k++) d[k] = c; sq_flush(d); }
        sq_unlock();
    }
    return dest;
}
void *sq_set16(void *dest, uint32_t c, size_t n) { return sq_set32(dest, (c & 0xFFFFu) * 0x10001u, n); }
void *sq_set(void *dest, uint32_t c, size_t n) { return sq_set32(dest, (c & 0xFFu) * 0x1010101u, n); }
void sq_clr(void *dest, size_t n) { sq_set32(dest, 0, n); }
