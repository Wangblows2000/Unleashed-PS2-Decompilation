/* dc_vmem prototype test (src/mem/dc_vmem.c): software TLB refill for DIRECT regions, demand-paged code with
 * SYNC (in-exception) and THREAD (blocking, redirect + resume trap) fills, eviction, concurrency, cost.
 * Serial: "TEST <name> PASS|FAIL", "INFO ...", "VMTEST DONE <fails>". */
#include <kos.h>
#include <stdio.h>
#include <string.h>
#include <malloc.h>
#include <stdint.h>
#include <arch/timer.h>
#include <arch/mmu.h>
#include "mem/dc_vmem.h"

static int fails;
#define CHECK(name, cond, ...) do { if (cond) printf("TEST %s PASS\n", name); else { fails++; printf("TEST %s FAIL ", name); printf(__VA_ARGS__); printf("\n"); } } while (0)

/* ---- relocatable test functions (PC-relative literals, calls through pointers): copied into paged images ---- */
#define FN_COPY 512
__attribute__((noipa, aligned(32))) int pf_a(int x, int (*cb)(int)) {
    int s = 0; for (int i = 0; i < x; i++) s += cb(i) ^ (int)(((uint32_t)i * 2654435761u) >> 7); return s;
}
__attribute__((noipa, aligned(32))) float pf_f(float a, int n) {
    float s = 0.25f; for (int i = 0; i < n; i++) s = s * 0.5f + a * (float)i; return s;
}
__attribute__((noipa, aligned(32))) int pf_b(int x, int y, int z, int w) { return (x * 7 + y * 13) ^ (z * 31 - w) ^ 0x5A5A1234; }
#define PF_ID 0x13579BDF
__attribute__((noipa, aligned(32))) int pf_id(int x) { return x + PF_ID; }   /* literal patched per page copy */
static int cb_sq(int i) { return i * i; }

static uint8_t *img_a, *img_t;          /* backing images: SYNC region, THREAD region */
#define VA_SYNC   0x40000000u
#define VA_THREAD 0x41000000u
#define VA_DIRECT 0x50000000u
#define NPAGES    12
#define PG        DC_VM_FRAME

static int fill_sync(void *dst, uint32_t va, uint32_t len, void *arg) {
    memcpy(dst, (uint8_t *)arg + (va - VA_SYNC), len); return 0;
}
static volatile uint32_t ticks, fills_thread;
/* 4 KiB parts (dc_vm_set_part): the fill copies the part that faulted, part_copy the others in the exception */
extern volatile uint32_t dc_vm_fault_va;
static volatile uint32_t parts_on, parts_first, parts_more, parts_lost, parts_last;
static int part_copy(void *frame, uint32_t va, int last) {
    if (parts_lost) return -1;
    if (!frame) return 0;                                 /* the pager: is the page still there */
    memcpy((uint8_t *)frame + va % PG, img_t + (va - VA_THREAD), DC_VM_PART); parts_more++; parts_last += last; return 0;
}
static int fill_thread(void *dst, uint32_t va, uint32_t len, void *arg) {
    if (parts_on && !parts_lost) {
        const uint32_t o = dc_vm_fault_va % PG & ~(DC_VM_PART - 1);
        memcpy((uint8_t *)dst + o, (uint8_t *)arg + (va - VA_THREAD) + o, DC_VM_PART); parts_first++; return DC_VM_FILL_PART;
    }
    thd_sleep(3);                                    /* stands for a GD-ROM read: other threads must run */
    memcpy(dst, (uint8_t *)arg + (va - VA_THREAD), len); fills_thread++; return 0;
}
static void place(uint8_t *img, int page, uint32_t off, void *fn) { memcpy(img + page * PG + off, fn, FN_COPY); }
/* copy of pf_id whose literal says which page it is in, plus a data word with the page number */
static int place_id(uint8_t *img, int page) {
    uint8_t *d = img + page * PG + 0x3000; const uint32_t want = PF_ID;
    memcpy(d, pf_id, 64);
    int n = 0;
    for (int k = 0; k < 64; k += 2) if (!memcmp(d + k, &want, 4)) { uint32_t v = 0x13570000u + (uint32_t)page; memcpy(d + k, &v, 4); n++; }
    uint32_t id = 0xA5A50000u + (uint32_t)page; memcpy(img + page * PG + 0x2000, &id, 4);
    return n == 1;
}
static int check_ids(uint32_t base) {
    int ok = 1;
    for (int p = 0; p < NPAGES; p++) {
        if (((int (*)(int))(uintptr_t)(base + p * PG + 0x3000))(1) != (int)(0x13570000u + (uint32_t)p) + 1) ok = 0;
        if (*(volatile uint32_t *)(uintptr_t)(base + p * PG + 0x2000) != 0xA5A50000u + (uint32_t)p) ok = 0;
    }
    return ok;
}

