/* End-to-end test of disc-backed cold-code paging: coldsplit.py linker split -> COLD.BIN on a test GDI ->
 * dc_cold_init (dc_vmem THREAD fill through dc_disc) -> calls into .cold with a 4-frame pool for 12 pages.
 * Run (needs real TLB misses): FLYCAST_FULLMMU=1 OUT=build-mem/run_cold tools/run_flycast.sh build-mem/coldtest_gdi/disc.gdi 900 "UNLEASHED-DC: exit" */
#include <kos.h>
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include "mem/dc_cold.h"
#include "mem/dc_vmem.h"
#include "platform/dc_disc.h"
#include "mem/dc_lzp.h"

extern int (*const cf_tab[11])(int);
int cf_chain(int d, int x);
int cf_0(int), cf_10(int);
__attribute__((noipa)) int cf_hot(int x) { return x * 7 + 1; }   /* resident (hot list) */
static int ref(int n, int x) { return (int)(x * (n + 3) + (int)((0x13570000u + n) & 0xFFFF)) ^ (int)0x2468ACE0; }
static int ref_chain(int d, int x) { return d < 0 ? x * 7 + 1 : ref(d, x) + ref_chain(d - 1, x + 1); }
extern const uint32_t cf_blob[16384];
static uint32_t blob_word(int i) {   /* = the Makefile's coldblob.inc generator */
    static uint32_t x = 0x12345678u; static int at = 0;
    if (i == 0) { x = 0x12345678u; at = 0; }
    for (; at <= i && i < 8192; at++) { x ^= x << 13; x ^= x >> 17; x ^= x << 5; }
    return i < 8192 ? x : ((uint32_t)i * 0x9E3779B9u) >> 20;
}

static int fails;
#define CHECK(name, cond, ...) do { if (cond) printf("TEST %s PASS\n", name); else { fails++; printf("TEST %s FAIL ", name); printf(__VA_ARGS__); printf("\n"); } } while (0)

static volatile int thr_bad;
static void *thr(void *a) {
    int seed = (int)(intptr_t)a;
    for (int i = 0; i < 40; i++) {   /* ~50 ms per emulated GD-ROM page-in: keep the run short */
        int n = (seed * 7 + i * 5) % 11;
        if (cf_tab[n](i) != ref(n, i)) thr_bad++;
        if ((i & 7) == 0) thd_pass();
    }
    return NULL;
}

/* fatal-fault detection (dc_vmem fatal_r): a hook stands in for the report-and-stop, skips the probing load and
 * records the report. probe(): one 16-bit load from va into r0 at a known instruction. */
static volatile int hooked;
static dc_vm_fatal_t got;
static int fatal_hook(const dc_vm_fatal_t *f, void *c) {
    irq_context_t *ctx = (irq_context_t *)c;
    got = *f; hooked++;
    ctx->pc += 2;                                     /* skip mov.l @r4,r0 */
    ctx->r[0] = 0xFA7A1u;
    return 1;
}
static uint32_t __attribute__((noinline)) probe(uint32_t va) {
    register uint32_t a __asm__("r4") = va;
    register uint32_t v __asm__("r0");
    __asm__ volatile("mov.l @r4,r0" : "=r"(v) : "r"(a) : "memory");
    return v;
}
static uint32_t cold_nonresident(void) {
    for (int n = 0; n < 11; n++) if (!dc_vm_resident((uint32_t)(uintptr_t)cf_tab[n])) return (uint32_t)(uintptr_t)cf_tab[n];
    return 0;
}
static volatile uint32_t rd_va, rd_val;
static void reader_done(dc_disc_req *r) { (void)r; rd_val = probe(rd_va); }   /* runs on the dc_disc reader thread */

