/* Host test of partly filled code frames (src/mem/dc_vmem.c part_fill, part_miss, pg_whole, dc_vm_pin, the page-in of pager_entry and the code
 * half of miss()).  TEST ONLY: sh tests/mem/parts_host.sh cuts them out of dc_vmem.c.  The UTLB is modelled with 64 entries, random
 * replacement and the rule the emulator does not check: two entries that match one address stop an SH-4.  Memory, operand cache write-back and
 * I-cache are tags per 4 KiB: a fetch must see its page's bytes, written back, and no line cached before the frame changed hands. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define DC_VM_FRAME 65536u
#define DC_VM_PART 4096u
#define DC_VM_FILL_PART 1
#define DC_VM_PIN_SPARE 6u
#define NONE 0xFFFFu
#define PT_PART 0x8000u
#define DC_STAT_NS() 0ull
#define DC_CRUMB(a, b, c) ((void)0)
#define DC_VM_F_NOFRAME 1
enum { DC_VM_4K = 1, DC_VM_64K = 2, DC_VM_RO = 2 };
#define K_PAGED 1
#define NP 60u
#define NF 12u
static unsigned fails;
#define FAIL(...) do { if (fails++ < 20) { printf("FAIL line %d: ", __LINE__); printf(__VA_ARGS__); printf("\n"); } } while (0)
static uint32_t rng = 1;
static uint32_t rnd(uint32_t n) { rng ^= rng << 13; rng ^= rng >> 17; rng ^= rng << 5; return rng % n; }
static int irq_off;
static int irq_disable(void) { int o = irq_off; irq_off = 1; return o; }
static void irq_restore(int o) { irq_off = o; }
typedef int (*dc_vm_part_fn)(void *frame, uint32_t va, int last);
typedef struct region region_t;
struct region { uint32_t va, size; int kind; uint16_t *pt; void *arg; int (*thread_fill)(void *, uint32_t, uint32_t, void *); dc_vm_part_fn part; };
typedef struct { int16_t region; uint8_t ref, busy; uint16_t page, have; uint32_t ld; } frame_t;
static uint16_t pt_[NP];
static region_t reg[1];
static region_t *find(uint32_t va) { return va - reg[0].va < reg[0].size ? &reg[0] : 0; }
static frame_t fr[NF];
static uint8_t *pool = (uint8_t *)0x0C000000;              /* never dereferenced */
static unsigned nfr = NF, hand;
static uint32_t tlb_gen = 1;
static struct { uint32_t done, skip; } tfs;
static struct { uint32_t evictions, miss_paged_resident, pageins_thread; uint64_t thread_fill_ns; } dc_vm_stats;
/* UTLB */
static struct { uint32_t va, pa, size; } tlb[64];
static void tlb_flush_dyn(void) { tlb_gen++; memset(tlb, 0, sizeof tlb); }
static uint32_t n4k, n64k;
static void ldtlb(uint32_t va, uint32_t pa, int sz, int pr, int c) {
    const uint32_t size = sz == DC_VM_64K ? 65536u : 4096u;
    if (va % size || pa % size || pr != DC_VM_RO || !c) FAIL("entry %08x -> %08x size %u", va, pa, size);
    const uint32_t at = rnd(64);
    for (uint32_t k = 0; k < 64; k++) if (k != at && tlb[k].size && va < tlb[k].va + tlb[k].size && tlb[k].va < va + size) FAIL("two entries for %08x (%u and %u bytes)", va, tlb[k].size, size);
    tlb[at].va = va; tlb[at].pa = pa; tlb[at].size = size;
    if (size == 65536u) n64k++; else n4k++;
}
/* memory: which page's bytes a frame's part holds, written back or not; what the I-cache may still hold of it */
static uint32_t mem[NF][16], dirty[NF][16], ic[NF][16];
static uint32_t fidx_(const void *p, uint32_t *k) { const uint32_t o = (uint32_t)((uintptr_t)p - (uintptr_t)pool); *k = o % DC_VM_FRAME / DC_VM_PART; return o / DC_VM_FRAME; }
static void dcache_wback_range(uintptr_t a, uint32_t n) { for (uint32_t o = 0; o < n; o += DC_VM_PART) { uint32_t k, i = fidx_((void *)(a + o), &k); dirty[i][k] = 0; } }
static void cache_write_ccr(uint32_t off, uint32_t on) { if (off || on != 0x800) FAIL("CCR"); memset(ic, 0, sizeof ic); }
static void frame_clean(unsigned i) { dcache_wback_range((uintptr_t)pool + i * DC_VM_FRAME, DC_VM_FRAME); cache_write_ccr(0, 0x800); }
static void fatal(const char *why, uint32_t va, void *c) { (void)c; FAIL("%s at %08x", why, va); exit(1); }
static void fatal_r(int r, const char *why, uint32_t va, void *c) { (void)r; fatal(why, va, c); }
/* the L2 side: which pages have a slot; a lost slot: the page comes whole from the disc */
static uint32_t part_no[NF][16], n_mix; static uint8_t in_l2[NP]; static uint32_t n_part, n_first, n_disc, fault_va;
static void put(void *f, uint32_t page, uint32_t k) { uint32_t z, i = fidx_(f, &z); mem[i][k] = page + 1; dirty[i][k] = 1; part_no[i][k] = k; }
static int part(void *frame, uint32_t va, int last) {
    const uint32_t page = (va - reg[0].va) / DC_VM_FRAME, k = va % DC_VM_FRAME / DC_VM_PART;
    if (!irq_off) FAIL("part with interrupts on");
    if (!frame && in_l2[page] && rnd(20) == 0) in_l2[page] = 0;   /* its slot went before the frame was mapped */
    if (!in_l2[page]) return -1;
    if (!frame) return 0;
    uint32_t z, i = fidx_((uint8_t *)frame + k * DC_VM_PART, &z);
    if (fr[i].busy == 3) {
        if (z % 4 != k % 4 || last == 1) FAIL("place %u for part %u, last %d", z, k, last);
        mem[i][z] = page + 1; dirty[i][z] = 1; part_no[i][z] = k; n_mix++;
        return rnd(50) ? 0 : -1;                             /* a damaged slot */
    }
    if (z != k || last != (__builtin_popcount(fr[i].have) == 15)) FAIL("last %d with parts %04x", last, fr[i].have);
    put(frame, page, k); n_part++;
    return 0;
}
static int fill(void *dst, uint32_t va, uint32_t len, void *arg) {
    const uint32_t page = (va - reg[0].va) / DC_VM_FRAME; (void)arg;
    if (len != DC_VM_FRAME || irq_off) FAIL("fill");
    if (in_l2[page] && rnd(8)) { put(dst, page, fault_va % DC_VM_FRAME / DC_VM_PART); n_first++; return DC_VM_FILL_PART; }
    for (uint32_t k = 0; k < 16; k++) put(dst, page, k);
    n_disc += !in_l2[page]; in_l2[page] = 1;
    return 0;
}
static int pager_mtx; static void mutex_lock(int *m) { (void)m; } static void mutex_unlock(int *m) { (void)m; }
static void pg_touch(uint32_t va);
static void out(void *f) { if (irq_off) FAIL("out masked"); (void)f; }
#include "parts_vm.inc"
static void run(uint32_t va, uint32_t *miss) {             /* a fetch or a literal read at va */
    region_t *r = &reg[0]; const uint32_t page = (va - r->va) / DC_VM_FRAME, k = va % DC_VM_FRAME / DC_VM_PART;
    for (int pass = 0; pass < 2; pass++)
        for (uint32_t e = 0; e < 64; e++) if (tlb[e].size && va - tlb[e].va < tlb[e].size) {
            const uint32_t pa = tlb[e].pa + (va - tlb[e].va), o = pa - ((uint32_t)(uintptr_t)pool & 0x1FFFFFFFu), i = o / DC_VM_FRAME, part = k, k = o % DC_VM_FRAME / DC_VM_PART;
            if (i >= NF || (pa ^ va) & 0x3FFFu || part_no[i][k] != part || (k != part && fr[i].busy != 3)) { FAIL("%08x maps to %08x", va, pa); return; }
            if (mem[i][k] != page + 1) FAIL("page %u part %u: the frame holds page %d", page, k, (int)mem[i][k] - 1);
            if (dirty[i][k]) FAIL("page %u part %u fetched before its write-back", page, k);
            if (ic[i][k] && ic[i][k] != page + 1) FAIL("page %u part %u: I-cache lines of page %u", page, k, ic[i][k] - 1);
            ic[i][k] = page + 1;
            return;
        } else if (e == 63) { fault_va = va; irq_off = 1; ++*miss; page_miss(r, page, va); irq_off = 0; }
    FAIL("no translation of %08x after its miss", va);
}
static uint32_t missed;
static void pg_touch(uint32_t va) { run(va, &missed); }
static void *held; static uint32_t n_lent;
static void lend_wipe(uint32_t i) { for (uint32_t k = 0; k < 16; k++) { mem[i][k] = 0; dirty[i][k] = 1; } }
int main(void) {
    uint32_t miss = 0, npin = 0, whole = 0;
    reg[0] = (region_t){ 0x40000000u, NP * DC_VM_FRAME, K_PAGED, pt_, 0, fill, part };
    for (uint32_t seed = 1; seed <= 200 && !fails; seed++) {
        rng = seed * 2654435761u | 1u; hand = 0; mx_n = 0; mx_lent = 0; held = NULL; tlb_flush_dyn();
        memset(ic, 0, sizeof ic); memset(mem, 0, sizeof mem);
        for (uint32_t i = 0; i < NF; i++) fr[i] = (frame_t){ -1, 0, 0, 0, 0, 0 };
        for (uint32_t p = 0; p < NP; p++) { pt_[p] = NONE; in_l2[p] = (uint8_t)rnd(2); }
        const uint32_t set = 6 + rnd(NP - 6);
        for (uint32_t n = 0; n < 20000 && !fails; n++) {
            const uint32_t page = rnd(set), va = reg[0].va + page * DC_VM_FRAME;
            switch (rnd(400)) {
            case 0: in_l2[page] = 0; break;                              /* its slot is gone, the frame not filled up (a damaged slot) */
            case 1: irq_off = rnd(2); dc_vm_whole(va); irq_off = 0; whole++; in_l2[page] = 0; break;   /* l2_drop: masked */
            case 2: tlb_flush_dyn(); break;
            case 8: dc_vm_mix(rnd(6) ? out : NULL); break;
case 9: case 10: case 11:                                     /* lent for a disc read, or the read is done: the frame's bytes are the drive's all the while */
                if (!held) { if ((held = dc_vm_frame_take(out)) != NULL) { n_lent += mx_lent != 0; uint32_t z, i = fidx_(held, &z); lend_wipe(i); } }
                else { uint32_t z, i = fidx_(held, &z);
                    for (uint32_t k = 0; k < 16; k++) if (mem[i][k]) FAIL("frame %u part %u was filled while lent", i, k);
                    if (fr[i].busy != 1) FAIL("frame %u lent, busy %u", i, fr[i].busy);
                    lend_wipe(i); dc_vm_frame_give(held); held = NULL; }
                break;
            case 3: case 4: {
                run(va, &miss);
                const int on = dc_vm_pin(va, 1, 1);
                if (on && fr[pt_[page] & ~PT_PART].have != 0xFFFF) FAIL("page %u pinned with parts %04x", page, fr[pt_[page] & ~PT_PART].have);
                npin += (uint32_t)on; in_l2[page] = in_l2[page] && !on;    /* its slot is lent */
                break; }
            case 5: case 6: case 7: { const uint32_t f = rnd(NF); if (fr[f].busy == 2) { dc_vm_pin(reg[0].va + fr[f].page * DC_VM_FRAME, 1, 0); in_l2[fr[f].page] = 1; } break; }
            default: { const uint32_t at = va + (rnd(3) ? page * 7 % 16 * DC_VM_PART : rnd(16) * DC_VM_PART) + rnd(DC_VM_PART / 4) * 4;
                run(at, &miss); if (!dc_vm_resident(at)) FAIL("%08x ran, not resident", at); }
            }
        }
        if (fails) printf("seed %u\n", seed);
    }
    printf("parts_host: %u misses, %u page-ins of one part, %u further parts, %u pages from the disc, %u pins, %u fills on a lost slot, entries %u of 4 KiB, %u of 64 KiB, %u parts in mixed frames: %s\n", miss, n_first, n_part,
           n_disc, npin, whole, n4k, n64k, n_mix, fails || !n_lent || !n_mix || !n_first || !n_part || !n_disc || !npin || !n4k || !n64k ? "FAILED" : "all pass");
    return fails != 0;
}
