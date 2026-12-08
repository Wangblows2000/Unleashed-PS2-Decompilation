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
    count_thread();
    return 0;
}

#ifdef DC_COLD_REPORT   /* test builds: print the counters every DC_COLD_REPORT seconds while page-ins happen */
static void *reporter(void *a) {
    (void)a;
    uint32_t last = 0;
    for (;;) {
        thd_sleep(DC_COLD_REPORT * 1000);
        if (pageins != last) { last = pageins; dc_cold_stats(); }
    }
    return NULL;
}
#endif

int dc_cold_contains(uint32_t addr) { return addr - cold_lo < cold_hi - cold_lo; }

int dc_cold_init(const char *path, unsigned nframes) {
    if (!__cold_start || (uintptr_t)__cold_end == (uintptr_t)__cold_start) return 0;
    cold_lo = (uint32_t)(uintptr_t)__cold_start;
    cold_hi = (uint32_t)(uintptr_t)__cold_end;
    if (dc_disc_open(path, &cold_file) != 0 || cold_file.size < cold_hi - cold_lo) {
        printf("cold: %s missing or smaller than .cold (%lu bytes)\n", path, (unsigned long)(cold_hi - cold_lo));
        return -1;
    }
    void *pool = memalign(DC_VM_FRAME, nframes * DC_VM_FRAME);
    if (!pool) { printf("cold: no memory for %u frames\n", nframes); return -1; }
    if (dc_vm_init(pool, nframes) != 0) return -1;
    dc_vm_noblock_thread("gdrom");                       /* dc_disc reader: a page-in there would wait for itself */
    uint32_t size = (cold_hi - cold_lo + DC_VM_FRAME - 1) & ~(DC_VM_FRAME - 1);
    if (dc_vm_add_paged(cold_lo, size, NULL, cold_fill, NULL) != 0) { printf("cold: add_paged failed\n"); return -1; }
#ifdef DC_COLD_REPORT
    thd_create(1, reporter, NULL);
#endif
    printf("cold: .cold %#lx..%#lx (%lu KiB) paged from %s, %u x 64 KiB frames\n", (unsigned long)cold_lo,
           (unsigned long)cold_hi, (unsigned long)((cold_hi - cold_lo) >> 10), path, nframes);
    return 0;
}

void dc_cold_stats(void) {
    printf("cold: pageins %lu (fill %lu us total), evictions %lu, resident TLB reloads %lu, read errors %lu, fatal %lu\n",
           (unsigned long)pageins, (unsigned long)(dc_vm_stats.thread_fill_ns / 1000), (unsigned long)dc_vm_stats.evictions,
           (unsigned long)dc_vm_stats.miss_paged_resident, (unsigned long)reads_failed, (unsigned long)dc_vm_stats.fatal);
    for (int i = 0; i < 8 && by_thread[i].label; i++) printf("cold: pageins on thread '%s': %lu\n", by_thread[i].label, (unsigned long)by_thread[i].n);
}
