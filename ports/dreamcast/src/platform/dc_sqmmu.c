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
#include "../dma/dc_dma.h"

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
extern void __real_mmu_init_basic(void);
void __wrap_mmu_init_basic(void) { sq_now = 1; __real_mmu_init_basic(); }   /* writes both entries itself */
