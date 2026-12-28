/* Host test of src/mem/dc_heaprel.c (docs/MEMORY_FIT.md section 16.5): the PS2 range is mapped at its real
 * addresses, the original frees (func_000D57A0 / D5860, D5680) are ported from the decomp, dc_vm_anon_release records
 * the released pages. Covers: switch scan (stale block + neighbour headers + pool items pinned, free pages released),
 * stale free (no release, entry dropped), release at the next switch, merged-block release on a current free,
 * a file being read while its heap is emptied (mode change) -> finished first, corrupt chain -> off.   make -C tests/mem heaprel_host */
#define _GNU_SOURCE
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <sys/mman.h>
#include <malloc.h>
uintptr_t _arch_mem_top = 0;   /* report only */
#define W(a) (*(volatile uint32_t *)(uintptr_t)(a))
static uint8_t rel[0x200];      /* released pages (index (va-0x800000)>>16) */
static int nrel;
int dc_vm_anon_release(uint32_t va, uint32_t size) {
    int n = 0;
    for (uint32_t a = va; a < va + size; a += 0x10000) { if (!rel[(a - 0x800000) >> 16]) { rel[(a - 0x800000) >> 16] = 1; n++; nrel++; } }
    return n;
}
/* original frees (decomp s22_func_000D57A0 + s58 D5860), 0x40 headers: f0 prev, f4 next, f8/fC free links, +0x10 (sz<<1)|used, +0x3C desc */
static void merge(uint32_t h, uint32_t a, uint32_t b) {
    if (W(h + 0x14) == b) W(h + 0x14) = W(b + 0xC);
    if (W(b + 8)) W(W(b + 8) + 0xC) = W(b + 0xC);
    if (W(b + 0xC)) W(W(b + 0xC) + 8) = W(b + 8);
    if (W(b + 4)) W(W(b + 4)) = a;
    W(a + 4) = W(b + 4);
    W(a + 0x10) = (((W(a + 0x10) >> 1) + (W(b + 0x10) >> 1)) << 1) | (W(a + 0x10) & 1);
}
uint32_t __real_func_000D57A0(uint32_t p) {
    uint32_t n = p - 0x40, o = W(n + 0x3C);
    W(n + 0x10) &= ~1u; W(n + 8) = 0; W(n + 0xC) = W(o + 0x14);
    if (W(o + 0x14)) W(W(o + 0x14) + 8) = n;
    W(o + 0x14) = n;
    if (W(n + 4) && !(W(W(n + 4) + 0x10) & 1)) merge(o, n, W(n + 4));
    if (W(n) && !(W(W(n) + 0x10) & 1)) merge(o, W(n), n);
    W(o + 0xC)--;
    return 1;
}
uint32_t __real_func_000D56E0(uint32_t p) { (void)p; return 1; }
uint32_t pool_frees;
uint32_t __real_func_000D5680(uint32_t p) { pool_frees++; uint32_t s = W(p + 0x38); W(p + 0x34) = W(s + 8); W(s + 8) = p; W(s + 0x10)--; return 1; }
/* the game's file loader (func_000D4810), first request only: 2 open -> 3 -> 4 -> closed; a file object whose page was
 * given back reads as zero: the open never ends (on the target: 151 polls, then the fault) */
#define FILEIO_AT 0x00872C6Cu
#define LOADER 0x00872E00u
#define REQ    0x00872E80u
static int pg(uint32_t a);
static int lost, closed, polls;
void func_000D4810(uint32_t m) {
    uint32_t r = W(m + 0x20), f;
    if (!r) return;
    f = W(r + 0xA4);
    if (W(r) >= 2 && W(r) <= 4 && pg(f)) { lost++; return; }
    switch (W(r)) {
    case 2: W(r + 0x10) = 0x00B40000; W(r) = 3; break;
    case 3: W(r) = 4; polls = 5; break;
    case 4: if (--polls) break; closed++; W(r) = 7; W(m + 0x20) = W(r + 0xA8); break;
    }
}
void dc_heaprel_empty(uint32_t t) __attribute__((weak));     /* the code before it: no such call */
#include "../../src/mem/dc_heaprel.c"

