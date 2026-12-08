/* dc_vmem: software-refilled SH-4 TLB with mixed page sizes and demand-paged regions (docs/MEMORY_FIT.md).
 *
 * Regions are registered once at boot; a UTLB miss (instruction or data) on a registered virtual address loads the
 * entry with LDTLB into a replaceable UTLB slot (MMUCR.URC, below KOS's wired static entries) and re-executes the
 * access. Two kinds:
 *  - DIRECT: fixed physical backing (PS2 data window, heap pages, EE uncached alias views, scratchpad). Replaces
 *    wired static entries, so the 64-entry UTLB becomes a cache instead of being full.
 *  - PAGED: backing store (read-only code/data image) loaded on demand into a pool of 64 KiB frames, clock
 *    replacement. SYNC fill runs inside the miss exception (RAM copy / decompression); THREAD fill runs in the
 *    faulting thread's context (the miss redirects the thread to a pager entry, which may block on GD-ROM I/O, then
 *    a trap restores the complete original register context and the access is retried).
 *
 * Rules:
 *  - Exception context: miss handlers touch only P1/P2 memory; SYNC fill callbacks must not touch P0 addresses, block,
 *    or take locks. THREAD fill callbacks run in normal thread context (may block).
 *  - A THREAD-filled page faulted with interrupts masked (SR.IMASK != 0, e.g. inside ps2_di) or with SR.BL set cannot
 *    block: the region must also give a SYNC fill, otherwise the fault is fatal. The same for a fault on a "no-block"
 *    thread (dc_vm_noblock_thread: the dc_disc reader, which would wait for its own page-in). Fatal faults are
 *    reported (reason, address, 64 KiB page, PC, PR, SR, thread) and the system stops (arch_abort) instead of
 *    hanging. (SR.BL=1 at a TLB miss is a hardware reset on the SH-4 and a fault inside a KOS IRQ handler is a KOS
 *    "double fault" panic: neither reaches dc_vmem; tests/mem/pinned.py keeps such code resident.)
 *  - PAGED regions are read-only (writes raise a protection-violation exception = bug).
 *  - Frames are 64 KiB and 64 KiB aligned: P1 and P0 views of a frame share operand/instruction cache index bits, so
 *    no cache synonyms; the I-cache is invalidated after every page-in.
 *  - Game code never runs in a KOS IRQ, so misses never nest inside other exceptions. */
#ifndef DC_VMEM_H
#define DC_VMEM_H
#include <stdint.h>
#include <stddef.h>
#ifdef __cplusplus
extern "C" {
#endif

enum { DC_VM_1K = 0, DC_VM_4K = 1, DC_VM_64K = 2, DC_VM_1M = 3 };   /* SH-4 page size codes */
enum { DC_VM_RO = 2, DC_VM_RW = 3 };                                 /* PR field (privileged + user) */
#define DC_VM_FRAME (64u << 10)

/* fill one page: dst = P1 frame address, va = page virtual address, len = DC_VM_FRAME; 0 = ok */
typedef int (*dc_vm_fill_fn)(void *dst, uint32_t va, uint32_t len, void *arg);

int dc_vm_init(void *frame_pool, unsigned nframes);   /* pool: nframes x 64 KiB, 64 KiB aligned, P1 (NULL, 0 = DIRECT only).
                                                       * First call registers the handlers; a later call only sets the pool
                                                       * (no paged page resident yet). Turns the MMU on if it is off. */
int dc_vm_add_direct(uint32_t va, uint32_t phys, uint32_t size, int pgsz, int prot, int cached);
int dc_vm_add_paged(uint32_t va, uint32_t size, dc_vm_fill_fn sync_fill, dc_vm_fill_fn thread_fill, void *arg);
void dc_vm_flush(void);                                /* drop all dynamic UTLB entries (not the wired ones) */

/* Threads that must never block in a page-in, matched by KOS thread label (max 4; e.g. "gdrom" = dc_disc reader). */
int dc_vm_noblock_thread(const char *label);
uint32_t dc_vm_phys(uint32_t va, uint32_t *run);       /* DMA: physical address (DIRECT; PAGED if resident), 0xFFFFFFFF none */
int dc_vm_owns(uint32_t va);                           /* va lies in a DIRECT or PAGED region (its misses are serviced) */
int dc_vm_resident(uint32_t va);                       /* PAGED page of va is resident in a frame (diagnostics/tests) */

/* fatal (unserviceable) fault report. Without a hook: printed, then arch_abort(). A hook (tests) that returns
 * nonzero has repaired the faulting context (e.g. skipped the access) and execution resumes from it. */
enum { DC_VM_F_MASKED = 1, DC_VM_F_BL, DC_VM_F_NOBLOCK, DC_VM_F_NOFRAME, DC_VM_F_FILL, DC_VM_F_WRITE, DC_VM_F_OUTSIDE, DC_VM_F_NFAULT };
typedef struct { int reason; const char *why, *thread; uint32_t va, page, pc, pr, sr; } dc_vm_fatal_t;
extern int (*dc_vm_fatal_hook)(const dc_vm_fatal_t *f, void *irq_ctx);   /* irq_ctx: irq_context_t * */
extern dc_vm_fatal_t dc_vm_last_fatal;

typedef struct {
    uint32_t miss_direct, miss_paged_resident, pageins_sync, pageins_thread, evictions, fatal;
    uint64_t sync_fill_ns, thread_fill_ns;
} dc_vm_stats_t;
extern dc_vm_stats_t dc_vm_stats;

#ifdef __cplusplus
}
#endif
#endif