typedef int (*fa_t)(int, int (*)(int));
typedef float (*ff_t)(float, int);
typedef int (*fb_t)(int, int, int, int);
static fa_t A(uint32_t base, int page, uint32_t off) { return (fa_t)(uintptr_t)(base + page * PG + off); }

static void *ticker(void *a) { (void)a; for (int i = 0; i < 400; i++) { ticks++; thd_sleep(1); } return NULL; }
static volatile int thr_ok;
static void *pager_user(void *a) {
    int page = (int)(intptr_t)a, ok = 1;
    for (int r = 0; r < 20; r++) {
        if (A(VA_THREAD, page, 0)(50, cb_sq) != pf_a(50, cb_sq)) ok = 0;
        if (A(VA_THREAD, (page + 5) % NPAGES, 0)(30, cb_sq) != pf_a(30, cb_sq)) ok = 0;
    }
    if (ok) thr_ok++;
    return NULL;
}

/* many live values across a faulting call: checks the redirect/resume restores the full register context */
__attribute__((noipa)) static int live_regs(fb_t f, int seed) {
    volatile float fa = (float)seed * 1.5f;
    int a = seed, b = seed * 3, c = seed ^ 0x55, d = seed + 77, e = seed * seed, g = ~seed, h = seed << 3, k = seed - 9;
    float x = (float)seed * 0.25f, y = x * x, z = x + 3.0f;
    int r = f(a, b, c, d);
    return r + a + b * 2 + c * 3 + d * 5 + e * 7 + g * 11 + h * 13 + k * 17 + (int)(x * 4.0f) + (int)y + (int)(z * 8.0f) + (int)fa;
}

