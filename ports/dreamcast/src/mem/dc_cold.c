/* dc_cold: disc-backed demand paging of cold translated code (see dc_cold.h, docs/MEMORY_FIT.md). */
#include "dc_cold.h"
#include "dc_vmem.h"
#include "../platform/dc_disc.h"
#include <malloc.h>
#include <stdio.h>
#include <string.h>
#include <kos/thread.h>

/* coldsplit.py linker-script symbols (the assembler names: SH-ELF prepends '_' to C names, so name them explicitly) */
extern char __cold_start[] __asm__("__cold_start") __attribute__((weak));
extern char __cold_end[] __asm__("__cold_end") __attribute__((weak));

static dc_disc_file cold_file;
static uint32_t cold_lo, cold_hi;
static uint32_t pageins, reads_failed;
static struct { const char *label; uint32_t n; } by_thread[8];   /* page-ins per faulting thread (KOS label) */

static void count_thread(void) {
    const char *l = thd_current ? thd_current->label : "?";
    for (int i = 0; i < 8; i++) {
        if (!by_thread[i].label) by_thread[i].label = l;
        if (by_thread[i].label == l) { by_thread[i].n++; return; }
    }
}

/* THREAD fill: runs on the faulting thread (normal context, may block). One 64 KiB page = 32 sectors, queued at
 * the front of the dc_disc request queue so a page-in is not stuck behind bulk AFS/ADX reads. The page past the
 * end of COLD.BIN is partially filled (rest zeroed). */
static uint8_t seen[64];                                /* 512 pages = 32 MiB of .cold */
static uint32_t distinct;
static int cold_fill(void *dst, uint32_t va, uint32_t len, void *arg) {
    (void)arg;
    uint32_t off = va - cold_lo, nsct, avail;
    if (off >= cold_file.size) return -1;
    avail = cold_file.size - off;
    if (avail > len) avail = len;
    nsct = (avail + 2047) / 2048;
    dc_disc_req r;
    memset(&r, 0, sizeof r);
    r.lba = cold_file.lba + off / 2048;
    r.nsct = nsct;
    r.buf = dst;
    int rc;
#ifdef DC_COLD_DEBUG
    printf("cold: fill va %08lx lba %lu nsct %lu dst %p\n", (unsigned long)va, (unsigned long)r.lba, (unsigned long)nsct, dst);
#endif
    if (dc_disc_submit(&r, 1) == 0) rc = dc_disc_wait(&r);
    else rc = dc_disc_read(&cold_file, off / 2048, nsct, dst);   /* no reader thread: synchronous path */
#ifdef DC_COLD_DEBUG
    printf("cold: fill done rc %d first word %08lx\n", rc, (unsigned long)*(volatile uint32_t *)dst);
#endif
    if (rc != 0) { reads_failed++; return -1; }
    if (nsct * 2048 < len) memset((char *)dst + nsct * 2048, 0, len - nsct * 2048);
    pageins++;
    {   uint32_t pg = off / DC_VM_FRAME;   /* distinct pages ever loaded = cold working set beyond the hot list */
        if (pg < sizeof seen * 8 && !(seen[pg >> 3] & (1u << (pg & 7)))) { seen[pg >> 3] |= (uint8_t)(1u << (pg & 7)); distinct++; }
    }
    count_thread();
    return 0;
}

#ifdef DC_COLD_REPORT   /* test builds: print the counters every DC_COLD_REPORT seconds while page-ins happen */
/* Heap touch census (test builds only; docs/MEMORY_FIT.md section 11): 64 KiB pages of the game heap block (base/size
 * at gp-0x52F4/-0x52F0, 12 descriptors at 0x00877280) holding any non-zero word. Lower bound of the RAM that a
 * demand-zero backing of the PS2 heap layout would have allocated so far (pages keep their content, like PS2). */
