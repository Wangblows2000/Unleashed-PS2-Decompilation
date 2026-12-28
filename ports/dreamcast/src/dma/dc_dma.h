/* Dreamcast transfer primitives (DMA workstream). Measurements and the transfer ledger: docs/DMA.md.
 *
 * Engines
 *   DC_DMA_PVR : SH-4 DMAC ch2 -> PowerVR2 (TA polygon FIFO, texture VRAM 64/32-bit path, YUV converter).
 *   DC_DMA_AICA: G2 DMA ch0 (Holly) -> AICA sound RAM (uploads).
 * Each engine has one FIFO queue. Requests complete in submission order. Every user of SH-4 DMAC ch2 or G2 DMA ch0
 * must go through this module (KOS pvr_dma_* / spu_dma_transfer called directly return EINPROGRESS while a queued
 * request runs, and this queue would stall on theirs).
 *
 * Synchronisation rules
 *  1. The source buffer is written back from the operand cache at submit time (on the caller's pointer, so 4 KiB
 *     pages with cache synonyms are handled). The CPU must not modify it until the ticket is done.
 *  2. Completion callbacks run in interrupt context: no blocking, no malloc/free, no printf, no SQ/mutex use.
 *     Set DC_DMA_FREE_SRC to have the module free() a malloc/memalign source in thread context after completion
 *     (deferred to the next dc_dma_* call from a thread, or dc_dma_poll()).
 *  3. TA (all that may not happen beside a ch2 DMA: docs/DMA.md "What the CPU may do while channel 2 runs"):
 *     a TA transfer must be complete before the CPU writes anything to the TA (pvr_list_finish(), pvr_prim(), SQ
 *     writes): dc_dma_wait(DC_DMA_PVR, ticket) first. More transfers may be queued behind it, a list's end too.
 *  4. Texture: a VRAM upload must be complete before a scene that samples it is rendered: queued before the transfer
 *     with the end of that scene's last list (pvr_ta.c list_end), or waited for before an end by store queue.
 *  5. Sound RAM: the AICA reads the samples asynchronously; wait for the ticket before starting a channel on them.
 *     CPU PIO to the G2 bus during a G2 DMA must use KOS g2_* / snd_* accessors (g2_lock suspends the DMA).
 *  6. Sources may be any mapped CPU pointer: KOS P1/P2 heap/static buffers or PS2-original addresses mapped by
 *     dc_psmem (P0 + UTLB). Requests are split where the physical backing is not contiguous.
 *
 * Constraints (checked; violations return ticket 0 and count in dc_dma_stats.rejected)
 *   PVR : src 32-byte aligned, len multiple of 32 (DMAC 32-byte units).
 *   AICA: src 32-byte aligned, aram offset 32-byte aligned; a len % 32 tail (rounded up to 4) is written by PIO. */
#ifndef DC_DMA_H
#define DC_DMA_H
#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

enum { DC_DMA_PVR = 0, DC_DMA_AICA = 1, DC_DMA_NENGINES = 2 };
enum dc_dma_pvr_dst { DC_DMA_TA = 0, DC_DMA_VRAM64 = 1, DC_DMA_VRAM32 = 2, DC_DMA_YUV = 3 };
enum { DC_DMA_FREE_SRC = 1, DC_DMA_CLEAN = 2 };   /* CLEAN: the caller has written the range back (dc_dma_wback) and not touched it since */

typedef uint32_t dc_dma_ticket;                 /* per-engine sequence number, 0 = rejected */
typedef void (*dc_dma_cb)(void *arg);           /* interrupt context (rule 2) */

/* Idempotent. Needs pvr_init() (PVR engine) and the KOS SPU / G2 DMA init (done here if missing). */
int dc_dma_init(void);

/* ---------------- address translation / cache ---------------- */
/* 29-bit physical address of a CPU pointer (P1/P2/P3: mask; P0 with MMU on: UTLB lookup). *contig (optional): bytes
 * from p that are physically contiguous (page end, merged across physically adjacent pages). 0xFFFFFFFF if unmapped. */
uint32_t dc_dma_phys(const void *p, size_t *contig);
/* Operand-cache maintenance on a virtual range. Above the measured threshold the whole cache is processed instead
 * (DC_DMA_WBACK_ALL_MIN / DC_DMA_PURGE_ALL_MIN, see docs/DMA.md). */
void dc_dma_wback(const void *p, size_t n);     /* device will read the range (DMA source) */
void dc_dma_purge(const void *p, size_t n);     /* write back + invalidate (device will write the range: DMA dest) */