#define DESC 0x00877280u
static int fails;
#define CHECK(n, c) do { if (c) printf("PASS %s\n", n); else { printf("FAIL %s\n", n); fails++; } } while (0)
/* lay heap i out as blocks: sizes[] (bytes incl. header), used[] */
static void heap(int i, uint32_t base, uint32_t size, int nb, const uint32_t *sz, const int *used) {
    uint32_t d = DESC + i * 0x30, hs = i == 10 ? 0x20 : 0x40, n = base, prev = 0, tot = 0;
    for (int k = 0; k < nb; k++) tot += sz[k];
    W(d) = base; W(d + 4) = size; W(d + 8) = tot; W(d + 0xC) = 0; W(d + 0x14) = 0;
    W(d + 0x18) = W(d + 0x1C) = W(d + 0x20) = W(d + 0x24) = W(d + 0x28) = 0;
    for (int k = 0; k < nb; k++) {
        W(n) = prev; W(n + 4) = k + 1 < nb ? n + sz[k] : 0; W(n + 8) = W(n + 0xC) = 0;
        W(n + 0x10) = (sz[k] << 1) | (used[k] ? 1 : 0); W(n + (hs == 0x40 ? 0x3C : 0x1C)) = d;
        if (used[k]) W(d + 0xC)++;
        prev = n; n += sz[k];
    }
}
static int pg(uint32_t a) { return rel[(a - 0x800000) >> 16]; }
int main(void) {
    void *m = mmap((void *)0x800000, 0x1730000, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0);
    if (m != (void *)0x800000) { perror("mmap"); return 2; }
    W(0x00872C7C) = 0x00A00000; W(0x00872C80) = 0x01400000;   /* block [0xA00000, 0x1E00000) */
    /* heaps 2..10 tiny and empty at 0xA00000.., heap 11 (TEMP) at 0xB00000 + 16 MiB with a used block at 0xC08000 */
    for (int i = 2; i < 11; i++) { uint32_t s[1] = {0x400}; int u[1] = {0}; heap(i, 0x00A00000 + (i - 2) * 0x400, 0x400, 1, s, u); }
    uint32_t s11[4] = {0x108000, 0x20000, 0x400000, 0x0}; int u11[4] = {0, 1, 0, 0};
    s11[3] = 0x01300000 - s11[0] - s11[1] - s11[2];
    heap(11, 0x00B00000, 0x01300000, 4, s11, u11);
    uint32_t X = 0x00B00000 + 0x108000;   /* used block [0xC08000, 0xC28000) */
    /* pool in heap 10: 8 items at 0xA02000 (+0x40 k), items 2 and 5 allocated */
    { uint32_t d = DESC + 10 * 0x30, a = 0x00A02040; W(d + 0x18) = a; W(d + 0x1C) = a + 8 * 0x40; W(d + 0x24) = 8; W(d + 0x28) = 2;
      uint32_t head = 0, *link = &head;
      for (int k = 0; k < 8; k++) { W(a + k * 0x40 + 0x38) = d + 0x18; if (k == 2 || k == 5) continue; *link = a + k * 0x40; link = (uint32_t *)(uintptr_t)(a + k * 0x40 + 0x34); }
      *link = 0; W(d + 0x20) = head; }
    dc_heaprel_switch(1);
    CHECK("switch_on", dc_heaprel_on);
    CHECK("stale_pinned", !pg(0xC00000) && !pg(0xC10000) && !pg(0xC20000));
    CHECK("prev_header_pinned", !pg(0xB00000));            /* previous block header at 0xB00000 */
    CHECK("next_succ_header", !pg(0x1020000));
    CHECK("free_released", pg(0xB10000) && pg(0xD00000) && pg(0x1D00000));
    CHECK("pool_page_pinned", !pg(0xA00000));
    /* new layout (cfg 1): heap 11 empty at 0xB00000; the game frees the stale block X afterwards (section 11.1) */
    uint32_t sN[1] = {0x01300000}; int uN[1] = {0};
    for (int i = 2; i < 11; i++) { uint32_t s[1] = {0x400}; int u[1] = {0}; heap(i, 0x00A00000 + (i - 2) * 0x400, 0x400, 1, s, u); }
    heap(11, 0x00B00000, 0x01300000, 1, sN, uN);
    /* re-create stale X's header as the old layout left it (the new layout's init did not touch that address) */
    W(X) = 0x00B00000; W(X + 4) = X + 0x20000; W(X + 0x10) = (0x20000 << 1) | 1; W(X + 0x3C) = DESC + 11 * 0x30;
    W(0x00B00000 + 0x10) |= 1;   /* (keeps the old prev "used" so the original free does not merge into the new block) */
    int before = nrel;
    __wrap_func_000D57A0(X + 0x40);
    CHECK("stale_free_no_release", nrel == before && !pg(0xC10000) && hs.st_frees == 1);
    __wrap_func_000D5680(0x00A02040 + 2 * 0x40);
    CHECK("stale_pool_free", hs.sp_frees == 1 && pool_frees == 1);
    W(0x00B00000 + 0x10) &= ~1u;
    /* next switch: X's pages and the pool pages are free in every view -> released */
    dc_heaprel_switch(1);
    CHECK("released_after_free", pg(0xC10000) && !pg(0xA00000));   /* pool item 5 still allocated: its page stays */
    /* current-layout free: allocate a 3-page block in heap 11 by hand and free it */
    { uint32_t b = 0x01400000; memset(rel, 0, sizeof rel);
      uint32_t s3[3] = {b - 0x00B00000, 0x30000, 0x01300000 - (b - 0x00B00000) - 0x30000}; int u3[3] = {0, 1, 0};
      heap(11, 0x00B00000, 0x01300000, 3, s3, u3);
      __wrap_func_000D57A0(b + 0x40);
      CHECK("merged_release", pg(0x1410000) && pg(0x1420000) && pg(0xB10000) && pg(0x1D00000) && !pg(0xB00000));
      CHECK("merged_one_block", (W(0x00B00000 + 0x10) >> 1) == 0x01300000 && !(W(0x00B00000 + 0x10) & 1)); }
    /* a mode change with a file open: heaps 2..11 emptied one by one (func_000D8640; the call dc_heapshadow.c makes),
     * laid out anew, then the loader runs on. For each state in which the game's cancel does nothing, or a read runs */
    for (uint32_t state = 1; state <= 4; state++) {
        uint32_t s10[3] = {0x40000, 0x80, 0x2FF80}, sN2[1] = {0x01200000}, s1[1] = {0x100}, sE[1] = {0x70000}; int u10[3] = {0, 1, 0}, u0[1] = {0};
        for (int i = 2; i < 10; i++) heap(i, 0x00A00000 + (i - 2) * 0x100, 0x100, 1, s1, u0);
        heap(10, 0x00A10000, 0x70000, 3, s10, u10); heap(11, 0x00B00000, 0x01300000, 1, sN, uN);
        memset(rel, 0, sizeof rel); lost = closed = 0; polls = 5;
        W(FILEIO_AT) = LOADER; W(LOADER + 0x20) = REQ; W(REQ + 0xA8) = 0; W(REQ) = state;
        W(REQ + 0xA4) = state > 1 ? 0x00A50020 : 0; W(REQ + 0x10) = state > 2 ? 0x00B40000 : 0;
        for (int i = 2; i < 12; i++) {
            if (dc_heaprel_empty) dc_heaprel_empty(DESC + i * 0x30);
            if (i == 10) heap(10, 0x00A10000, 0x70000, 1, sE, u0);
            else if (i == 11) heap(11, 0x00B00000, 0x01300000, 1, sN, uN);
        }
        dc_heaprel_switch(2);
        heap(10, 0x00A10000, 0x70000, 1, sE, u0); heap(11, 0x00C00000, 0x01200000, 1, sN2, uN);
        for (int k = 0; k < 151 && W(LOADER + 0x20); k++) func_000D4810(LOADER);
        char nm[48]; snprintf(nm, sizeof nm, "empty_with_file_state%u", (unsigned)state);
        CHECK(nm, pg(0xA50000) && !lost && (state == 1 ? W(REQ) == 1 && !closed : closed == 1));   /* 1: nothing open yet, stays */
        W(FILEIO_AT) = 0;
    }
    heap(11, 0x00B00000, 0x01300000, 1, sN, uN);
    /* corrupted chain -> off */
    W(DESC + 11 * 0x30 + 8) = 0x01300000; W(0x00B00000 + 0x10) = (0x100 << 1) | 1; W(0x00B00000 + 4) = 0x00B00000 + 0x200;
    dc_heaprel_switch(1);
    CHECK("corrupt_off", !dc_heaprel_on);
    printf("HEAPREL HOST TEST %s (%d failures)\n", fails ? "FAIL" : "PASS", fails);
    return fails != 0;
}