#define HC_W32(a) (*(volatile uint32_t *)(uintptr_t)(a))
static uint32_t heap_hw, heap_last;
static void heap_census(int force) {
    uint32_t base = HC_W32(0x00872C7Cu), size = HC_W32(0x00872C80u);
    if (!base || !size || size > 0x4000000u) return;
    uint32_t lo = base & ~0xFFFFu, hi = (base + size + 0xFFFFu) & ~0xFFFFu, n = 0;
    static uint8_t nz[1024], ever[1024];   /* ever: page non-zero at any sample (union = pages a demand-backed heap needs) */
    uint32_t ne = 0;
    for (uint32_t p = lo, k = 0; p < hi && k < sizeof nz; p += 0x10000, k++) {
        const volatile uint32_t *w = (const volatile uint32_t *)(uintptr_t)p; unsigned i = 0;
        while (i < 0x4000 && !w[i]) i++;
        nz[k] = i < 0x4000; n += nz[k]; ever[k] |= nz[k]; ne += ever[k];
    }
    if (n > heap_hw) heap_hw = n;
    if (!force && n == heap_last) return;
    heap_last = n;
    printf("heapscan: block %08lx+%06lx: %lu of %lu pages non-zero (%lu KiB), high water %lu KiB, ever %lu KiB |",
           (unsigned long)base, (unsigned long)size, (unsigned long)n, (unsigned long)((hi - lo) >> 16),
           (unsigned long)(n * 64), (unsigned long)(heap_hw * 64), (unsigned long)(ne * 64));
    for (int h = 0; h < 12; h++) {   /* heap h: pages non-zero now / ever / spanned, in the CURRENT layout */
        uint32_t b = HC_W32(0x00877280u + h * 0x30), s = HC_W32(0x00877280u + h * 0x30 + 4), c = 0, e = 0, t = 0;
        for (uint32_t p = b & ~0xFFFFu; p < b + s && p >= lo && p < hi; p += 0x10000) {
            t++; c += nz[(p - lo) >> 16]; e += ever[(p - lo) >> 16];
        }
        printf(" %d:%lu/%lu/%lu", h, (unsigned long)c, (unsigned long)e, (unsigned long)t);
    }
    printf("\n");
}
static void *reporter(void *a) {
    (void)a;
    uint32_t last = 0;
    for (;;) {
        thd_sleep(DC_COLD_REPORT * 1000);
        if (pageins != last) { last = pageins; dc_cold_stats(); }
        heap_census(0);
    }
    return NULL;
}
#endif

/* dc_psmem sizes the PS2 heap from the free KOS heap: it calls this first (weak ref), so the frame pool is taken
 * before the heap and the KOS reserve stays intact (a pool allocated after the heap fails on 16 MiB: the heap's
 * 1 MiB alignment slack and the free-list fragments are counted as free but cannot hold a 1 MiB pool). */
static void *pre_pool;
static unsigned pre_n;
int dc_cold_prealloc(unsigned nframes) {
    if (!__cold_start || (uintptr_t)__cold_end == (uintptr_t)__cold_start) return 0;
    if (!pre_pool && (pre_pool = memalign(DC_VM_FRAME, nframes * DC_VM_FRAME))) pre_n = nframes;
    return pre_pool ? 0 : -1;
}

int dc_cold_contains(uint32_t addr) { return addr - cold_lo < cold_hi - cold_lo; }

int dc_cold_init(const char *path, unsigned nframes) {
    if (!__cold_start || (uintptr_t)__cold_end == (uintptr_t)__cold_start) return 0;
    cold_lo = (uint32_t)(uintptr_t)__cold_start;
    cold_hi = (uint32_t)(uintptr_t)__cold_end;
    if (dc_disc_open(path, &cold_file) != 0 || cold_file.size < cold_hi - cold_lo) {
        printf("cold: %s missing or smaller than .cold (%lu bytes)\n", path, (unsigned long)(cold_hi - cold_lo));
        return -1;
    }
    void *pool = pre_pool && pre_n == nframes ? pre_pool : NULL;
    if (!pool) { free(pre_pool); pre_pool = NULL; pool = memalign(DC_VM_FRAME, nframes * DC_VM_FRAME); }
    if (!pool) { printf("cold: no memory for %u frames\n", nframes); return -1; }
    if (dc_vm_init(pool, nframes) != 0) return -1;
    dc_vm_noblock_thread("gdrom");                       /* dc_disc reader: a page-in there would wait for itself */
    uint32_t size = (cold_hi - cold_lo + DC_VM_FRAME - 1) & ~(DC_VM_FRAME - 1);
    if (dc_vm_add_paged(cold_lo, size, NULL, cold_fill, NULL) != 0) { printf("cold: add_paged failed\n"); return -1; }
#ifdef DC_COLD_REPORT
    thd_create(1, reporter, NULL);                       /* detached, default priority */
#endif
    printf("cold: .cold %#lx..%#lx (%lu KiB) paged from %s, %u x 64 KiB frames\n", (unsigned long)cold_lo,
           (unsigned long)cold_hi, (unsigned long)((cold_hi - cold_lo) >> 10), path, nframes);
    return 0;
}

void dc_cold_stats(void) {
    printf("cold: pageins %lu (distinct pages %lu = %lu KiB, fill %lu us total), evictions %lu, resident TLB reloads %lu, read errors %lu, fatal %lu\n",
           (unsigned long)pageins, (unsigned long)distinct, (unsigned long)(distinct * 64),
           (unsigned long)(dc_vm_stats.thread_fill_ns / 1000), (unsigned long)dc_vm_stats.evictions,
           (unsigned long)dc_vm_stats.miss_paged_resident, (unsigned long)reads_failed, (unsigned long)dc_vm_stats.fatal);
    for (int i = 0; i < 8 && by_thread[i].label; i++) printf("cold: pageins on thread '%s': %lu\n", by_thread[i].label, (unsigned long)by_thread[i].n);
#ifdef DC_COLD_REPORT
    heap_census(1);
#endif
}