/* ---------------- CPU copies ---------------- */
/* RAM -> RAM bulk copies: plain memcpy (src/platform/dc_memfast.c runs SH4ZAM movca.l + FMOV.D blocks where exact). */
/* Store-queue burst copy to an external area (VRAM 0xA4/0xA5xxxxxx or texture path 0x11/0x13xxxxxx, TA 0x10000000,
 * main RAM, sound RAM 0xA0800000+). dst 32-byte aligned, src 4-byte aligned, n multiple of 32. Synchronous. */
void dc_sq_copy(void *hw_dst, const void *src, size_t n);
/* Sound RAM by store queues (G2 FIFO handled; KOS spu_memload_sq). Synchronous. */
void dc_sq_copy_aram(uint32_t aram_off, const void *src, size_t n);

/* ---------------- asynchronous DMA ---------------- */
/* PVR: dst_off = VRAM offset or pvr_ptr_t (DC_DMA_VRAM64/32), ignored for TA/YUV. */
dc_dma_ticket dc_dma_pvr(const void *src, uint32_t dst_off, size_t len, int kind, unsigned flags, dc_dma_cb cb, void *arg);
dc_dma_ticket dc_dma_aica(uint32_t aram_off, const void *src, size_t len, unsigned flags, dc_dma_cb cb, void *arg);
int  dc_dma_done(int engine, dc_dma_ticket t);  /* nonzero when t (and everything before it) completed */
void dc_dma_wait(int engine, dc_dma_ticket t);  /* thread context only */
dc_dma_ticket dc_dma_last(int engine);          /* last ticket issued (0 if none) */
void dc_dma_wait_all(void);
int  dc_dma_busy(int engine);                   /* requests queued or running */
int  dc_dma_ta_busy(void);                      /* one of them for the TA (dev checks) */
/* Store queues and the TA / texture port (0x10000000-0x13FFFFFF): no CPU burst may go there while a PVR DMA runs (the DMA
 * loses data; System Architecture, ch2-DMA), nor before the port's FIFO is empty (same document, SH-4 access table).
 * __wrap_mmu_set_sq_addr (src/platform/dc_sqmmu.c), which every sq_lock passes with KOS's store queue mutex held, calls
 * dc_dma_sq for every destination (pa: physical): for that port it returns once the PVR queue and the FIFO are empty. The
 * other direction: a request from another thread is not queued before that burst is over (enqueue, store queue mutex).
 * dc_dma_fifo: the FIFO part alone, for a burst after a DMA of the same thread inside one sq_lock (pvr_ta.c). */
void dc_dma_sq(uint32_t pa);
void dc_dma_fifo(void);
void dc_dma_poll(void);                         /* deferred frees + restarts a queue stalled by a foreign user */

typedef struct {
    uint32_t reqs[DC_DMA_NENGINES], chunks[DC_DMA_NENGINES], bytes[DC_DMA_NENGINES], rejected, start_fail, waits;
    uint64_t wait_ns, wback_ns;
    uint32_t sq4_fifo, sq4_fifo_stuck, sq4_hold;   /* bursts that found the FIFO not empty; still not after 1 ms (sent anyway); requests held for another thread's burst */
    uint32_t end_start;                         /* PVR DMAs that ended with SAR2 at the start, while no DMA has ever moved it (Flycast: all) */
    uint32_t sq4, sq4_wait, model_us;           /* dc_dma_sq to that port: calls, waited; all waits for PVR DMAs if they took 5 ns a byte (dc_dma.c model_wait) */
    uint32_t end_bad, end_sar, end_tcr, end_len;   /* PVR DMAs whose SAR2 / TCR2 did not end at the request's end; the last one: SAR2 - start, TCR2, bytes */
    uint32_t ta_err[2];                         /* interrupts that found the TA's input FIFO overflow [0], illegal parameter [1] raised (dc_dma.c ta_err) */
    uint32_t end_early, end_lost;               /* PVR DMA: end events while the transfer still ran (dropped); transfers over whose event never came (taken in a wait) */
} dc_dma_stats_t;
extern dc_dma_stats_t dc_dma_stats;

/* Whole-cache thresholds (bytes): range operation below, whole-cache operation at or above. */
#ifndef DC_DMA_WBACK_ALL_MIN
#define DC_DMA_WBACK_ALL_MIN (64u << 10)
#endif
#ifndef DC_DMA_PURGE_ALL_MIN
#define DC_DMA_PURGE_ALL_MIN (40u << 10)
#endif

/* Replacements for the game's EE memcpy 0x0067EB10 / memmove 0x0067EBC0 (dc_gmem.c; mapped by src/game/sdk_map.txt).
 * Same arguments/result as the translated originals, including every overlap case (memcpy = forward byte copy). */
uint32_t dc_game_memcpy(uint32_t dst, uint32_t src, uint32_t n);
uint32_t dc_game_memmove(uint32_t dst, uint32_t src, uint32_t n);

#ifdef __cplusplus
}
#endif
#endif