uint32_t dc_vm_paged_vector_hits(void);
int main(int argc, char **argv) {
    (void)argc; (void)argv;
    printf("VMTEST START\n");
    mmu_init_basic();                                /* MMU on, SQ entries wired (62-63) */
    void *pool = memalign(PG, 8 * PG);
    CHECK("init", dc_vm_init(pool, 8) == 0, "init");

    /* ---- DIRECT regions: 1 MiB, 64 KiB and 4 KiB pages over one buffer; more pages than UTLB entries ---- */
    uint8_t *buf = memalign(1 << 20, 2 << 20);
    uint32_t phys = (uint32_t)(uintptr_t)buf & 0x1FFFFFFFu;
    dc_vm_add_direct(VA_DIRECT, phys, 1 << 20, DC_VM_1M, DC_VM_RW, 1);
    dc_vm_add_direct(VA_DIRECT + 0x100000, phys + 0x100000, 0x80000, DC_VM_64K, DC_VM_RW, 1);
    dc_vm_add_direct(VA_DIRECT + 0x180000, phys + 0x180000, 0x80000, DC_VM_4K, DC_VM_RW, 1);
    memset(buf, 0, 2 << 20);
    volatile uint32_t *v = (volatile uint32_t *)(uintptr_t)VA_DIRECT;
    for (uint32_t i = 0; i < (2u << 20) / 4; i += 1024 / 4) v[i] = i * 2654435761u;      /* 2048 writes */
    int ok = 1;
    for (uint32_t i = 0; i < (2u << 20) / 4; i += 1024 / 4) if (((uint32_t *)buf)[i] != i * 2654435761u) ok = 0;
    CHECK("direct_write_through_va", ok, "mismatch");
    for (uint32_t i = 0; i < (2u << 20) / 4; i += 4096 / 4) ((uint32_t *)buf)[i] = ~i;
    ok = 1;
    for (int rep = 0; rep < 3; rep++)
        for (uint32_t i = 0; i < (2u << 20) / 4; i += 4096 / 4) if (v[i] != ~i) ok = 0;   /* 512 pages x 3 > UTLB */
    CHECK("direct_read_refill", ok && dc_vm_stats.miss_direct >= 137, "ok %d misses %lu", ok, (unsigned long)dc_vm_stats.miss_direct);
    /* flycast caches replaced UTLB entries (fewer misses than hardware); after a flush every page must refill */
    dc_vm_flush(); uint32_t m0 = dc_vm_stats.miss_direct; ok = 1;
    for (uint32_t i = 0; i < (2u << 20) / 4; i += 4096 / 4) if (v[i] != ~i) ok = 0;
    CHECK("direct_refill_after_flush", ok && *(volatile uint32_t *)&dc_vm_stats.miss_direct - m0 >= 137, "ok %d misses %lu", ok, (unsigned long)(dc_vm_stats.miss_direct - m0));
    printf("INFO direct misses %lu\n", (unsigned long)dc_vm_stats.miss_direct);
    /* DMA translation must not depend on the UTLB contents (dynamic: only recently used DIRECT pages are in it) */
    {   uint32_t run1 = 0, run2 = 0, run3 = 0;
        dc_vm_flush();
        uint32_t p1 = dc_vm_phys(VA_DIRECT + 0x12344, &run1), p2 = dc_vm_phys(VA_DIRECT + 0x100010, &run2);
        uint32_t p3 = dc_vm_phys(VA_DIRECT + 0x1FFFE0, &run3), p4 = dc_vm_phys(VA_DIRECT + 0x200000, NULL);
        CHECK("direct_phys_flushed", p1 == phys + 0x12344 && run1 == 0x100000 - 0x12344 && p2 == phys + 0x100010
              && run2 == 0x80000 - 0x10 && p3 == phys + 0x1FFFE0 && run3 == 0x20 && p4 == 0xFFFFFFFFu,
              "p1 %08lx/%lx p2 %08lx/%lx p3 %08lx/%lx p4 %08lx", (unsigned long)p1, (unsigned long)run1, (unsigned long)p2,
              (unsigned long)run2, (unsigned long)p3, (unsigned long)run3, (unsigned long)p4);
    }

    /* ---- PAGED, SYNC fill: 12 pages > 8 frames ---- */
    img_a = memalign(32, NPAGES * PG); img_t = memalign(32, NPAGES * PG);
    memset(img_a, 0, NPAGES * PG); memset(img_t, 0, NPAGES * PG);
    for (int p = 0; p < NPAGES; p++) {
        place(img_a, p, 0, pf_a); place(img_a, p, 0x1000, pf_f); place(img_a, p, 0xFE00, pf_b);
        place(img_t, p, 0, pf_a); place(img_t, p, 0x1000, pf_f); place(img_t, p, 0xFE00, pf_b);
        if (!place_id(img_a, p) || !place_id(img_t, p)) printf("INFO pf_id literal not found\n");
    }
    dcache_wback_range((uintptr_t)img_a, NPAGES * PG);
    CHECK("add_paged", dc_vm_add_paged(VA_SYNC, NPAGES * PG, fill_sync, NULL, img_a) == 0 &&
                       dc_vm_add_paged(VA_THREAD, NPAGES * PG, NULL, fill_thread, img_t) == 0, "add");
    ok = 1;
    int want_a = pf_a(100, cb_sq); float want_f = pf_f(1.75f, 40); int want_b = pf_b(1, 2, 3, 4);
    for (int rep = 0; rep < 3; rep++)
        for (int p = 0; p < NPAGES; p++) {
            if (A(VA_SYNC, p, 0)(100, cb_sq) != want_a) ok = 0;
            if (((ff_t)(uintptr_t)(VA_SYNC + p * PG + 0x1000))(1.75f, 40) != want_f) ok = 0;
            if (((fb_t)(uintptr_t)(VA_SYNC + p * PG + 0xFE00))(1, 2, 3, 4) != want_b) ok = 0;
        }
    CHECK("paged_sync_exec", ok, "wrong result");
    CHECK("paged_sync_evict", dc_vm_stats.pageins_sync >= NPAGES + 4 && dc_vm_stats.evictions + 8 >= dc_vm_stats.pageins_sync,
          "pageins %lu evictions %lu", (unsigned long)dc_vm_stats.pageins_sync, (unsigned long)dc_vm_stats.evictions);
    {   int res = 0, nres = 0, okp = 1;
        uint32_t plo = (uint32_t)(uintptr_t)pool & 0x1FFFFFFFu;
        for (int p = 0; p < NPAGES; p++) {
            uint32_t va = VA_SYNC + p * PG + 0x234, run = 0, pa = dc_vm_phys(va, &run);
            if (dc_vm_resident(va)) { res++; if (pa - plo >= 8u * PG || (pa & (PG - 1)) != 0x234 || run != PG - 0x234) okp = 0; }
            else { nres++; if (pa != 0xFFFFFFFFu) okp = 0; }
        }
        CHECK("paged_phys", okp && res && nres, "ok %d resident %d not %d", okp, res, nres);
    }
    ok = check_ids(VA_SYNC) && check_ids(VA_SYNC) && check_ids(VA_SYNC);          /* distinct page contents, evicted and reloaded */
    CHECK("paged_sync_distinct_pages", ok, "stale or wrong page mapped");
    ok = memcmp((void *)(uintptr_t)(VA_SYNC + 5 * PG), img_a + 5 * PG, PG) == 0;   /* data read of a paged page */
    CHECK("paged_sync_data_read", ok, "content");

    /* ---- PAGED, THREAD fill: blocking fill, other threads keep running, register context preserved ---- */
    uint32_t t0 = ticks;
    kthread_t *tk = thd_create(0, ticker, NULL);
    ok = A(VA_THREAD, 0, 0)(100, cb_sq) == want_a;
    CHECK("paged_thread_exec", ok && fills_thread == 1, "ok %d fills %lu", ok, (unsigned long)fills_thread);
    ok = 1;
    for (int s = 1; s < 40; s++) {
        int r1 = live_regs((fb_t)(uintptr_t)(VA_THREAD + (s % NPAGES) * PG + 0xFE00), s);
        int r2 = live_regs(pf_b, s);
        if (r1 != r2) ok = 0;
    }
    CHECK("paged_thread_regs_preserved", ok, "mismatch");
    ok = ((ff_t)(uintptr_t)(VA_THREAD + 7 * PG + 0x1000))(1.75f, 40) == want_f;
    CHECK("paged_thread_fpu", ok, "fpu");
    kthread_t *u1 = thd_create(0, pager_user, (void *)1), *u2 = thd_create(0, pager_user, (void *)2), *u3 = thd_create(0, pager_user, (void *)1);
    thd_join(u1, NULL); thd_join(u2, NULL); thd_join(u3, NULL);
    CHECK("paged_thread_concurrent", thr_ok == 3, "ok threads %d", thr_ok);
    CHECK("other_threads_run_during_fill", ticks - t0 > 10, "ticks %lu", (unsigned long)(ticks - t0));
    ok = memcmp((void *)(uintptr_t)(VA_THREAD + 9 * PG + 0x800), img_t + 9 * PG + 0x800, 4096) == 0;
    CHECK("paged_thread_data_read", ok, "content");
    ok = check_ids(VA_THREAD) && check_ids(VA_THREAD);
    CHECK("paged_thread_distinct_pages", ok, "stale or wrong page mapped");
    thd_join(tk, NULL);

    /* ---- the same region filled by 4 KiB parts ---- */
    CHECK("part_set", dc_vm_set_part(VA_THREAD, part_copy) == 0 && dc_vm_set_part(VA_DIRECT, part_copy) == -1, "set");
    check_ids(VA_SYNC);                                  /* every THREAD page out */
    parts_on = 1; ok = 1;
    for (int rep = 0; rep < 4; rep++)
        for (int p = 0; p < NPAGES; p++) {
            if (A(VA_THREAD, p, 0)(100, cb_sq) != want_a) ok = 0;
            if (((ff_t)(uintptr_t)(VA_THREAD + p * PG + 0x1000))(1.75f, 40) != want_f) ok = 0;
            if (live_regs((fb_t)(uintptr_t)(VA_THREAD + p * PG + 0xFE00), p + rep) != live_regs(pf_b, p + rep)) ok = 0;
        }
    CHECK("part_exec", ok && parts_first >= NPAGES && parts_more >= 2 * NPAGES, "ok %d first %lu more %lu", ok, (unsigned long)parts_first, (unsigned long)parts_more);
    CHECK("part_distinct_pages", check_ids(VA_THREAD) && check_ids(VA_SYNC) && check_ids(VA_THREAD), "stale or wrong part mapped");
    {   uint32_t r1 = 0, m = parts_more, l = parts_last;
        check_ids(VA_SYNC);
        (void)*(volatile uint32_t *)(uintptr_t)(VA_THREAD + 4 * PG + 0x5000);
        const int one = dc_vm_resident(VA_THREAD + 4 * PG + 0x5FFC) && !dc_vm_resident(VA_THREAD + 4 * PG + 0x6000)
                     && dc_vm_phys(VA_THREAD + 4 * PG + 0x5004, &r1) != 0xFFFFFFFFu && r1 == 0xFFC && dc_vm_phys(VA_THREAD + 4 * PG, NULL) == 0xFFFFFFFFu;
        CHECK("part_one", one && parts_more == m, "resident %d more %lu", one, (unsigned long)(parts_more - m));
        ok = memcmp((void *)(uintptr_t)(VA_THREAD + 4 * PG), img_t + 4 * PG, PG) == 0;   /* all 16, by 4 KiB entries */
        dc_vm_flush();
        ok &= memcmp((void *)(uintptr_t)(VA_THREAD + 4 * PG), img_t + 4 * PG, PG) == 0;   /* now one 64 KiB entry */
        uint32_t h = dc_vm_paged_vector_hits();
        dc_vm_flush();
        ok &= *(volatile uint32_t *)(uintptr_t)(VA_THREAD + 4 * PG + 0x2000) == 0xA5A50004u;
        CHECK("part_whole", ok && parts_more == m + 15 && parts_last == l + 1 && dc_vm_paged_vector_hits() == h + 1, "ok %d more %lu last %lu vector %lu", ok,
              (unsigned long)(parts_more - m), (unsigned long)(parts_last - l), (unsigned long)(dc_vm_paged_vector_hits() - h));
        check_ids(VA_SYNC); m = parts_more;
        ok = *(volatile uint32_t *)(uintptr_t)(VA_THREAD + 6 * PG + 0x2000) == 0xA5A50006u;
        const int pin = dc_vm_pin(VA_THREAD + 6 * PG, 1, 1);
        check_ids(VA_SYNC); check_ids(VA_SYNC);
        CHECK("part_pin", ok && pin == 1 && parts_more == m + 15 && dc_vm_resident(VA_THREAD + 6 * PG + 0xF000), "ok %d pin %d more %lu", ok, pin, (unsigned long)(parts_more - m));
        dc_vm_pin(VA_THREAD + 6 * PG, 1, 0);
        check_ids(VA_SYNC);
        ok = *(volatile uint32_t *)(uintptr_t)(VA_THREAD + 7 * PG + 0x2000) == 0xA5A50007u;
        parts_lost = 1;                                  /* the copies' source is gone: whole, into the same frame, then none is missing */
        m = fills_thread;
        ok &= ((int (*)(int))(uintptr_t)(VA_THREAD + 7 * PG + 0x3000))(1) == 0x13570008 && *(volatile uint32_t *)(uintptr_t)(VA_THREAD + 7 * PG + 0x2000) == 0xA5A50007u
              && memcmp((void *)(uintptr_t)(VA_THREAD + 7 * PG), img_t + 7 * PG, PG) == 0;
        CHECK("part_lost", ok && fills_thread == m + 1, "ok %d fills %lu", ok, (unsigned long)(fills_thread - m));
        parts_lost = 0;
        thr_ok = 0;
        u1 = thd_create(0, pager_user, (void *)1); u2 = thd_create(0, pager_user, (void *)2); u3 = thd_create(0, pager_user, (void *)1);
        thd_join(u1, NULL); thd_join(u2, NULL); thd_join(u3, NULL);
        CHECK("part_concurrent", thr_ok == 3, "ok threads %d", thr_ok);
    }
    printf("INFO parts: %lu first, %lu more, %lu frames filled up\n", (unsigned long)parts_first, (unsigned long)parts_more, (unsigned long)parts_last);

    /* ---- cost (emulator) ---- */
    uint64_t c0, c1;
    int rs = ((fb_t)(uintptr_t)(VA_SYNC + 2 * PG + 0xFE00))(0, 2, 3, 4);      /* make page 2 resident */
    c0 = timer_ns_gettime64(); for (int i = 0; i < 100; i++) { dc_vm_flush(); rs += ((fb_t)(uintptr_t)(VA_SYNC + 2 * PG + 0xFE00))(i, 2, 3, 4); } c1 = timer_ns_gettime64();
    uint64_t soft = (c1 - c0) / 100;
    uint32_t s0 = dc_vm_stats.pageins_sync; uint64_t f0 = dc_vm_stats.sync_fill_ns;
    c0 = timer_ns_gettime64(); for (int p = 0; p < NPAGES; p++) rs += ((fb_t)(uintptr_t)(VA_SYNC + p * PG + 0xFE00))(p, 2, 3, 4); c1 = timer_ns_gettime64();
    uint32_t np = dc_vm_stats.pageins_sync - s0;
    printf("INFO soft miss (resident page, TLB reload) %lu ns; sync page-in %lu ns per 64 KiB (fill memcpy %lu ns) over %lu page-ins (emulator)\n",
           (unsigned long)soft, (unsigned long)(np ? (c1 - c0) / np : 0), (unsigned long)(np ? (dc_vm_stats.sync_fill_ns - f0) / np : 0), (unsigned long)np);
    printf("INFO thread page-ins %lu, fill time incl. 3 ms sleep %lu us avg (emulator)\n", (unsigned long)dc_vm_stats.pageins_thread,
           (unsigned long)(dc_vm_stats.pageins_thread ? dc_vm_stats.thread_fill_ns / dc_vm_stats.pageins_thread / 1000 : 0));
    printf("INFO stats direct %lu resident %lu sync %lu thread %lu evict %lu fatal %lu (sink %d)\n",
           (unsigned long)dc_vm_stats.miss_direct, (unsigned long)dc_vm_stats.miss_paged_resident, (unsigned long)dc_vm_stats.pageins_sync,
           (unsigned long)dc_vm_stats.pageins_thread, (unsigned long)dc_vm_stats.evictions, (unsigned long)dc_vm_stats.fatal, rs);
    printf("VMTEST DONE %d\n", fails);
    printf("UNLEASHED-DC: exit\n");
    return 0;
}