int main(int argc, char **argv) {
    (void)argc; (void)argv;
    printf("COLDTEST START\n");
    CHECK("disc_init", dc_disc_init() == 0, "dc_disc_init");
    /* psmem integration order: DIRECT regions first (dc_vm_init(NULL, 0), PS2 heap page + uncached alias view at
     * the original addresses), then dc_cold_init adds the frame pool */
    static uint8_t heap1m[1 << 20] __attribute__((aligned(1 << 20)));
    CHECK("direct_init", dc_vm_init(NULL, 0) == 0
          && dc_vm_add_direct(0x00A00000u, (uintptr_t)heap1m & 0x1FFFFFFFu, 1 << 20, DC_VM_1M, DC_VM_RW, 1) == 0
          && dc_vm_add_direct(0x20A00000u, (uintptr_t)heap1m & 0x1FFFFFFFu, 1 << 20, DC_VM_1M, DC_VM_RW, 1) == 0, "direct");
    pvr_init_defaults();   /* dc_cold's L2 (pages in VRAM) allocates with pvr_mem_malloc */
    CHECK("cold_init", dc_cold_init("COLD.BIN", 4) == 0, "dc_cold_init");
    {   /* COLD.BIN pages (CLZ1 for coldtest, plain for coldtest_fatal): each page read in place by dc_lzp_read_page
         * (DMA to the frame end, decode towards its start) equals the paged .cold bytes (L2 head: dc_lzp_read_pages) */
        static uint8_t fr[DC_VM_FRAME] __attribute__((aligned(32)));
        dc_disc_file cf;
        uint32_t np = 0, bad = 0;
        int okp = dc_disc_open("COLD.BIN", &cf) == 0;
        for (uint32_t a = DC_COLD_VMA; okp && dc_cold_contains(a); a += DC_VM_FRAME, np++) {
            okp = dc_lzp_read_page(&cf, np, fr, 1) > 0;
            for (uint32_t k = 0; okp && k < DC_VM_FRAME && dc_cold_contains(a + k); k += 4)
                if (*(const uint32_t *)(fr + k) != *(volatile const uint32_t *)(uintptr_t)(a + k)) bad++;
        }
        CHECK("lzp_pages", okp && np > 1 && !bad, "ok %d pages %lu bad words %lu", okp, (unsigned long)np, (unsigned long)bad);
        printf("INFO lzp: %lu pages, %lu decoded %lu us each, %lu sectors for %lu plain\n", (unsigned long)np,
               (unsigned long)dc_lzp_stats.pages, (unsigned long)(dc_lzp_stats.pages ? dc_lzp_stats.dec_us / dc_lzp_stats.pages : 0),
               (unsigned long)dc_lzp_stats.sct, (unsigned long)dc_lzp_stats.plain_sct);
    }
    volatile uint32_t *ps2 = (volatile uint32_t *)0x00A00000u, *ps2u = (volatile uint32_t *)0x20A00000u;
    for (int i = 0; i < 4096; i++) ps2[i * 64] = 0xC0DE0000u + i;
    CHECK("ranges", dc_cold_contains((uint32_t)(uintptr_t)cf_0) && dc_cold_contains((uint32_t)(uintptr_t)cf_chain)
          && !dc_cold_contains((uint32_t)(uintptr_t)cf_hot) && (uint32_t)(uintptr_t)cf_0 >= DC_COLD_VMA,
          "cf_0 %p cf_chain %p cf_hot %p", (void *)cf_0, (void *)cf_chain, (void *)cf_hot);
    uint64_t t0 = timer_ns_gettime64();
    int ok = 1;
    for (int n = 0; n < 11; n++) if (cf_tab[n](n * 3 - 7) != ref(n, n * 3 - 7)) ok = 0;
    uint64_t t_first = timer_ns_gettime64() - t0;
    CHECK("first_calls", ok, "mismatch");
    printf("INFO 11 first calls (page-ins) %lu us total, %lu us each (emulator)\n", (unsigned long)(t_first / 1000), (unsigned long)(t_first / 11000));
    ok = 1;
    for (int r = 0; r < 3; r++) for (int n = 10; n >= 0; n--) if (cf_tab[n](r + n) != ref(n, r + n)) ok = 0;
    CHECK("evict_refetch", ok && dc_vm_stats.evictions > 0, "ok %d evictions %lu", ok, (unsigned long)dc_vm_stats.evictions);
    CHECK("chain_deeper_than_pool", cf_chain(10, 5) == ref_chain(10, 5), "chain %d want %d", cf_chain(10, 5), ref_chain(10, 5));
    kthread_t *t1 = thd_create(0, thr, (void *)1), *t2 = thd_create(0, thr, (void *)2);
    thd_join(t1, NULL); thd_join(t2, NULL);
    CHECK("threads", thr_bad == 0, "bad %d", thr_bad);
    t0 = timer_ns_gettime64();
    for (int i = 0; i < 1000; i++) (void)cf_hot(i);
    int s = 0; for (int i = 0; i < 1000; i++) s += cf_tab[3](i);
    uint64_t t_res = timer_ns_gettime64() - t0;
    CHECK("resident_sum", s == ({ int z = 0; for (int i = 0; i < 1000; i++) z += ref(3, i); z; }), "sum");
    printf("INFO 2000 resident calls %lu us (emulator)\n", (unsigned long)(t_res / 1000));
    ok = 1;
    dcache_wback_range(0x00A00000u, 1 << 20);
    for (int i = 0; i < 4096; i++) if (ps2u[i * 64] != 0xC0DE0000u + i || heap1m[i * 256] != (uint8_t)(i & 0xFF)) ok = 0;
    CHECK("direct_regions_during_paging", ok, "direct data mismatch");
    {   /* a page that is several chained requests in a DCC1 COLD.BIN (data read from .cold, after evictions) */
        uint32_t bad = 0, pins = dc_vm_stats.pageins_thread;
        for (int i = 0; i < 16384; i++) if (cf_blob[i] != blob_word(i)) bad++;
        CHECK("blob_page", bad == 0 && dc_cold_contains((uint32_t)(uintptr_t)cf_blob) && dc_vm_stats.pageins_thread > pins,
              "bad words %lu, pageins %lu -> %lu", (unsigned long)bad, (unsigned long)pins, (unsigned long)dc_vm_stats.pageins_thread);
    }
    CHECK("no_fatal", dc_vm_stats.fatal == 0, "fatal %lu", (unsigned long)dc_vm_stats.fatal);
    /* B: unserviceable faults are reported (PC/PR/page), not hung on */
    dc_vm_fatal_hook = fatal_hook;
    uint32_t va = cold_nonresident(), pins = dc_vm_stats.pageins_thread;
    int o = irq_disable();
    uint32_t v = probe(va + 0x40);
    irq_restore(o);
    CHECK("fatal_masked_reported", va && hooked == 1 && got.reason == DC_VM_F_MASKED && got.va == va + 0x40
          && got.page == (va & ~(DC_VM_FRAME - 1)) && (got.sr & 0xF0) && v == 0xFA7A1u && !dc_vm_resident(va)
          && dc_vm_stats.pageins_thread == pins && got.pc - (uint32_t)(uintptr_t)probe < 32,
          "va %08lx hooked %d reason %d got.va %08lx page %08lx sr %08lx v %08lx pc %08lx probe %p", (unsigned long)va, hooked,
          got.reason, (unsigned long)got.va, (unsigned long)got.page, (unsigned long)got.sr, (unsigned long)v, (unsigned long)got.pc, (void *)probe);
    printf("INFO masked report: %s va %08lx page %08lx pc %08lx pr %08lx thread '%s'\n", got.why ? got.why : "-",
           (unsigned long)got.va, (unsigned long)got.page, (unsigned long)got.pc, (unsigned long)got.pr, got.thread ? got.thread : "-");
    static uint8_t sbuf[2048] __attribute__((aligned(32)));
    dc_disc_file cf;
    rd_va = cold_nonresident() + 0x80; rd_val = 0;
    dc_disc_req rq = { 0 };
    int ok2 = dc_disc_open("COLD.BIN", &cf) == 0;
    rq.lba = cf.lba; rq.nsct = 1; rq.buf = sbuf; rq.done = reader_done;
    ok2 = ok2 && dc_disc_submit(&rq, 0) == 0 && dc_disc_wait(&rq) == 0;
    CHECK("fatal_reader_reported", ok2 && hooked == 2 && got.reason == DC_VM_F_NOBLOCK && got.va == rd_va && rd_val == 0xFA7A1u
          && got.thread && !strcmp(got.thread, "gdrom") && !(got.sr & 0xF0) && !dc_vm_resident(rd_va),
          "ok %d hooked %d reason %d va %08lx thread %s val %08lx", ok2, hooked, got.reason, (unsigned long)got.va,
          got.thread ? got.thread : "-", (unsigned long)rd_val);
    printf("INFO reader report: %s va %08lx page %08lx pc %08lx pr %08lx thread '%s'\n", got.why ? got.why : "-",
           (unsigned long)got.va, (unsigned long)got.page, (unsigned long)got.pc, (unsigned long)got.pr, got.thread ? got.thread : "-");
    dc_vm_fatal_hook = NULL;
    /* the same page still pages in normally from a thread that may block */
    CHECK("after_fatal_pagein", cf_tab[3](77) == ref(3, 77) && dc_vm_stats.fatal == 2, "fatal %lu", (unsigned long)dc_vm_stats.fatal);
#ifdef COLDTEST_FATAL
    /* production path: no hook -> report + arch_abort (the run must end with the FATAL line, not hang) */
    printf("COLDTEST FATAL PROBE\n");
    o = irq_disable();
    (void)probe(cold_nonresident());
    irq_restore(o);
    printf("COLDTEST FATAL NOT STOPPED\n");
#endif
    dc_cold_stats();
    printf("COLDTEST DONE %d\n", fails);
    printf("UNLEASHED-DC: exit\n");
    return 0;
}
