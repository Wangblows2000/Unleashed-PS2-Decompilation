/* dc_vmem file-backed pages: plain drop, DELTA drop of a written incompressible page, too many changes, re-read with
 * the delta put back, a re-read page dropped again only after FCOLD_MS, release / note_write of DELTA-DROPPED pages.
 * Includes dc_vmem.c (statics; VMEM_C = another copy under test). Serial: "TEST <name> PASS|FAIL", "DELTATEST DONE <fails>".
 * FLYCAST_FULLMMU=1. Build: make -C tests/mem build-mem/deltatest.elf (links src/mem/dc_zram.c). docs/MEMORY_FIT.md 19.4. */
#ifndef VMEM_C
#define VMEM_C "../../src/mem/dc_vmem.c"
#endif
#include VMEM_C
#include <stdio.h>
#define PGB DC_VM_FRAME

void dc_prof_dump(const char *tag, int reset) { (void)tag; (void)reset; }   /* as a PROF build: the touch census runs (4 KiB maps) */
static int fails;
#define CHECK(name, cond, ...) do { if (cond) printf("TEST %s PASS\n", name); else { fails++; printf("TEST %s FAIL ", name); printf(__VA_ARGS__); printf("\n"); } } while (0)
#define VA    0x10000000u
#define NPG   48u
#define POOLF 10u                       /* frames: 1 scratch + 9 */
#define FPG   6u                        /* file pages */
static uint8_t *file;                   /* the "disc": FPG pages of incompressible bytes */
static uint32_t *file2;                 /* entries 8 (page 0-1) and 9 (page 2): compressible pages (hot entry test) */
static unsigned nrefill;
static int refill(void *dst, uint32_t sa, uint32_t sb, uint32_t eoff, void *t1, void *t2) {
    (void)sb; (void)t1; (void)t2;
    if ((sa == 8 || sa == 9) && file2 && eoff + PGB <= 4 * PGB) { memcpy(dst, (uint8_t *)file2 + eoff, PGB); nrefill++; return 0; }
    if (sa != 7 || eoff + PGB > FPG * PGB) return -1;
    memcpy(dst, file + eoff, PGB);
    nrefill++;
    return 0;
}
/* what src/mem/dc_cold.c gives dc_vmem.c (stage play, file pages held in VRAM, a slot for rt_last); off by default */
static int c_play, c_held, c_in = -2, c_slots;
static unsigned c_gets;
int dc_cold_in_play(void) { return c_play; }
static int c_keep; static int c_spare = 0x7FFF; int dc_cold_l2_spare(uint32_t vram_free) { (void)vram_free; return c_spare; }
uint32_t dc_cold_file_far(void) { return c_keep ? 0 : ~0u; } int dc_cold_file_keep(uint32_t sa, uint32_t eo, uint32_t far) { (void)eo; return !far && sa == 7; }   /* no slot for a dropped page */
static volatile uint32_t a_mask;         /* pages of entry 7 read ahead, in "VRAM" */
static int o_on, o_puts; static uint32_t o_eo = ~0u, o_pg[PGB / 4];   /* the slot of a changed page (odd offsets) */
int dc_cold_file_held(uint32_t sa, uint32_t eo, int in) { if (eo & 1u) return o_on && sa == 7 && o_eo == eo; if (in >= 0) c_in = in; return sa == 7 && (c_held || (a_mask >> (eo / PGB) & 1u)); }
/* .. and cri_adxf_dc.c for the read-on (ra_pass): off unless a_on. The drive gives 8 KiB every a_ms ms, a look at the other threads before each */
static volatile int a_on, a_slots, a_ms = 5, a_bad, a_calls, a_hog;
int dc_cold_playing(void) { return a_on; }
static int c_restart, c_due; int dc_cold_restarting(void) { return c_restart; }
int dc_cold_code_due(void) { return c_due && !--c_due; }   /* n: true at the n-th look */
static uint32_t a_xor;                   /* the disc holds other bytes than the record says */
int dc_cold_file_ahead(uint32_t sa, uint32_t eo, const void *src) {
    if (!a_on || sa != 7 || eo + PGB > FPG * PGB || a_slots <= 0 || (a_mask >> (eo / PGB) & 1u)) return 0;
    if (!src) return 1;
    a_bad += memcmp(src, file + eo, PGB) != 0;
    a_mask |= 1u << (eo / PGB); a_slots--;
    return 1;
}
/* a stage's list (src/mem/dc_fileorder.c): pages of entry 7, asked for or read in vain are gone from it */
static uint8_t l_pg[8], l_gone[8]; static uint32_t l_n; static int a_seek, a_log[16], a_nlog;
uint32_t dc_fo_n(void) { return l_n; }
int dc_fo_find(uint32_t sa, uint32_t eo) { for (uint32_t i = 0; i < l_n; i++) if (sa == 7 && l_pg[i] == eo / PGB) return (int)i; return -1; }
void dc_fo_asked(uint32_t sa, uint32_t eo) { const int i = dc_fo_find(sa, eo); if (i >= 0) l_gone[i] = 1; }
int dc_fo_next(uint32_t k, uint32_t *sa, uint32_t *off) { for (uint32_t i = 0; i < l_n; i++) if (!l_gone[i] && !k--) { *sa = 7; *off = l_pg[i] * PGB + 640; return (int)i; } return -1; }
void dc_fo_tried(int i, int ok) { if (!ok) l_gone[i] = 2; }
int dc_fo_left(int i) { return i >= 0 && !l_gone[i]; }
static int a_t1bad;
int adxf_dc_refill_on(void *dst, uint32_t sa, uint32_t sb, uint32_t eoff, void *t1, void *t2, int seek) {
    (void)sa; (void)sb;
    a_seek = seek; if (a_nlog < 16) a_log[a_nlog++] = (int)(eoff / PGB) * 10 + seek;
    a_calls++;
    static void *t1_was; static uint32_t t1_x;           /* seek 1: the sectors of the page before are taken from t1 */
    if (seek == 1 && t1 == t1_was) for (uint32_t k = 0; k < PGB / 4; k++) if (((uint32_t *)t1)[k] != t1_x) { a_t1bad++; break; }
    t1_was = t1; t1_x = 0x55555555u;
    memset(t1, 0x55, PGB); memset(t2, 0x55, PGB);        /* both are this thread's alone */
    for (uint32_t k = 0; k < 8; k++) {
        if (dc_vm_ahead_pause()) return -1;
        thd_sleep(a_ms);
        memcpy((uint8_t *)dst + k * 8192, file + eoff + k * 8192, 8192);
        if (!k) *(uint32_t *)dst ^= a_xor;
    }
    for (uint32_t k = 0; k < PGB; k += 4096) if (((uint8_t *)t1)[k] != 0x55 || ((uint8_t *)t2)[k] != 0x55) a_bad++;
    return 0;
}
static void *a_spin(void *a) { (void)a; while (a_hog) __asm__ volatile("nop"); return NULL; }   /* a game thread that never waits */
int dc_cold_file_get(uint32_t sa, uint32_t eo, void *dst, int game) {
    if (eo & 1u) { if (!o_on || o_eo != eo) return -1; memcpy(dst, o_pg, PGB); return 0; }
    if (sa == 7 && (a_mask >> (eo / PGB) & 1u)) { memcpy(dst, file + eo, PGB); return 0; }
    (void)game; if (!c_held || sa != 7) return -1; memcpy(dst, file + eo, PGB); c_gets++; return 0; }
void dc_cold_file_put(uint32_t sa, uint32_t eo, const void *src) { if ((eo & 1u) && o_on && sa == 7) { memcpy(o_pg, src, PGB); o_eo = eo; o_puts++; } }
static void (*c_top)(void);              /* called inside dc_vm_vraw_grow's allocation: another thread's fault */
void *dc_pvrmem_alloc_top(uint32_t n) { if (c_top) c_top(); return pvr_mem_malloc(n); }
static void top_last(void) { for (unsigned q = 0; q < RT_MAX; q++) if (!rta[q]) { rta[q] = 0xA5000000u; rto[q] = 0; nrt++; } }   /* rt_last ends the free indices */
static void *ad_thread(void *a) { (void)a; ad_pass(); return NULL; }
uint32_t dc_cold_l2_yield(void) { return c_slots ? (c_slots--, (uint32_t)(uintptr_t)pvr_mem_malloc(PGB)) : 0; }
static int c_give;
static int c_take; static unsigned c_taken; static uint32_t c_tat[64];   /* c_take: 1 = the code cache takes the raw slots' blocks, 0 = its table is full */
int dc_cold_l2_take(uint32_t a) { if (!c_take || c_taken == 64) return 0; c_tat[c_taken++] = a; return 1; }
uint32_t dc_cold_l2_give(uint32_t lo, uint32_t hi) { (void)lo; (void)hi; return c_give ? (c_give--, (uint32_t)(uintptr_t)pvr_mem_malloc(PGB)) : 0; }
static uint32_t rnd = 12345;
static uint32_t xr(void) { rnd ^= rnd << 13; rnd ^= rnd >> 17; rnd ^= rnd << 5; return rnd; }
int dc_zvram_write(void *vdst, const void *src, uint32_t n) { memcpy(vdst, src, n); return 1; }   /* lent "VRAM": plain RAM here */
void dc_zvram_read(void *dst, const void *vsrc, uint32_t n) { memcpy(dst, vsrc, n); }
void dc_zvram_read2(void *dst, const void *vsrc, uint32_t n) { memcpy(dst, vsrc, n); }
static uint32_t rdw(uint32_t a) { uint32_t v = *(volatile uint32_t *)(uintptr_t)a; __asm__ volatile("" ::: "memory"); return v; }
static void wrw(uint32_t a, uint32_t v) { *(volatile uint32_t *)(uintptr_t)a = v; __asm__ volatile("" ::: "memory"); }
/* a store into the page while its AD is compressed (ad_mid), interrupts on: there */
static uint32_t am_va, am_n, am_on; static int am_irq;
static void am_store(void) { const int o = irq_disable(); irq_restore(o); am_n++; am_irq |= (o & 0xF0) != 0; if (am_on) wrw(am_va, rdw(am_va) ^ 0x00400000u); }
static uint32_t expect[FPG][16384];
static uint32_t pexp[NPG][6][4];       /* pressure pages: word 16 q of sub-block j holds pexp[p][j][q], all other words are zero */
static unsigned pround;
static int preg = -1, pfull = 1;        /* pfull: pressure pages stay full pages (their evictions drive the frame clock) */
static void pressure(unsigned rounds) {  /* touch the other pages (compressible) so the clock passes many times */
    if (pfull && preg >= 0) for (uint32_t p = 0; p < NPG; p++) reg[preg].spx[p] = 255;   /* no SP outside its block: slabs would shrink the 9-frame pool */
    for (unsigned r = 0; r < rounds; r++, pround++)   /* sub-block (round / 8) % 6: a page's changed set grows past PT_MAX */
        for (uint32_t p = 16; p < NPG; p++) {
            uint32_t a = VA + p * PGB, j = (pround >> 3) % 6u, q = pround & 3u, v = p * 0x01010101u + pround + 1u;
            wrw(a + j * 4096u + q * 64u, v); pexp[p][j][q] = v; (void)rdw(a + 0x8000);
        }
}
static uint32_t fe[8][16384];           /* background evictor test: fresh pages */
static const unsigned fpg[8] = { 6, 7, 8, 9, 11, 13, 14, 15 };
static int hreg, hook_mode, hook_hits;
static void hook(unsigned v) {           /* bg_mid: between the evictor's compress and its commit */
    uint32_t own = fown[v];
    if (own == NOWN || (int)(own >> 16) != hreg) return;
    for (unsigned k = 0; k < 8; k++) if ((own & 0xFFFFu) == fpg[k]) {
        if (hook_mode == 1) { volatile uint32_t *w = (volatile uint32_t *)(apool + ((uint32_t)v << 16)); w[77] ^= 0x01020304u; fe[k][77] = w[77]; hook_hits++; }   /* P1 store: hash */
        if (hook_mode == 2) { uint32_t a = VA + fpg[k] * PGB + 4 * 77; wrw(a, rdw(a)); hook_hits++; }   /* VA touch, same value: FR_REF */
        if (hook_mode == 3) {                            /* write + revert through the VA, then a fault-path sweep clears FR_REF */
            uint32_t a = VA + fpg[k] * PGB + 4 * 77, x = rdw(a);
            wrw(a, x ^ 0x80000000u); wrw(a, x);
            int o = irq_disable(); fref[v] &= ~FR_REF; irq_restore(o);
            hook_hits++;
        }
    }
}
static int fverify(void) {
    for (unsigned k = 0; k < 8; k++) for (uint32_t w = 0; w < 16384; w++) {
        uint32_t g = rdw(VA + fpg[k] * PGB + w * 4);
        if (g != fe[k][w]) { printf("INFO fresh page %u word %lu: %08lx != %08lx\n", fpg[k], (unsigned long)w, (unsigned long)g, (unsigned long)fe[k][w]); return 0; }
    }
    return 1;
}
static int pverify(void) {               /* every pressure page (restores them all) */
    for (uint32_t p = 16; p < NPG; p++) for (uint32_t w = 0; w < 16384; w++) {
        uint32_t j = w >> 10, q = (w & 1023u) >> 4, e = !(w & 15u) && q < 4 && j < 6 ? pexp[p][j][q] : 0, g = rdw(VA + p * PGB + w * 4);
        if (g != e) { printf("INFO pressure page %lu word %lu: %08lx != %08lx\n", (unsigned long)p, (unsigned long)w, (unsigned long)g, (unsigned long)e); return 0; }
    }
    return 1;
}
static int verify(unsigned p) {
    for (uint32_t w = 0; w < 16384; w++) if (rdw(VA + p * PGB + w * 4) != expect[p][w]) { printf("INFO page %u word %lu: %08lx != %08lx\n", p, (unsigned long)w, (unsigned long)rdw(VA + p * PGB + w * 4), (unsigned long)expect[p][w]); return 0; }
    return 1;
}
static uint32_t sv_hold[POOLF], sv_nh, sv_pin[POOLF];
static void sv_starve(int except_a, int except_b) {   /* IRQs off: every free frame held, every owned frame pinned but two */
    uint32_t x, now = now_ms();
    sv_nh = 0;
    while (sv_nh < POOLF && ((x = anon_frame_raw()) || (x = sp_shrink()))) sv_hold[sv_nh++] = x;   /* free frames, then the slabs */
    for (unsigned i = 0; i < zn; i++) { sv_pin[i] = fpin[i]; if (fown[i] != NOWN && (int)i != except_a && (int)i != except_b) fpin[i] = (now - 1u) | 1u; }
}
static void sv_end(void) {                             /* IRQs off: pins back, held frames to the pool */
    for (unsigned i = 0; i < zn; i++) fpin[i] = sv_pin[i];
    while (sv_nh) afree[nafree++] = sv_hold[--sv_nh] | 0x80000000u;
    anon_used_update();
}
static uint32_t sv_rel_ms, sv_rel_n;
static void *sv_release(void *a) {                    /* the game frees memory a little later: one held frame back */
    (void)a;
    uint32_t t0 = now_ms();
    thd_sleep(150);
    int o = irq_disable();
    if (sv_nh) { afree[nafree++] = sv_hold[--sv_nh] | 0x80000000u; sv_rel_n++; }
    sv_rel_ms = now_ms() - t0;
    irq_restore(o);
    return NULL;
}
static uint32_t utlb_ent(uint32_t va) {   /* data word of the valid UTLB entry mapping va's 64 KiB page, 0 = none */
    for (unsigned i = 0; i < 64; i++) {
        uint32_t a = *(volatile uint32_t *)(0xF6000000u | (i << 8)), d = *(volatile uint32_t *)(0xF7000000u | (i << 8));
        if ((d & 0x100u) && ((a ^ va) & 0xFFFF0000u) == 0) return d;
    }
    return 0;
}
int main(int argc, char **argv) {
    (void)argc; (void)argv;
    uint8_t *pool = memalign(PGB, POOLF * PGB);
    file = memalign(32, FPG * PGB);
    for (uint32_t w = 0; w < FPG * PGB / 4; w++) ((uint32_t *)file)[w] = xr();
    CHECK("init", pool && file && dc_vm_init(NULL, 0) == 0 && dc_vm_anon_pool(pool, POOLF * PGB, DC_VM_64K) == 0, "init");
    int id = dc_vm_add_anon(VA, NPG * PGB);
    preg = id;
    CHECK("add", id >= 0 && reg[id].fsi && reg[id].apc, "id %d", id);
#ifdef PLAY_ONLY                                        /* only the stage-play section (seconds) */
    pvr_init_defaults();
    goto play;
#endif
#ifdef LOOK_ONLY                                        /* only the pages that leave by parts */
    goto look;
#endif
#ifdef RAW_ONLY                                         /* from the raw tier on */
    goto raw;
#endif
    {   /* aged copies give way to frames (kept_frame), first on the empty pool (the 9-frame pool has room for 5 dense pages
         * and their copies only before the other tests fill it): with a short cycle (rd16) and the aged copies' blocks + the
         * free ones at ZC_SLACK, copies go (oldest first) until a zframe empties, its frame back to the pool; with a long
         * cycle none goes; census and contents stay exact; then the fault path does it (zero-fill faults, no frame free) */
        const uint32_t VA7 = 0x17000000u, NF = 5;
        int fid = dc_vm_add_anon(VA7, NF * PGB), o;
        #define FV(q_, w_) (((w_) & 7u) ? 0u : (((q_) + 1u) * 2654435761u ^ (w_) * 40503u) + 1u)   /* 16.4 KiB compressed (1 in 4: refused) */
        for (uint32_t q = 0; fid >= 0 && q < NF; q++) { reg[fid].spx[q] = 255; for (uint32_t w = 0; w < 16384; w += 8) wrw(VA7 + q * PGB + 4 * w, FV(q, w)); }
        o = irq_disable();
        for (uint32_t q = 0; fid >= 0 && q < NF; q++) if (reg[fid].apt[q]) { unsigned i = fidx(reg[fid].apt[q]); fpin[i] = 0; zr_store(i, 1); }
        tlb_flush_dyn();
        irq_restore(o);
        for (uint32_t q = 0; fid >= 0 && q < NF; q++) (void)rdw(VA7 + q * PGB + 64);   /* restored whole: copies kept */
        o = irq_disable();
        unsigned nk = 0;
        for (unsigned i = 0; i < zn; i++) {
            uint32_t own = fown[i];
            if (own == NOWN || reg[own >> 16].kind != K_ANON || reg[own >> 16].ashift != 16 || !reg[own >> 16].czh) continue;
            uint16_t h = reg[own >> 16].apt[own & 0xFFFFu] ? reg[own >> 16].czh[own & 0xFFFFu] : 0;
            if (h && h != DC_ZR_ZERO) { fkt[i] = (uint16_t)(zs.stored - KEEP_AGE - 5u - i); nk++; }
        }
        int32_t rd0 = rd16;
        rd16 = 20 * 16;                                  /* a long cycle (a load): every copy stays */
        uint32_t kd2 = kfd, kc2 = zs.kcur;
        int got2 = kept_frame();
        uint32_t blk = dc_zr_free_blocks(), fb0 = blk, na0 = nafree, kf0 = kfr, kd0 = kfd, kc0 = zs.kcur, kb0 = zs.kbytes, zf0 = dc_zr_frames();
        (void)kept_oldest(&blk);
        rd16 = 0;                                        /* a short one (g84 DR: every restore within 16 stores) */
        int feas = blk >= ZC_SLACK && zf0, got = kept_frame();
        rd16 = rd0;
        uint32_t sum = 0, cnt = 0;
        for (unsigned i = 0; i < zn; i++) {
            uint32_t own = fown[i];
            if (own == NOWN || reg[own >> 16].kind != K_ANON || reg[own >> 16].ashift != 16 || !reg[own >> 16].czh) continue;
            uint16_t h = reg[own >> 16].apt[own & 0xFFFFu] ? reg[own >> 16].czh[own & 0xFFFFu] : 0;
            if (h && h != DC_ZR_ZERO) { cnt++; sum += zr_len(h); }
        }
        uint32_t na1 = nafree, zf1 = dc_zr_frames(), fb1 = dc_zr_free_blocks();
        irq_restore(o);
        printf("INFO kept frame: %u copies (%lu KiB) aged, free blocks %lu, reachable %lu: %s, %lu copies dropped, frames free %lu -> %lu, zframes %lu -> %lu, free blocks -> %lu\n",
               nk, (unsigned long)(kb0 >> 10), (unsigned long)fb0, (unsigned long)blk, got ? "frame" : "none", (unsigned long)(kfd - kd0),
               (unsigned long)na0, (unsigned long)na1, (unsigned long)zf0, (unsigned long)zf1, (unsigned long)fb1);
        CHECK("kept_frame_long", !got2 && kd0 == kd2 && kc0 == kc2, "got %d dropped %lu", got2, (unsigned long)(kd0 - kd2));
        CHECK("kept_frame", fid >= 0 && nk && feas && got && na1 > na0 && zf1 < zf0 && kfr == kf0 + 1u && kc0 - zs.kcur == kfd - kd0
              && zs.kcur == cnt && zs.kbytes == sum, "fid %d copies %u feasible %d got %d frames %lu -> %lu zframes %lu -> %lu kfr %lu dropped %lu kcur %lu cnt %lu kbytes %lu sum %lu",
              fid, nk, feas, got, (unsigned long)na0, (unsigned long)na1, (unsigned long)zf0, (unsigned long)zf1, (unsigned long)(kfr - kf0), (unsigned long)(kfd - kd0),
              (unsigned long)zs.kcur, (unsigned long)cnt, (unsigned long)zs.kbytes, (unsigned long)sum);
        int okf = fid >= 0;
        for (uint32_t q = 0; okf && q < NF; q++) for (uint32_t w = 0; w < 16384 && okf; w++) okf &= rdw(VA7 + q * PGB + 4 * w) == FV(q, w);
        o = irq_disable();
        for (uint32_t q = 0; okf && q < NF; q++) if (reg[fid].apt[q]) { unsigned i = fidx(reg[fid].apt[q]); fpin[i] = 0; okf &= zr_store(i, 1) > 0; }
        tlb_flush_dyn();
        irq_restore(o);
        for (uint32_t q = 0; okf && q < NF; q++) for (uint32_t w = 0; w < 16384 && okf; w++) okf &= rdw(VA7 + q * PGB + 4 * w) == FV(q, w);
        CHECK("kept_frame_contents", okf, "fid %d", fid);
        uint32_t kf1 = kfr, kd1 = kfd;                 /* the fault path: zero-fill faults with no frame free take aged copies */
        const uint32_t VA8 = 0x18000000u, NZ = 6;
        int zid = dc_vm_add_anon(VA8, NZ * PGB), okz = zid >= 0;
        o = irq_disable();
        for (unsigned i = 0; i < zn; i++) {
            uint32_t own = fown[i];
            if (own == NOWN || reg[own >> 16].kind != K_ANON || reg[own >> 16].ashift != 16 || !reg[own >> 16].czh) continue;
            uint16_t h = reg[own >> 16].apt[own & 0xFFFFu] ? reg[own >> 16].czh[own & 0xFFFFu] : 0;
            if (h && h != DC_ZR_ZERO) fkt[i] = (uint16_t)(zs.stored - KEEP_AGE - 5u - i);
        }
        uint32_t kc1 = zs.kcur;
        rd16 = 0;                                        /* a short cycle */
        irq_restore(o);
        for (uint32_t q = 0; okz && q < NZ; q++) wrw(VA8 + q * PGB + 4 * q, 0xC0DE0000u + q);   /* back to back: the evictor does not run */
        rd16 = rd0;
        for (uint32_t q = 0; okz && q < NZ; q++) okz &= rdw(VA8 + q * PGB + 4 * q) == 0xC0DE0000u + q;
        for (uint32_t q = 0; okf && q < NF; q++) for (uint32_t w = 0; w < 16384 && okf; w++) okf &= rdw(VA7 + q * PGB + 4 * w) == FV(q, w);
        printf("INFO kept frame on faults: %lu frames from %lu aged copies (of %lu)\n", (unsigned long)(kfr - kf1), (unsigned long)(kfd - kd1), (unsigned long)kc1);
        CHECK("fault_kept_frame", okz && okf && kfr > kf1, "VA8 ok %d VA7 ok %d frames %lu", okz, okf, (unsigned long)(kfr - kf1));
        if (zid >= 0) dc_vm_anon_release(VA8, NZ * PGB);
        if (fid >= 0) dc_vm_anon_release(VA7, NF * PGB);
        #undef FV
    }
    {   /* lent VRAM (plan item A: src/mem/dc_cold.c lends the L2-head slots of pinned code pages; here 64 KiB of RAM each):
         * lend, migrate (RAM zframes into the lent zframes, their frames back to the pool), restores and stores through
         * them, reclaim (only with room: never a compress), then a pause-like second lend / reclaim; every page exact */
        static uint8_t lbuf[3 * 65536] __attribute__((aligned(32)));
        const uint32_t VA9 = 0x19000000u, NL = 3, NP = 6;
        int lid = dc_vm_add_anon(VA9, NP * PGB), o, okl = lid >= 0;
        #define LV(q_, w_) (((w_) & 7u) ? 0u : (((q_) + 7u) * 2246822519u ^ (w_) * 3266489917u) + 1u)
        for (uint32_t q = 0; okl && q < NP; q++) { reg[lid].spx[q] = 255; for (uint32_t w = 0; w < 16384; w += 8) wrw(VA9 + q * PGB + 4 * w, LV(q, w)); }
        o = irq_disable();
        for (uint32_t q = 0; okl && q < NP; q++) if (reg[lid].apt[q]) { unsigned i = fidx(reg[lid].apt[q]); fpin[i] = 0; zr_store(i, 1); }
        tlb_flush_dyn();
        irq_restore(o);
        uint32_t zf0 = dc_zr_frames(), ff0 = frames_free(), vt, vu;
        unsigned nl = 0, mig = 0, rec = 0, tries = 0;
        for (uint32_t k = 0; k < NL; k++) nl += dc_vm_zr_lend((uint32_t)(uintptr_t)(lbuf + k * 65536u)) != 0;
        mig = dc_vm_zr_migrate(8);
        vu = dc_zr_vblocks(&vt);
        uint32_t zf1 = dc_zr_frames(), ff1 = frames_free();
        printf("INFO lent: %u lent, %u zframes migrated: RAM zframes %lu -> %lu, frames free %lu -> %lu, VRAM %lu of %lu blocks\n", nl, mig,
               (unsigned long)zf0, (unsigned long)zf1, (unsigned long)ff0, (unsigned long)ff1, (unsigned long)vu, (unsigned long)vt);
        CHECK("lend_migrate", okl && nl == NL && dc_zr_vlent() == NL && mig && zf1 < zf0 && ff1 > ff0 && vt == NL * 32u && vu,
              "lid %d lent %u migrated %u zframes %lu -> %lu free %lu -> %lu vram %lu/%lu", lid, nl, mig, (unsigned long)zf0, (unsigned long)zf1,
              (unsigned long)ff0, (unsigned long)ff1, (unsigned long)vu, (unsigned long)vt);
        for (uint32_t q = 0; okl && q < NP; q++) for (uint32_t w = 0; w < 16384 && okl; w++) okl &= rdw(VA9 + q * PGB + 4 * w) == LV(q, w);
        o = irq_disable();                           /* stored again: the blocks go to the lent VRAM first */
        for (uint32_t q = 0; okl && q < NP; q++) if (reg[lid].apt[q]) { unsigned i = fidx(reg[lid].apt[q]); fpin[i] = 0; zr_store(i, 1); }
        tlb_flush_dyn();
        irq_restore(o);
        for (uint32_t q = 0; okl && q < NP; q += 2) for (uint32_t w = 0; w < 16384 && okl; w++) okl &= rdw(VA9 + q * PGB + 4 * w) == LV(q, w);
        CHECK("lend_contents", okl, "-");
        for (int round = 0; round < 2; round++) {    /* reclaim (no room: later, as play_watch's ticks), then a pause-like lend again */
            for (tries = 0; dc_zr_vlent() && tries < 40; tries++) {
                for (uint32_t k = 0; k < NL; k++) rec += dc_vm_zr_reclaim((uint32_t)(uintptr_t)(lbuf + k * 65536u)) != 0;
                if (!dc_zr_vlent()) break;
                o = irq_disable();                       /* no room: as the game's menus (the stage's heap released), frames
                                                         * free up: the pressure pages go to the store */
                for (unsigned i = 0; i < zn; i++) if (fown[i] != NOWN && (int)(fown[i] >> 16) == preg) { fpin[i] = 0; zr_store(i, 1); }
                tlb_flush_dyn();
                irq_restore(o);
                thd_sleep(15);
            }
            okl &= !dc_zr_vlent();
            if (okl) memset(lbuf, 0xDB, sizeof lbuf);   /* the slots are the L2's again (only once none is lent) */
            for (uint32_t q = 0; okl && q < NP; q++) for (uint32_t w = 0; w < 16384 && okl; w++) okl &= rdw(VA9 + q * PGB + 4 * w) == LV(q, w);
            okl &= pverify();
            if (round) break;
            for (uint32_t k = 0; k < NL; k++) dc_vm_zr_lend((uint32_t)(uintptr_t)(lbuf + k * 65536u));
            o = irq_disable();
            for (uint32_t q = 0; okl && q < NP; q++) if (reg[lid].apt[q]) { unsigned i = fidx(reg[lid].apt[q]); fpin[i] = 0; zr_store(i, 1); }
            tlb_flush_dyn();
            irq_restore(o);
            mig += dc_vm_zr_migrate(8);
        }
        printf("INFO lent: reclaimed %u (no room %lu), %u migrations in all, lent now %lu\n", rec, (unsigned long)zls.nroom, mig, (unsigned long)dc_zr_vlent());
        CHECK("lend_reclaim", okl && rec == 2 * NL && !dc_zr_vlent(), "contents %d reclaimed %u lent %lu", okl, rec, (unsigned long)dc_zr_vlent());
        if (lid >= 0) dc_vm_anon_release(VA9, NP * PGB);
        #undef LV
    }
    {   /* targeted zvram yield (dc_vm_zv_yield_at; src/mem/dc_zvram.c dc_zvram_release_run): a zvram zframe (64 KiB of RAM
         * here) takes stored pages (the rest of the store full); yielded by address, its blocks move out (pool frames as
         * needed), it leaves the store, and every page reads back exact */
        static uint8_t vbuf[65536] __attribute__((aligned(32)));
        static uint16_t junk[512];
        static uint8_t jsrc[2048];
        const uint32_t VA10 = 0x1A000000u, NP = 4;
        int yid = dc_vm_add_anon(VA10, NP * PGB), o, oky = yid >= 0;
        unsigned nj = 0;
        #define YV(q_, w_) (((w_) & 7u) ? 0u : (((q_) + 11u) * 2654435761u ^ (w_) * 2246822519u) + 1u)
        for (uint32_t q = 0; oky && q < NP; q++) { reg[yid].spx[q] = 255; for (uint32_t w = 0; w < 16384; w += 8) wrw(VA10 + q * PGB + 4 * w, YV(q, w)); }
        o = irq_disable();
        while (nj < 512 && dc_zr_fits(2048)) { uint16_t h = dc_zr_put(jsrc, 2048); if (!h) break; junk[nj++] = h; }   /* no room elsewhere */
        int nv = dc_zr_vadd((uint32_t)(uintptr_t)vbuf);
        for (uint32_t q = 0; oky && q < NP; q++) if (reg[yid].apt[q]) { unsigned i = fidx(reg[yid].apt[q]); fpin[i] = 0; zr_store(i, 1); }
        tlb_flush_dyn();
        uint32_t vt, vu = dc_zr_vblocks(&vt), used0 = dc_zr_vused((uint32_t)(uintptr_t)vbuf), other = dc_zr_vused((uint32_t)(uintptr_t)vbuf + 65536u);
        for (unsigned k = 0; k < nj; k++) dc_zr_free(junk[k]);
        for (uint32_t zf; (zf = dc_zr_reap()); ) afree[nafree++] = zf | 0x80000000u;
        uint32_t a = dc_vm_zv_yield_at((uint32_t)(uintptr_t)vbuf), vt1, vu1 = dc_zr_vblocks(&vt1);
        irq_restore(o);
        memset(vbuf, 0xDB, sizeof vbuf);                 /* VRAM the textures have now */
        for (uint32_t q = 0; oky && q < NP; q++) for (uint32_t w = 0; w < 16384 && oky; w++) oky &= rdw(VA10 + q * PGB + 4 * w) == YV(q, w);
        oky &= pverify();
        printf("INFO zvram yield at: %d zframe added, %u junk entries, its blocks in use %lu (VRAM %lu of %lu -> %lu of %lu)\n", nv, nj,
               (unsigned long)used0, (unsigned long)vu, (unsigned long)vt, (unsigned long)vu1, (unsigned long)vt1);
        CHECK("zvram_yield_at", oky && nv == 1 && used0 && used0 != ~0u && other == ~0u && a == (uint32_t)(uintptr_t)vbuf && vt1 == vt - 32u
              && dc_zr_vused((uint32_t)(uintptr_t)vbuf) == ~0u && dc_vm_zv_yield_at((uint32_t)(uintptr_t)vbuf) == 0,
              "ok %d added %d used %lu a %08lx vram %lu -> %lu", oky, nv, (unsigned long)used0, (unsigned long)a, (unsigned long)vt, (unsigned long)vt1);
        if (yid >= 0) dc_vm_anon_release(VA10, NP * PGB);
        #undef YV
    }
    {   /* dc_vm_peek want sets (dc_vmpeek.h) on the real tables and pool: one page read in ~95 ranges, a chain of pieces without gaps */
        static uint8_t in[2048], wslot;
        uint8_t *pgb = memalign(32, PGB);
        uint32_t dropped = 0, lines0 = 0, lines1 = 0, held;
        unsigned nw = 0, np = 0, nr = 0, fail = 0, got = 0;
        int o = irq_disable(), e = pgb && xln ? xw_new(&wslot, &dropped) : -1, okw = e >= 0;
        for (unsigned k = 0; k < NXL; k++) lines0 += xused[k >> 5] >> (k & 31) & 1u;
        for (uint32_t k = 0; okw && k < PGB; k++) pgb[k] = (uint8_t)xr();
        for (unsigned t = 0; t < 100 && okw; t++) {
            unsigned a = xr() % 2048, n = 1 + xr() % 3, b = a + n - 1 < 2047 ? a + n - 1 : 2047;
            xw_put(&xw[e], a, b);
            for (unsigned l = a; l <= b; l++) in[l] = 1;
        }
        for (unsigned l = 0; l < 2048; l++) nw += in[l];
        if (okw) got = xw_save(&xw[e], pgb, &fail);
        int last = -1;
        for (const xw_t *w = okw ? &xw[e] : NULL; w; w = xw_next(w)) {   /* sorted and disjoint over the whole chain, one owner */
            np++; nr += w->nr;
            if (w->slot != &wslot || !w->nr || w->nr > XWR) okw = 0;
            for (unsigned k = 0; k < w->nr; k++) { if (!w->rn[k] || (int)w->rs[k] <= last) okw = 0; last = w->rs[k] + w->rn[k] - 1; }
        }
        for (unsigned l = 0; l < 2048 && okw; l++) {     /* exactly the lines read, with their bytes, by both lookups */
            int q = xw_line(&xw[e], l);
            const uint8_t *s = xw_at(&xw[e], l * XL + 4, 24);
            if ((q >= 0) != in[l] || (s != NULL) != in[l] || (q >= 0 && (memcmp(xln[q], pgb + l * XL, XL) || s != xln[q] + 4))) okw = 0;
        }
        held = e >= 0 ? xw_held(&xw[e]) : 0;
        if (e >= 0) { xw_unsnap(&xw[e]); xw_drop(&xw[e]); }
        for (unsigned k = 0; k < NXL; k++) lines1 += xused[k >> 5] >> (k & 31) & 1u;
        irq_restore(o);
        free(pgb);
        CHECK("want_ranges", okw && !fail && np > 1 && got == nw && held == nw && !wslot && lines0 == lines1,
              "ok %d: %u lines read in %u ranges, %u pieces, %u saved, %u without room; pool lines %lu -> %lu, sets dropped %lu", okw, nw, nr, np, got, fail,
              (unsigned long)lines0, (unsigned long)lines1, (unsigned long)dropped);
    }
    dc_vm_set_refill(refill);
    /* the loader read: file bytes into pages 0..FPG-1, then noted */
    for (unsigned p = 0; p < FPG; p++) for (uint32_t w = 0; w < 16384; w++) { expect[p][w] = ((uint32_t *)file)[p * 16384 + w]; wrw(VA + p * PGB + w * 4, expect[p][w]); }
    dc_vm_note_file(VA, FPG * PGB, 7, 0, 0);
    CHECK("noted", reg[id].fsa[0] == 7 && reg[id].fsa[FPG - 1] == 7 && reg[id].fsi[0] && reg[id].pst[0] == PST_CLEAN, "fsa %lu fsi %u pst %u",
          (unsigned long)reg[id].fsa[0], reg[id].fsi[0], reg[id].pst[0]);
    /* page 0: 2 sub-blocks written; page 2: 10 sub-blocks; page 4: 1 word in the last sub-block; 1, 3, 5 untouched */
    for (unsigned k = 0; k < 2; k++) { uint32_t o = (1 + k * 4) * 4096 + 100; expect[0][o / 4] ^= 0xDEADBEEFu; wrw(VA + o, expect[0][o / 4]); }
    for (unsigned k = 0; k < 10; k++) { uint32_t o = k * 4096 + 8; expect[2][o / 4] += 1; wrw(VA + 2 * PGB + o, expect[2][o / 4]); }
    { uint32_t o = 15 * 4096 + 4092; expect[4][o / 4] = 0x12345678u; wrw(VA + 4 * PGB + o, expect[4][o / 4]); }
    pressure(40);
    printf("INFO after pressure: drops %lu ddrops %lu dbig %lu hashmiss %lu dcur %lu dbytes %lu nz-resident p0 %d p2 %d\n", (unsigned long)fs.drops,
           (unsigned long)fs.ddrops, (unsigned long)fs.dbig, (unsigned long)fs.hashmiss, (unsigned long)zs.dcur, (unsigned long)zs.dbytes,
           reg[id].apt[0] != 0, reg[id].apt[2] != 0);
    CHECK("plain_drops", fs.drops >= 3 && !reg[id].apt[1] && !reg[id].apt[3] && reg[id].fsa[1] && !reg[id].czh[1], "drops %lu apt1 %lx fsa1 %lx",
          (unsigned long)fs.drops, (unsigned long)reg[id].apt[1], (unsigned long)reg[id].fsa[1]);
    CHECK("delta_drop", fs.ddrops >= 2 && !reg[id].apt[0] && reg[id].czh[0] && fdelta(&reg[id], 0) && sdm[reg[id].fsi[0] - 1] == 0x22u, "ddrops %lu apt0 %lx czh0 %u",
          (unsigned long)fs.ddrops, (unsigned long)reg[id].apt[0], reg[id].czh[0]);
    unsigned s2 = reg[id].fsi[2] ? reg[id].fsi[2] - 1u : 0;   /* page 2: 10 sub-blocks changed, refused: queued for its AD */
    CHECK("delta_big", fs.dbig >= 1 && reg[id].fsa[2] && reg[id].fsi[2] && adq[s2] == 1 && ad.q >= 1, "dbig %lu fsa2 %lx fsi2 %u adq %u",
          (unsigned long)fs.dbig, (unsigned long)reg[id].fsa[2], reg[id].fsi[2], adq[s2]);
    uint32_t rr0 = fs.rereads, d0 = fs.drr;
    int ok = 1;
    for (unsigned p = 0; p < FPG; p++) ok &= verify(p);
    CHECK("contents", ok && fs.rr_bad == 0, "rr_bad %lu", (unsigned long)fs.rr_bad);
    CHECK("rereads", fs.rereads - rr0 >= 4 && fs.drr - d0 >= 2 && reg[id].fsa[0] && (reg[id].pst[0] == PST_DIRTIED || fdelta(&reg[id], 0)),
          "rereads %lu drr %lu pst0 %u", (unsigned long)(fs.rereads - rr0), (unsigned long)(fs.drr - d0), reg[id].pst[0]);
    /* a re-read refused page is not dropped again while it stays in use (FCOLD_MS) */
    uint32_t dd0 = fs.ddrops;
    for (unsigned r = 0; r < 20; r++) { (void)rdw(VA + 0 * PGB + 4 * r); pressure(1); }
    CHECK("fcold_hot_kept", fs.ddrops == dd0 || reg[id].apt[0], "ddrops %lu -> %lu", (unsigned long)dd0, (unsigned long)fs.ddrops);
    ok = verify(0) && verify(4);
    CHECK("contents_2", ok, "-");
    /* cold for FCOLD_MS: dropped again, still correct after the next re-read */
    uint64_t t_end = timer_ms_gettime64() + FCOLD_MS + 1500;
    while (timer_ms_gettime64() < t_end) pressure(1);
    printf("INFO after cold wait: ddrops %lu (was %lu) apt0 %d apt4 %d\n", (unsigned long)fs.ddrops, (unsigned long)dd0, reg[id].apt[0] != 0, reg[id].apt[4] != 0);
    CHECK("fcold_dropped", fs.ddrops > dd0, "ddrops %lu", (unsigned long)fs.ddrops);
    ok = verify(0) && verify(4);
    CHECK("contents_3", ok && fs.rr_bad == 0, "rr_bad %lu", (unsigned long)fs.rr_bad);
    /* release / note_write of DELTA-DROPPED pages: delta freed, page reads zero (release) */
    t_end = timer_ms_gettime64() + FCOLD_MS + 1500;
    while (timer_ms_gettime64() < t_end) pressure(1);
    int was = fdelta(&reg[id], 0) + fdelta(&reg[id], 4);
    uint32_t dc0 = zs.dcur;
    dc_vm_anon_release(VA, PGB);
    dc_vm_note_write(VA + 4 * PGB, PGB);
    CHECK("release_delta", zs.dcur + (unsigned)was == dc0 && !reg[id].czh[0] && !reg[id].fsa[0] && !reg[id].fsa[4] && !reg[id].czh[4] && rdw(VA + 0x1064) == 0,
          "was %d dcur %lu -> %lu czh0 %u fsa0 %lx", was, (unsigned long)dc0, (unsigned long)zs.dcur, reg[id].czh[0], (unsigned long)reg[id].fsa[0]);
    /* AD: page 2 unseen for FCOLD_MS (two waits): the anon thread made its delta, the clock dropped it with only the delta */
    printf("INFO ad: queued %lu made %lu refused %lu nofit %lu raced %lu held %lu (%lu B) drops %lu ms %lu\n", (unsigned long)ad.q, (unsigned long)ad.made,
           (unsigned long)ad.refused, (unsigned long)ad.nofit, (unsigned long)ad.raced, (unsigned long)ad.cur, (unsigned long)ad.bytes,
           (unsigned long)ad.drops, (unsigned long)ad.ms);
    CHECK("ad_drop", ad.made >= 1 && ad.drops >= 1 && !reg[id].apt[2] && (sdm[s2] & SDM_AD) && reg[id].czh[2] && zr_len(reg[id].czh[2]) < 4096,
          "made %lu drops %lu apt2 %lx sdm %lx czh %u", (unsigned long)ad.made, (unsigned long)ad.drops, (unsigned long)reg[id].apt[2],
          (unsigned long)sdm[s2], reg[id].czh[2]);
    for (unsigned p = 1; p < FPG; p++) if (p != 4 && p != 2) ok &= verify(p);
    ok &= verify(2);                                     /* last: resident for ad_kept (the background evictor keeps 3 of the 9 frames free) */
    CHECK("contents_4", ok, "-");
    CHECK("ad_kept", reg[id].apt[2] && adh[s2] && !reg[id].czh[2] && !sdm[s2] && fs.rr_bad == 0, "apt2 %lx adh %u czh %u rr_bad %lu",
          (unsigned long)reg[id].apt[2], adh[s2], reg[id].czh[2], (unsigned long)fs.rr_bad);
    {   /* unchanged since: the next drop reuses the kept AD (no re-read to make it); stored to: made again */
        uint32_t m0 = ad.made, d0a = ad.drops, rf0 = nrefill;
        t_end = timer_ms_gettime64() + FCOLD_MS + 2500;
        while (timer_ms_gettime64() < t_end) pressure(1);
        CHECK("ad_reuse", ad.drops > d0a && ad.made == m0 && !reg[id].apt[2] && nrefill == rf0, "made %lu -> %lu drops %lu -> %lu apt2 %lx refills %u",
              (unsigned long)m0, (unsigned long)ad.made, (unsigned long)d0a, (unsigned long)ad.drops, (unsigned long)reg[id].apt[2], (unsigned)(nrefill - rf0));
        CHECK("contents_ad", verify(2) && fs.rr_bad == 0, "rr_bad %lu", (unsigned long)fs.rr_bad);
        uint32_t o = 3 * 4096 + 516;
        expect[2][o / 4] += 0x00100000u; wrw(VA + 2 * PGB + o, expect[2][o / 4]);
        m0 = ad.made; d0a = ad.drops;
        t_end = timer_ms_gettime64() + FCOLD_MS + 6000;
        while (timer_ms_gettime64() < t_end) pressure(1);
        { uint32_t pa2 = reg[id].apt[2]; unsigned fi = pa2 ? fidx(pa2 | 0x80000000u) : 0;
          printf("INFO ad_stale: q %lu made %lu raced %lu refused %lu nofit %lu dbig %lu adq %u adh %u fref %x seen %u ago (fcold %u) hashmiss %lu\n", (unsigned long)ad.q,
                 (unsigned long)ad.made, (unsigned long)ad.raced, (unsigned long)ad.refused, (unsigned long)ad.nofit, (unsigned long)fs.dbig, adq[s2], adh[s2],
                 pa2 ? fref[fi] : 0xFFu, pa2 ? (unsigned)(uint16_t)(use64() - fseen[fi]) : 0u, (unsigned)FCOLD64, (unsigned long)fs.hashmiss); }
        CHECK("ad_stale", ad.made > m0 && ad.drops > d0a && !reg[id].apt[2], "made %lu -> %lu drops %lu -> %lu apt2 %lx",
              (unsigned long)m0, (unsigned long)ad.made, (unsigned long)d0a, (unsigned long)ad.drops, (unsigned long)reg[id].apt[2]);
        CHECK("contents_ad2", verify(2) && fs.rr_bad == 0, "rr_bad %lu", (unsigned long)fs.rr_bad);
    }
    /* dc_vm_peek: resident page through P1, then the snapshot of its read lines once evicted, without paging it in */
    {
        static const uint32_t ro[3][2] = { { 100, 16 }, { 0x8000, 64 }, { PGB - 64, 64 } };
        uint32_t got[16], w10[8];
        (void)rdw(VA + 3 * PGB);
        for (uint32_t k = 0; k < 16384; k++) wrw(VA + 10 * PGB + 4 * k, (k >> 3) * 3u);   /* page 10: compressible (repeated words), outside pressure() */
        for (unsigned k = 0; k < 8; k++) w10[k] = rdw(VA + 10 * PGB + 64 + 4 * k);
        int okp = 1;
        uint32_t r0 = xs.res;
        for (unsigned k = 0; k < 3; k++) okp &= dc_vm_peek(VA + 3 * PGB + ro[k][0], got, ro[k][1]) == 0 && !memcmp(got, &expect[3][ro[k][0] / 4], ro[k][1]);
        okp &= dc_vm_peek(VA + 10 * PGB + 64, got, 32) == 0 && !memcmp(got, w10, 32);
        CHECK("peek_resident", okp && xs.res - r0 == 4 && reg[id].xwi[3] && reg[id].xwi[10], "res %lu xwi %u %u", (unsigned long)(xs.res - r0), reg[id].xwi[3], reg[id].xwi[10]);
        t_end = timer_ms_gettime64() + FCOLD_MS + 1500;  /* page 3 was re-read (refused + FR_RR): evicted after FCOLD_MS unseen */
        while (timer_ms_gettime64() < t_end) pressure(1);
        uint32_t c0 = xs.cap, s0 = xs.snap, rf0 = nrefill, rs0 = zs.restored;
        printf("INFO peek: apt3 %d apt10 %d snapshots %lu lines %lu\n", reg[id].apt[3] != 0, reg[id].apt[10] != 0, (unsigned long)xs.cap, (unsigned long)xs.lines);
        okp = !reg[id].apt[3] && !reg[id].apt[10];
        for (unsigned k = 0; k < 3; k++) okp &= dc_vm_peek(VA + 3 * PGB + ro[k][0], got, ro[k][1]) == 0 && !memcmp(got, &expect[3][ro[k][0] / 4], ro[k][1]);
        okp &= dc_vm_peek(VA + 10 * PGB + 64, got, 32) == 0 && !memcmp(got, w10, 32);
        CHECK("peek_snapshot", okp && xs.snap - s0 == 4 && !reg[id].apt[3] && !reg[id].apt[10] && nrefill == rf0 && zs.restored == rs0,
              "apt3 %lx apt10 %lx snap %lu refill %u restored %lu cap %lu", (unsigned long)reg[id].apt[3], (unsigned long)reg[id].apt[10],
              (unsigned long)(xs.snap - s0), (unsigned)(nrefill - rf0), (unsigned long)(zs.restored - rs0), (unsigned long)(xs.cap - c0));
        CHECK("peek_unread_miss", dc_vm_peek(VA + 3 * PGB + 0x4000, got, 16) == 1 && !reg[id].apt[3], "-");
        uint32_t l0 = xs.lines;
        (void)rdw(VA + 3 * PGB + 8);                    /* backed again (re-read): the snapshot is freed */
        CHECK("peek_backed_frees", reg[id].apt[3] && xs.lines < l0 && dc_vm_peek(VA + 3 * PGB + 100, got, 16) == 0 && !memcmp(got, &expect[3][25], 16),
              "lines %lu -> %lu", (unsigned long)l0, (unsigned long)xs.lines);
        dc_vm_anon_release(VA + 10 * PGB, PGB);
        CHECK("peek_release", !reg[id].xwi[10] && dc_vm_peek(VA + 10 * PGB + 64, got, 32) == 1, "xwi10 %u", reg[id].xwi[10]);
        CHECK("contents_5", verify(3), "-");
    }
    /* page patches: a retained copy whose page changed in <= PT_MAX sub-blocks is stored as the copy + those sub-blocks */
    {
        static uint32_t pe[16384];
        const unsigned P = 12;
        uint32_t pa = VA + P * PGB;
        for (uint32_t k = 0; k < 16384; k++) { pe[k] = (k & 15) == 0 ? xr() & 0xFFFFu : (k >> 6) * 5u; wrw(pa + 4 * k, pe[k]); }
        static unsigned pev_g;
        #define PEVICT() do { for (pev_g = 0; pev_g < 400 && reg[id].apt[P]; pev_g++) pressure(1); } while (0)
        #define PVERIFY() ({ int ok_ = 1; for (uint32_t k = 0; k < 16384 && ok_; k++) if (rdw(pa + 4 * k) != pe[k]) { ok_ = 0; printf("INFO patch page word %lu\n", (unsigned long)k); } ok_; })
        PEVICT();
        (void)rdw(pa);                                   /* restored, the copy kept */
        uint16_t kh = reg[id].czh[P];
        int kept = reg[id].apt[P] && kh && !pth[kh];
        for (unsigned k = 0; k < 2; k++) { uint32_t o = (2 + 7 * k) * 1024 + 33 * k; pe[o] ^= 0x5A5A0001u; wrw(pa + 4 * o, pe[o]); }   /* sub-blocks 2, 9 */
        uint32_t st0 = zs.ptst;
        PEVICT();
        {   /* judged on the state right after the eviction: anon_evict may prefetch P back once this thread blocks (printf) */
            int o_ = irq_disable();
            uint32_t ap_ = reg[id].apt[P], cz_ = reg[id].czh[P], pt_ = kh ? pth[kh] : 0, pm_ = kh ? ptm[kh] : 0, ns_ = zs.ptst - st0;
            irq_restore(o_);
            CHECK("patch_store", kept && !ap_ && cz_ == kh && pt_ && pm_ == ((1u << 2) | (1u << 9)) && ns_,
                  "rounds %u kept %d apt %lx czh %lu (was %u) pth %lu ptm %04lx stores %lu", pev_g, kept, (unsigned long)ap_, (unsigned long)cz_, kh,
                  (unsigned long)pt_, (unsigned long)pm_, (unsigned long)ns_);
        }
        CHECK("patch_contents", PVERIFY(), "-");
        pe[5 * 1024 + 700] += 3; wrw(pa + 4 * (5 * 1024 + 700), pe[5 * 1024 + 700]);   /* sub-block 5: the mask grows */
        PEVICT();
        kh = reg[id].czh[P];
        CHECK("patch_grow", !reg[id].apt[P] && kh && pth[kh] && ptm[kh] == ((1u << 2) | (1u << 5) | (1u << 9)), "czh %u pth %u ptm %04x", kh, kh ? pth[kh] : 0, kh ? ptm[kh] : 0);
        CHECK("patch_contents2", PVERIFY(), "-");
        for (unsigned j = 0; j < 10; j++) { pe[j * 1024 + 9] = j; wrw(pa + 4 * (j * 1024 + 9), j); }   /* 10 sub-blocks: compressed anew */
        PEVICT();
        kh = reg[id].czh[P];
        CHECK("patch_full", !reg[id].apt[P] && kh && kh != DC_ZR_ZERO && !pth[kh], "czh %u pth %u", kh, kh && kh != DC_ZR_ZERO ? pth[kh] : 0);
        CHECK("patch_contents3", PVERIFY(), "-");
        uint32_t held0 = 0, pt0;                         /* the count now: how many patches survive pverify's restores below
                                                         * depends on the evictor's timing (a longer census printf: 32 -> 0) */
        {
            int o_ = irq_disable();
            for (unsigned h = 1; h < DC_ZR_NENT; h++) held0 += pth[h] != 0;
            pt0 = zs.ptcur;
            irq_restore(o_);
        }
        printf("INFO patches: stores %lu held %lu failed %lu, kchg", (unsigned long)zs.ptst, (unsigned long)zs.ptcur, (unsigned long)zs.ptfail);
        for (unsigned k = 0; k <= NSUBB; k++) printf(" %lu", (unsigned long)kchg[k]);
        printf("\n");
        CHECK("pressure_contents", pverify(), "-");
        uint32_t held = 0;
        for (unsigned h = 1; h < DC_ZR_NENT; h++) held += pth[h] != 0;
        CHECK("patch_count", held0 == pt0 && pt0 > 0 && held == zs.ptcur, "before pverify held %lu ptcur %lu, after held %lu ptcur %lu",
              (unsigned long)held0, (unsigned long)pt0, (unsigned long)held, (unsigned long)zs.ptcur);
        dc_vm_anon_release(pa, PGB);
        held = 0;
        for (unsigned h = 1; h < DC_ZR_NENT; h++) held += pth[h] != 0;
        CHECK("patch_release", held == zs.ptcur && !reg[id].czh[P], "held %lu ptcur %lu czh %u", (unsigned long)held, (unsigned long)zs.ptcur, reg[id].czh[P]);
    }
    /* background evictor (anon_evict): runs while this thread sleeps; keeps BG_RESERVE frames free */
    {
        hreg = id;
        for (unsigned k = 0; k < 8; k++) reg[id].spx[fpg[k]] = 255;   /* full pages: the evictor's frame commits are what is tested */
        for (unsigned k = 0; k < 8; k++) for (uint32_t w = 0; w < 16384; w++) { fe[k][w] = (w & 15) == 0 ? xr() & 0xFFFFu : (w >> 6) * 5u + fpg[k]; wrw(VA + fpg[k] * PGB + 4 * w, fe[k][w]); }
        uint32_t e0 = bg.ev, c0 = bg.cheap, s0 = bg.sync, ff0 = frames_free();
        thd_sleep(300 + PF_TTL64 * 64u);                 /* a full reserve is lent to pages restored ahead; untouched they go back after PF_TTL64 */
        printf("INFO bg: free %lu -> %lu, compressed %lu cheap %lu sync %lu raced %lu refused %lu, %lu ms\n", (unsigned long)ff0, (unsigned long)frames_free(),
               (unsigned long)(bg.ev - e0), (unsigned long)(bg.cheap - c0), (unsigned long)(bg.sync - s0), (unsigned long)bg.raced, (unsigned long)bg.nz, (unsigned long)(bg.ns / 1000000u));
        CHECK("bg_reserve", frames_free() >= BG_RESERVE && bg.ev > e0, "free %lu ev %lu", (unsigned long)frames_free(), (unsigned long)(bg.ev - e0));
        CHECK("bg_contents", fverify() && pverify(), "-");
        bg_mid = hook;
        for (hook_mode = 1; hook_mode <= 3; hook_mode++) {
            uint32_t r0 = bg.raced;
            hook_hits = 0;
            for (unsigned t = 0; t < 12 && !hook_hits; t++) {
                for (unsigned k = 0; k < 8; k++) for (unsigned j = 0; j < 6; j++) {   /* 6 sub-blocks changed: a full compress */
                    uint32_t w = j * 1024 + 5 + t; fe[k][w] += 1; wrw(VA + fpg[k] * PGB + 4 * w, fe[k][w]);
                }
                thd_sleep(40);
            }
            CHECK(hook_mode == 1 ? "bg_race_hash" : hook_mode == 2 ? "bg_race_ref" : "bg_race_revert", hook_hits && bg.raced > r0, "hits %d raced %lu", hook_hits, (unsigned long)(bg.raced - r0));
        }
        bg_mid = NULL;
        CHECK("bg_contents2", fverify() && pverify(), "-");
    }
    /* sub-page residency: pressure pages that came back are stored as SP pages; pressure() touches 2 of their 16 parts a
     * round (sub-block j, part 8): restored into 4 KiB slots, written back when the slot clock takes them changed; pverify
     * reads every part (promotion to a full page at SP_PROMOTE parts) */
    {
        uint32_t dm0 = sps.dm, pr0 = sps.pr, ev0 = sps.ev, wb0 = sps.wb, pm0 = sps.pm;
        pfull = 0;
        for (uint32_t p = 16; p < NPG; p++) reg[id].spx[p] = 0;
        pressure(24);
        thd_sleep(200);                                  /* anon_evict: SP blobs compressed with IRQs on */
        pressure(24);
        unsigned nsp = 0, p1 = 0, p2 = 0;
        for (uint32_t p = 16; p < NPG; p++) { nsp += reg[id].spi[p] != 0; if (!p1 && reg[id].spi[p] && reg[id].spi[p] != SPI_IDLE) p1 = p; }
        printf("INFO sp: pages %u slabs %u, demoted %lu part restores %lu (%lu us avg) hits %lu, slot evictions %lu written %lu failed %lu fallback %lu\n",
               nsp, nslab, (unsigned long)(sps.dm - dm0), (unsigned long)(sps.pr - pr0), (unsigned long)(sps.pr ? sps.ns / 1000u / sps.pr : 0),
               (unsigned long)sps.hit, (unsigned long)(sps.ev - ev0), (unsigned long)(sps.wb - wb0), (unsigned long)sps.wfail, (unsigned long)sps.fb);
        CHECK("sp_parts", sps.dm > dm0 && sps.pr > pr0 && sps.ev > ev0 && sps.wb > wb0 && nslab > 0, "dm %lu pr %lu ev %lu wb %lu slabs %u",
              (unsigned long)(sps.dm - dm0), (unsigned long)(sps.pr - pr0), (unsigned long)(sps.ev - ev0), (unsigned long)(sps.wb - wb0), nslab);
        {   /* SP prefetch: pressure() touches the pages in the same order every round; while this thread sleeps,
             * anon_evict restores the parts the next pages touched last time (into free or already unloaded slots) */
            uint32_t pf0 = sps.pf, ph0 = sps.pfhit, pw0 = sps.pfwaste;
            for (unsigned c = 0; c < 12; c++) {          /* it takes only slots the clock has found unused and that lost their translation: whether */
                pressure(1);                             /* there was one hung on the timing (8 parts, or 1 after the page hash got faster) */
                int o = irq_disable(); memset(sref, 0, sizeof sref[0] * NSLOT); tlb_flush_dyn(); irq_restore(o);
                thd_sleep(30);
            }
            printf("INFO sp prefetch: parts %lu (%lu ms) hit %lu wasted %lu\n", (unsigned long)(sps.pf - pf0), (unsigned long)(sps.pfns / 1000000u),
                   (unsigned long)(sps.pfhit - ph0), (unsigned long)(sps.pfwaste - pw0));
            CHECK("sp_prefetch", sps.pf > pf0 && sps.pfhit > ph0, "parts %lu hit %lu", (unsigned long)(sps.pf - pf0), (unsigned long)(sps.pfhit - ph0));
            CHECK("sp_prefetch_contents", pverify(), "-");
            for (uint32_t p = 16; p < NPG; p++) reg[id].spx[p] = 0;   /* pverify promoted them: SP again */
            pressure(8);
            p1 = 0;
            for (uint32_t p = 16; p < NPG && !p1; p++) if (reg[id].spi[p] && reg[id].spi[p] != SPI_IDLE) p1 = p;
        }
        if (p1) {   /* dc_vm_peek of an SP page: a resident part from its slot (no restore), a part that is not resident misses */
            unsigned dd = reg[id].spi[p1] - 1u, kr = 16, kn = 16;
            for (unsigned k = 0; k < 16; k++) { if (spd[dd].res >> k & 1u) { if (kr == 16 || k < 6) kr = k; } else if (kn == 16) kn = k; }
            uint32_t got[64], want[64], sk0 = xs.spk, ms0 = xs.msp, d0 = sps.pr;
            for (uint32_t i = 0; i < 64; i++) {
                uint32_t w = kr * 1024u + 8u + i, q = (w & 1023u) >> 4;   /* words 8..71 of the part: four 64-byte stamps */
                want[i] = !(w & 15u) && q < 4 && kr < 6 ? pexp[p1][kr][q] : 0;
            }
            int okr = dc_vm_peek(VA + p1 * PGB + kr * 4096u + 32u, got, sizeof got) == 0 && !memcmp(got, want, sizeof got);
            int okn = kn == 16 || dc_vm_peek(VA + p1 * PGB + kn * 4096u + 32u, got, 16) == 1;
            CHECK("peek_sp_part", okr && okn && xs.spk == sk0 + 1 && (kn == 16 || xs.msp == ms0 + 1) && sps.pr == d0 && !reg[id].apt[p1]
                  && reg[id].spi[p1] == dd + 1u, "p %u part %u (not %u) ok %d %d spk %lu msp %lu", p1, kr, kn, okr, okn,
                  (unsigned long)(xs.spk - sk0), (unsigned long)(xs.msp - ms0));
        } else CHECK("peek_sp_part", 0, "no SP page with parts resident");
        if (p1) {   /* the DMA view of an SP page with parts resident: one frame, the blob and the parts merged */
            uint32_t run = 0, pa = dc_vm_phys(VA + p1 * PGB, &run);
            CHECK("sp_flat_dma", reg[id].apt[p1] && !reg[id].spi[p1] && !reg[id].czh[p1] && pa == reg[id].apt[p1], "p %u apt %lx spi %u pa %lx",
                  p1, (unsigned long)reg[id].apt[p1], reg[id].spi[p1], (unsigned long)pa);
        } else CHECK("sp_flat_dma", 0, "no SP page with parts resident");
        CHECK("sp_contents", pverify() && sps.pm > pm0, "promoted %lu", (unsigned long)(sps.pm - pm0));
        for (uint32_t p = 16; p < NPG; p++) reg[id].spx[p] = 0;   /* promoted pages: SP again at once */
        pressure(24);
        for (uint32_t p = 16; p < NPG && !p2; p++) if (reg[id].spi[p] && reg[id].spi[p] != SPI_IDLE) p2 = p;
        if (p2) {
            uint32_t rel0 = sps.rel;
            dc_vm_anon_release(VA + p2 * PGB, PGB);
            memset(pexp[p2], 0, sizeof pexp[p2]);
            CHECK("sp_release", sps.rel == rel0 + 1 && !reg[id].spi[p2] && !reg[id].czh[p2] && !reg[id].apt[p2], "p %u rel %lu spi %u czh %u",
                  p2, (unsigned long)(sps.rel - rel0), reg[id].spi[p2], reg[id].czh[p2]);
        } else CHECK("sp_release", 0, "no SP page with parts resident");
        CHECK("sp_contents2", pverify(), "-");
    }
look:
    /* pages in use leave by parts (lk_step, lk_take): 14 pages in turn through the 9 frames in every "update", 8 of them read and written in 2 parts, 4 in
     * all 16, 2 now one and now the other, at random; every word read is compared with the model, at the end every part of every page (whole again) */
    {
        enum { LP = 14 };
        static uint16_t ver[LP][16];
        const uint32_t tk0 = lk.taken, sp0 = lk.sparse, de0 = lk.dense, lo0 = lk.looks, pm0 = sps.pm;
        uint32_t bad = 0, x = 12345, bp = 0, bk = 0, br = 0;
        #define LX() (x ^= x << 13, x ^= x >> 17, x ^= x << 5, x)
        #define LV(p, k, q) (ver[p][k] ? ((p) << 24 | (k) << 20 | (q) << 16 | ver[p][k]) * 0x9E3779B1u : 0u)
        dc_vm_anon_release(VA + 16 * PGB, (NPG - 16) * PGB);
        memset(pexp, 0, sizeof pexp); memset(ver, 0, sizeof ver);
        for (uint32_t p = 16; p < NPG; p++) reg[id].spx[p] = 0;
        c_play = 1;
        for (uint32_t n = 0; n < 400; n++) {
            const uint32_t turn = LX() % LP;             /* another page first in every round: what is resident at its end changes */
            for (uint32_t i = 0; i < LP; i++) {
                const uint32_t p = (i + turn) % LP;
                if (!reg[id].spi[16 + p]) { reg[id].aes[16 + p] = 0; reg[id].spx[16 + p] = 0; }   /* by parts only after a look, not at the second eviction */
                const int dense = p >= 12 ? (int)((n / 40 + p) & 1u) : p >= 8;
                for (uint32_t k = 0; k < 16; k++) {
                    if (!dense && k != p % 5 && k != 7 + p % 9) continue;
                    const uint32_t va = VA + (16 + p) * PGB + k * 4096u;
                    for (uint32_t q = 0; q < 8; q++) if (rdw(va + q * 500u) != LV(p, k, q) && !bad++) { bp = p; bk = k; br = n; }
                    if (LX() % 3u == 0) { ver[p][k]++; for (uint32_t q = 0; q < 8; q++) wrw(va + q * 500u, LV(p, k, q)); }
                }
            }
            use_update(); lk_step();
            if (n % 16 == 5) {                           /* DMA wants one whole (and is done at once: a pin of PIN_MS holds a ninth of this pool) */
                uint32_t run, pa = dc_vm_phys(VA + (16 + LX() % LP) * PGB, &run);
#ifndef LOOK_PINS
                fpin[fidx(pa)] = 0;
#endif
                (void)pa;
            }
            if (n % 32 == 9) thd_sleep(5);
        }
        CHECK("look_contents", !bad, "%lu words, first page %lu part %lu round %lu", (unsigned long)bad, (unsigned long)bp, (unsigned long)bk, (unsigned long)br);
        for (uint32_t p = 0; p < LP; p++) for (uint32_t k = 0; k < 16; k++) for (uint32_t w = 0; w < 1024; w++) {
            const uint32_t v = rdw(VA + (16 + p) * PGB + k * 4096u + 4 * w);
            bad += v != (w % 125u || w >= 1000u ? 0u : LV(p, k, w / 125u));
        }
        CHECK("look_whole", !bad, "%lu words", (unsigned long)bad);
        CHECK("look_taken", lk.taken - tk0 >= 20 && lk.dense > de0 && sps.pm > pm0, "looks %lu sparse %lu dense %lu by parts %lu refused %lu made whole %lu", (unsigned long)(lk.looks - lo0),
              (unsigned long)(lk.sparse - sp0), (unsigned long)(lk.dense - de0), (unsigned long)(lk.taken - tk0), (unsigned long)lk.refused, (unsigned long)(sps.pm - pm0));
        printf("INFO look: looks %lu sparse %lu dense %lu by parts %lu refused %lu made whole %lu\n", (unsigned long)(lk.looks - lo0), (unsigned long)(lk.sparse - sp0),
               (unsigned long)(lk.dense - de0), (unsigned long)(lk.taken - tk0), (unsigned long)lk.refused, (unsigned long)(sps.pm - pm0));
        c_play = 0;
        #undef LX
        #undef LV
    }
#ifdef LOOK_ONLY
    printf("DELTATEST DONE %d\n", fails);
    return 0;
#endif
    /* prefetch: 4 fresh pages restored in the same order every cycle, evicted after it (as the clock would); while this
     * thread sleeps between cycles anon_evict restores them ahead, so the next cycle's touches are TLB loads */
    {
        dc_vm_anon_release(VA + 16 * PGB, (NPG - 16) * PGB);   /* a quiet pool: pressure pages and fresh pages 4-7 go */
        memset(pexp, 0, sizeof pexp);
        for (unsigned k = 4; k < 8; k++) { dc_vm_anon_release(VA + fpg[k] * PGB, PGB); memset(fe[k], 0, sizeof fe[k]); }
        for (unsigned k = 0; k < 4; k++) { uint32_t run; (void)dc_vm_phys(VA + fpg[k] * PGB, &run); reg[id].spx[fpg[k]] = 255; }   /* full pages */
        printf("INFO sp after release: slabs %u\n", nslab);
        uint32_t h0 = pfs.hit, p0 = pfs.pf, r0 = zs.restored;
        for (unsigned cyc = 0; cyc < 6; cyc++) {
            for (unsigned k = 0; k < 4; k++) (void)rdw(VA + fpg[k] * PGB + 4 * (cyc + 1));
            int o = irq_disable();
            for (unsigned k = 0; k < 4; k++) if (reg[id].apt[fpg[k]]) zr_store(fidx(reg[id].apt[fpg[k]] | 0x80000000u), 1);
            tlb_flush_dyn();
            irq_restore(o);
            uint32_t pa_ = pfs.pf, wa_ = pfs.waste;
            thd_sleep(40);
            unsigned out = 0, res = 0;
            for (unsigned q = 0; q < zn; q++) out += fown[q] != NOWN && (fref[q] & FR_PF) && (uint16_t)(use64() - fseen[q]) < PF_TTL64;
            for (unsigned k = 0; k < 4; k++) res |= (reg[id].apt[fpg[k]] != 0) << k;
            printf("INFO prefetch cycle %u: hits %lu restores %lu | slept: prefetched %lu wasted %lu, untouched %u, A-D resident %x, free %lu, last %lx cur %lx left %u\n", cyc,
                   (unsigned long)(pfs.hit - h0), (unsigned long)(zs.restored - r0), (unsigned long)(pfs.pf - pa_), (unsigned long)(pfs.waste - wa_), out, res,
                   (unsigned long)frames_free(), (unsigned long)pf_last, (unsigned long)pf_cur, pf_left);
        }
        printf("INFO prefetch: %lu (%lu ms) hit %lu wasted %lu, demand restores %lu\n", (unsigned long)(pfs.pf - p0), (unsigned long)(pfs.ns / 1000000u),
               (unsigned long)(pfs.hit - h0), (unsigned long)pfs.waste, (unsigned long)(zs.restored - r0));
        CHECK("prefetch_hit", pfs.pf > p0 && pfs.hit - h0 >= 8 && zs.restored - r0 <= 12, "pf %lu hit %lu restores %lu", (unsigned long)(pfs.pf - p0),
              (unsigned long)(pfs.hit - h0), (unsigned long)(zs.restored - r0));
        CHECK("prefetch_contents", fverify() && pverify(), "-");
        printf("INFO touch census: %lu pages:", (unsigned long)ftrn);
        for (unsigned k = 0; k <= 16; k++) printf(" %lu", (unsigned long)ftrh[k]);
        printf("\n");
        CHECK("touch_census", ftrk && ftrn > 0, "ftrk %p n %lu", (void *)ftrk, (unsigned long)ftrn);
    }
    /* TLB-miss vector (dc_vm_vbr): refills of resident pages served without the KOS context save; same state as miss().
     * No printf until the results are taken (a blocked print lets anon_evict run and evict the pages). */
    {
        uint32_t pg[8], np = 0, vbr;
        __asm__ volatile("stc vbr,%0" : "=r"(vbr));
        int o = irq_disable();
        for (uint32_t p = 0; p < NPG && np < 8; p++) if (reg[id].apt[p] && !reg[id].spi[p]) pg[np++] = p;
        for (uint32_t k = 0; k < np; k++) { unsigned fi = fidx(reg[id].apt[pg[k]]); fref[fi] &= ~FR_REF; if (ftrk) ftrk[fi] = 0; }
        tlb_flush_dyn();
        irq_restore(o);
        uint32_t h0 = dc_vm_fast.hits, m0 = dc_vm_stats.miss_anon, okv = 1, refs = 0;
        for (uint32_t k = 0; k < np; k++) okv &= rdw(VA + pg[k] * PGB + 4 * k) == *(volatile uint32_t *)(uintptr_t)((reg[id].apt[pg[k]] | 0x80000000u) + 4 * k);
        for (uint32_t k = 0; k < np; k++) refs += (fref[fidx(reg[id].apt[pg[k]])] & FR_REF) != 0;
        uint32_t hv = dc_vm_fast.hits - h0, mv = dc_vm_stats.miss_anon - m0;
        /* D bit: a CLEAN page is loaded with D = 0 (its first store raises the initial-page-write exception on hardware;
         * flycast's dynarec skips it, so the UTLB entry itself is read back), a DIRTIED one with D = 1: the vector loads the
         * same entry as the C path */
        uint32_t p = pg[0], dv[2], dcp[2], h1 = dc_vm_fast.hits;
        for (unsigned c = 0; c < 2; c++) for (unsigned m = 0; m < 2; m++) {   /* c: CLEAN / DIRTIED, m: vector / C path */
            o = irq_disable(); reg[id].pst[p] = c ? PST_DIRTIED : PST_CLEAN; dc_vm_fast.off = m; tlb_flush_dyn(); irq_restore(o);
            (void)rdw(VA + p * PGB + 64);
            uint32_t d = utlb_ent(VA + p * PGB);
            if (m) dcp[c] = d; else dv[c] = d;
        }
        o = irq_disable(); dc_vm_fast.off = 0; irq_restore(o);
        uint32_t hd = dc_vm_fast.hits - h1;
        /* cost per refill: flush + np reads, vector vs the C path (dc_vm_fast.off) */
        uint64_t tt[3];
        for (unsigned mode = 0; mode < 3; mode++) {      /* 0: flush only, 1: vector, 2: C path */
            o = irq_disable(); dc_vm_fast.off = mode == 2; irq_restore(o);
            uint64_t t0 = timer_ns_gettime64();
            for (unsigned r = 0; r < 500; r++) {
                o = irq_disable(); tlb_flush_dyn(); irq_restore(o);
                if (mode) for (uint32_t k = 0; k < np; k++) (void)rdw(VA + pg[k] * PGB + 32 * r);
            }
            tt[mode] = timer_ns_gettime64() - t0;
        }
        o = irq_disable(); dc_vm_fast.off = 0; irq_restore(o);
        uint32_t nv = np ? (uint32_t)((tt[1] - tt[0]) / (500u * np)) : 0, nc = np ? (uint32_t)((tt[2] - tt[0]) / (500u * np)) : 0;
        CHECK("vector_refill", vbr == (uint32_t)(uintptr_t)dc_vm_vbr && np >= 4 && okv && refs == np && hv == np && mv == np,
              "vbr %08lx pages %lu ok %lu ref %lu hits %lu misses %lu", (unsigned long)vbr, (unsigned long)np, (unsigned long)okv, (unsigned long)refs,
              (unsigned long)hv, (unsigned long)mv);
        CHECK("vector_dbit", hd == 2 && (dv[0] & 0x100u) && !(dv[0] & 4u) && (dv[1] & 4u) && dv[0] == dcp[0] && dv[1] == dcp[1],
              "hits %lu ptel clean %08lx / %08lx dirtied %08lx / %08lx", (unsigned long)hd, (unsigned long)dv[0], (unsigned long)dcp[0],
              (unsigned long)dv[1], (unsigned long)dcp[1]);
        printf("INFO vector: refill %lu ns, C path %lu ns (%lu pages x 500, flush %lu us)\n", (unsigned long)nv, (unsigned long)nc, (unsigned long)np,
               (unsigned long)(tt[0] / 1000u));
        CHECK("vector_faster", nv < nc, "vector %lu ns C %lu ns", (unsigned long)nv, (unsigned long)nc);
    }
    {   /* pool starved, stores refused (DRAGOON 0x57 b55: "re-read of a dropped file page failed", frames free 0, 511 KiB of
         * retained copies in the store): a demand frame comes from the store's caches (zr_squeeze), a re-read waits for its
         * frames instead of failing */
        const uint32_t VA2 = 0x12000000u;
        int sid = dc_vm_add_anon(VA2, 8 * PGB), o;
        static uint32_t sx[3][16384];                    /* 112 random words of every 256: 28 KiB, compresses to ~29 KiB */
        for (uint32_t q = 0; sid >= 0 && q < 8; q++) reg[sid].spx[q] = 255;   /* full pages */
        int st = 1, sr[3] = { 9, 9, 9 };                 /* stored, read back -> retained copies */
        for (unsigned k = 0; sid >= 0 && k < 3; k++) {
            for (uint32_t w = 0; w < 16384; w++) { sx[k][w] = (w & 255u) < 112u ? xr() : 0; wrw(VA2 + k * PGB + 4 * w, sx[k][w]); }
            o = irq_disable();
            sr[k] = reg[sid].apt[k] ? zr_store(fidx(reg[sid].apt[k]), 1) : 8;
            tlb_flush_dyn();
            irq_restore(o);
            st &= sr[k] == 1;
        }
        int okx = 1;
        for (unsigned k = 0; sid >= 0 && k < 3; k++) for (uint32_t w = 0; w < 16384; w += 509) okx &= rdw(VA2 + k * PGB + 4 * w) == sx[k][w];
        uint32_t kept = zs.kcur, kkb = zs.kbytes >> 10;     /* reading one page back may evict another (its copy stays as its store) */
        if (sid >= 0 && (!st || !kept))
            printf("INFO squeeze setup: store rc %d %d %d, after read apt %lx %lx %lx czh %u %u %u, kept %lu KiB\n", sr[0], sr[1], sr[2],
                   (unsigned long)reg[sid].apt[0], (unsigned long)reg[sid].apt[1], (unsigned long)reg[sid].apt[2], reg[sid].czh[0], reg[sid].czh[1],
                   reg[sid].czh[2], (unsigned long)(zs.kbytes >> 10));
        o = irq_disable();
        sv_starve(-1, -1);
        uint32_t sq0 = zs.squeeze, sd0 = zs.squeezed, zf0 = dc_zr_frames(), got = anon_frame();
        int gone = !zs.kcur && !zs.kbytes;
        if (got) afree[nafree++] = got | 0x80000000u;
        sv_end();
        irq_restore(o);
        for (unsigned k = 0; sid >= 0 && k < 3; k++) for (uint32_t w = 0; w < 16384; w++) okx &= rdw(VA2 + k * PGB + 4 * w) == sx[k][w];
        CHECK("squeeze_kept", sid >= 0 && st && kept && got && zs.squeeze == sq0 + 1 && zs.squeezed == sd0 + 1 && gone && okx,
              "sid %d stored %d kept %lu (%lu KiB) frame %08lx squeeze %lu found %lu gone %d zframes %lu -> %lu ok %d", sid, st, (unsigned long)kept,
              (unsigned long)kkb, (unsigned long)got,
              (unsigned long)(zs.squeeze - sq0), (unsigned long)(zs.squeezed - sd0), gone, (unsigned long)zf0, (unsigned long)dc_zr_frames(), okx);

        /* a dropped file page re-read with the pool starved: two CLEAN file pages are all the clock can take (their pages
         * are incompressible: stores refused), the third frame comes 150 ms later (a helper thread) */
        unsigned fp[3], nf = 0;
        for (unsigned q = 1; q < FPG && nf < 3; q += 2) if (reg[id].fsa[q] == 7) fp[nf++] = q;
        int okf = nf == 3;
        if (okf) {
            o = irq_disable();
            uint32_t x0 = anon_frame();                  /* the frame the helper hands back, taken before fp[1], fp[2] are resident */
            irq_restore(o);
            okf &= verify(fp[1]) && verify(fp[2]);       /* resident, CLEAN */
            o = irq_disable();
            if (reg[id].apt[fp[0]]) fdrop(fidx(reg[id].apt[fp[0]]), 0);
            tlb_flush_dyn();
            okf &= fdropped(&reg[id], fp[0]) && reg[id].apt[fp[1]] && reg[id].apt[fp[2]];
            pf_left = 0;
            sv_starve(reg[id].apt[fp[1]] ? (int)fidx(reg[id].apt[fp[1]]) : -1, reg[id].apt[fp[2]] ? (int)fidx(reg[id].apt[fp[2]]) : -1);
            if (x0 && sv_nh < POOLF) sv_hold[sv_nh++] = x0;   /* released first */
            uint32_t rr0 = fs.rereads, rf0 = fs.rr_fail, w0 = fs.rr_wait, q0 = zs.squeeze, nh0 = sv_nh, am0 = ad.made + ad.nofit;
            kthread_t *ht = thd_create(0, sv_release, NULL);
            irq_restore(o);
            int okp = verify(fp[0]);                     /* the fault: file_refill */
            uint32_t rr = fs.rereads - rr0, rf = fs.rr_fail - rf0, wt = fs.rr_wait - w0, sq = zs.squeeze - q0;
            if (ht) thd_join(ht, NULL);
            o = irq_disable(); sv_end(); irq_restore(o);
            okp &= verify(fp[1]) && verify(fp[2]);
            CHECK("starve_refill", okp && rr >= 1 && !rf && sq >= 1 && wt >= 5 && wt < 100, "contents %d rereads %lu failed %lu waits %lu squeezes %lu", okp,
                  (unsigned long)rr, (unsigned long)rf, (unsigned long)wt, (unsigned long)sq);
            printf("INFO starve: re-read waited %lu x 10 ms, squeezes %lu (found %lu in all) | held %lu, helper released %lu after %lu ms, ADs %lu\n",
                   (unsigned long)wt, (unsigned long)sq, (unsigned long)zs.squeezed, (unsigned long)nh0, (unsigned long)sv_rel_n, (unsigned long)sv_rel_ms,
                   (unsigned long)(ad.made + ad.nofit - am0));
        } else CHECK("starve_refill", 0, "file pages with a record %u", nf);
    }
    {   /* hot entry: a re-read page makes its entry hot; the entry's other CLEAN pages are compressed at their eviction (record
         * forgotten), not dropped; another entry's pages are still dropped */
        const uint32_t VA5 = 0x16000000u;
        int hid = dc_vm_add_anon(VA5, 4 * PGB), o;
        file2 = memalign(32, 4 * PGB);
        int okh = hid >= 0 && file2 && !fhot_has(8) && !fhot_has(9);
        for (uint32_t q = 0; okh && q < 4; q++) reg[hid].spx[q] = 255;
        for (uint32_t w = 0; okh && w < 4 * 16384; w++) { file2[w] = (w & 63u) < 6u ? xr() : 0; wrw(VA5 + 4 * w, file2[w]); }
        #define HVERIFY(k) ({ int ok_ = 1; for (uint32_t w_ = 0; w_ < 16384 && ok_; w_++) ok_ = rdw(VA5 + (k) * PGB + 4 * w_) == file2[(k) * 16384 + w_]; ok_; })
        if (okh) { (void)rdw(VA5); dc_vm_note_file(VA5, PGB, 8, 0, 0); }   /* page 0 first: entry 8 */
        okh &= okh && reg[hid].fsa[0] == 8;
        o = irq_disable();
        if (okh && reg[hid].apt[0]) fdrop(fidx(reg[hid].apt[0]), 0);
        tlb_flush_dyn();
        irq_restore(o);
        uint32_t rr0 = fs.rereads, a0 = fh.add, k0 = fh.kept;
        okh &= fdropped(&reg[hid], 0) && HVERIFY(0);    /* the re-read: entry 8 hot */
        CHECK("hot_entry_add", okh && fs.rereads == rr0 + 1 && fh.add == a0 + 1 && fhot_has(8) && !fhot_has(9), "ok %d rereads %lu add %lu",
              okh, (unsigned long)(fs.rereads - rr0), (unsigned long)(fh.add - a0));
        /* then pages 1 (entry 8, never re-read) and 2 (entry 9) get their records: resident at the note */
        if (okh) { (void)rdw(VA5 + PGB); (void)rdw(VA5 + 2 * PGB); dc_vm_note_file(VA5 + PGB, PGB, 8, 0, PGB); dc_vm_note_file(VA5 + 2 * PGB, PGB, 9, 0, 2 * PGB); }
        okh &= okh && reg[hid].fsa[1] == 8 && reg[hid].fsa[2] == 9 && HVERIFY(1) && HVERIFY(2);
        if (!okh) printf("INFO hot entry setup: fsa %lu %lu %lu apt %lx %lx %lx\n", (unsigned long)reg[hid].fsa[0], (unsigned long)reg[hid].fsa[1],
                         (unsigned long)reg[hid].fsa[2], (unsigned long)reg[hid].apt[0], (unsigned long)reg[hid].apt[1], (unsigned long)reg[hid].apt[2]);
        uint32_t d0 = fs.drops, zr0 = zs.refused, lzl = 0;
        { uint8_t *lb = malloc(DC_ZR_MAXLEN); if (lb) { lzl = dc_lz_compress((const uint8_t *)(file2 + 16384), lb, DC_ZR_MAXLEN - ZT_AB); free(lb); } }
        for (unsigned r = 0; okh && r < 400 && (reg[hid].apt[1] || reg[hid].apt[2]); r++) { (void)rdw(VA5 + 100); pressure(1); }   /* page 0 stays in use */
        printf("INFO hot entry: page 1 compresses to %lu B, stores refused meanwhile %lu, drops %lu\n", (unsigned long)lzl,
               (unsigned long)(zs.refused - zr0), (unsigned long)(fs.drops - d0));
        CHECK("hot_entry_kept", okh && !reg[hid].apt[1] && !reg[hid].fsa[1] && reg[hid].czh[1] && fh.kept > k0,
              "apt1 %lx fsa1 %lu czh1 %u kept %lu", (unsigned long)reg[hid].apt[1], (unsigned long)reg[hid].fsa[1], reg[hid].czh[1], (unsigned long)(fh.kept - k0));
        CHECK("hot_entry_other_dropped", okh && fdropped(&reg[hid], 2) && reg[hid].fsa[2] == 9 && fs.drops > d0, "apt2 %lx fsa2 %lu drops %lu",
              (unsigned long)reg[hid].apt[2], (unsigned long)reg[hid].fsa[2], (unsigned long)(fs.drops - d0));
        uint32_t rr1 = fs.rereads;
        okh &= HVERIFY(1) && HVERIFY(2) && HVERIFY(3) && HVERIFY(0);
        CHECK("hot_entry_contents", okh && fs.rereads >= rr1 + 1 && fs.rr_bad == 0 && fhot_has(9), "rereads %lu rr_bad %lu",
              (unsigned long)(fs.rereads - rr1), (unsigned long)fs.rr_bad);
        if (hid >= 0) dc_vm_anon_release(VA5, 4 * PGB);
    }
    {   /* stress with a model (ng67b, b67: a TEMP_SMALL pool item read back as zero, its pool trailer intact = the page's
         * content from before the object was written): 52-byte objects in 64-byte slots of 14 pages, written at random
         * with versions, over a 10-frame pool (stores, restores, kept copies, patches, SP parts, the evictor in the sleeps),
         * peeked and read back against the model all along; at the end every slot of every page */
        const uint32_t VA5 = 0x15000000u, NS = 14, ITER = 9000;
        static uint8_t ver[14][1024];
        int sid = dc_vm_add_anon(VA5, NS * PGB), oks = sid >= 0;
        uint32_t bad_p = 0, bad_s = 0, bad_w = 0, bad_g = 0, bad_e = 0, bad_it = 0, npk = 0, npm = 0;
        #define SV(p_, s_, v_, w_) ((v_) ? (((p_) << 24) ^ ((s_) << 12) ^ ((uint32_t)(v_) << 4) ^ (w_)) * 0x9E3779B1u | 1u : 0u)
        #define SCHK(p_, s_, it_) do { for (uint32_t w_ = 0; w_ < 16 && oks; w_++) { uint32_t g_ = rdw(VA5 + (p_) * PGB + (s_) * 64u + 4 * w_), \
            e_ = w_ < 13 ? SV(p_, s_, ver[p_][s_], w_) : 0; if (g_ != e_) { oks = 0; bad_p = p_; bad_s = s_; bad_w = w_; bad_g = g_; bad_e = e_; bad_it = it_; } } } while (0)
        uint32_t st0 = zs.stored, rs0 = zs.restored, sp0 = sps.pr, pt0 = kchg[1] + kchg[2] + kchg[3], ev0 = bg.ev;
        for (uint32_t it = 0; it < ITER && oks; it++) {
            uint32_t p = (xr() & 3) ? xr() % 5u : xr() % NS, s = (xr() % 96u) * 10u + p % 10u, v = ver[p][s] == 255 ? 1u : ver[p][s] + 1u;
            ver[p][s] = (uint8_t)v;
            for (uint32_t w = 0; w < 13; w++) wrw(VA5 + p * PGB + s * 64u + 4 * w, SV(p, s, v, w));
            if ((it & 7) == 0) { uint32_t q = xr() % NS, c = (xr() % 96u) * 10u + q % 10u; SCHK(q, c, it); }
            if ((it & 15) == 3) {                        /* peek: resident, snapshot or SP slot; a miss reads nothing */
                uint32_t q = xr() % NS, c = (xr() % 96u) * 10u + q % 10u, pk[13];
                int rc = dc_vm_peek(VA5 + q * PGB + c * 64u, pk, 52);
                npk++; if (rc) npm++;
                for (uint32_t w = 0; !rc && w < 13 && oks; w++) if (pk[w] != SV(q, c, ver[q][c], w)) { oks = 0; bad_p = q; bad_s = c; bad_w = 100 + w; bad_g = pk[w]; bad_e = SV(q, c, ver[q][c], w); bad_it = it; }
            }
            if ((it & 511) == 511) { thd_sleep(15); pressure(1); }   /* the evictor runs (IRQs on), other pages move */
        }
        for (uint32_t p = 0; p < NS && oks; p++) for (uint32_t s = 0; s < 1024 && oks; s++) SCHK(p, s, ITER);
        printf("INFO stress: stores %lu restores %lu SP part restores %lu patched re-evictions %lu evictor %lu | peeks %lu (miss %lu)\n",
               (unsigned long)(zs.stored - st0), (unsigned long)(zs.restored - rs0), (unsigned long)(sps.pr - sp0),
               (unsigned long)(kchg[1] + kchg[2] + kchg[3] - pt0), (unsigned long)(bg.ev - ev0), (unsigned long)npk, (unsigned long)npm);
        CHECK("stress_contents", oks, "page %lu slot %lu word %lu: %08lx, model %08lx (version %u) at write %lu | page apt %lx czh %u spi %u rti %u",
              (unsigned long)bad_p, (unsigned long)bad_s, (unsigned long)bad_w, (unsigned long)bad_g, (unsigned long)bad_e, ver[bad_p][bad_s], (unsigned long)bad_it,
              sid >= 0 ? (unsigned long)reg[sid].apt[bad_p] : 0ul, sid >= 0 ? reg[sid].czh[bad_p] : 0u, sid >= 0 && reg[sid].spi ? reg[sid].spi[bad_p] : 0u,
              sid >= 0 && reg[sid].rti ? reg[sid].rti[bad_p] : 0u);
        {   /* kept copies age (kept_trim): copies kept KEEP_AGE+ stores ago go, oldest first, fresher ones stay; the pages'
             * contents and later stores are unaffected */
            static uint8_t aged[256];
            unsigned nk = 0, na = 0, gone = 0, kept = 0;
            const uint32_t VA6 = 0x16000000u, NK = 4;        /* 4 full pages (no SP), stored and restored whole: kept copies */
            int kid = dc_vm_add_anon(VA6, NK * PGB), o;
            #define KV(q_, w_) (((w_) & 15u) ? 0u : (q_) * 100000u + (w_) + 1u)
            for (uint32_t q = 0; kid >= 0 && q < NK; q++) { reg[kid].spx[q] = 255; for (uint32_t w = 0; w < 16384; w += 16) wrw(VA6 + q * PGB + 4 * w, KV(q, w)); }
            o = irq_disable();
            for (uint32_t q = 0; kid >= 0 && q < NK; q++) if (reg[kid].apt[q]) { unsigned i = fidx(reg[kid].apt[q]); fpin[i] = 0; zr_store(i, 1); }
            tlb_flush_dyn();
            irq_restore(o);
            for (uint32_t q = 0; kid >= 0 && q < NK; q++) (void)rdw(VA6 + q * PGB + 64);   /* restored whole: copies kept */
            o = irq_disable();
            for (unsigned i = 0; i < zn && i < 256; i++) {
                aged[i] = 0;
                uint32_t own = fown[i];
                if (own == NOWN || reg[own >> 16].kind != K_ANON || reg[own >> 16].ashift != 16 || !reg[own >> 16].czh) continue;
                if (!reg[own >> 16].czh[own & 0xFFFFu] || !reg[own >> 16].apt[own & 0xFFFFu]) continue;
                if (nk++ & 1) fkt[i] = (uint16_t)zs.stored; else { fkt[i] = (uint16_t)(zs.stored - KEEP_AGE - 5u - i); aged[i] = 1; na++; }
            }
            uint32_t k0 = kage, kb0 = zs.kbytes;
            kept_trim(KEEP_MAX);                         /* more than the budget: every aged copy goes */
            uint32_t sum = 0;
            for (unsigned i = 0; i < zn && i < 256; i++) {
                uint32_t own = fown[i];
                if (own == NOWN || reg[own >> 16].kind != K_ANON || reg[own >> 16].ashift != 16 || !reg[own >> 16].czh) continue;
                uint16_t h = reg[own >> 16].apt[own & 0xFFFFu] ? reg[own >> 16].czh[own & 0xFFFFu] : 0;
                if (aged[i]) gone += !h; else if (h) { kept++; sum += zr_len(h); }
            }
            irq_restore(o);
            printf("INFO kept age: %u copies (%lu KiB), %u aged -> %u dropped, %u fresh kept (%lu KiB)\n", nk, (unsigned long)(kb0 >> 10), na, gone,
                   kept, (unsigned long)(zs.kbytes >> 10));
            CHECK("kept_age", na && gone == na && kage - k0 == na && kept == nk - na && zs.kbytes == sum, "copies %u aged %u dropped %u (%lu) fresh %u kbytes %lu sum %lu",
                  nk, na, gone, (unsigned long)(kage - k0), kept, (unsigned long)zs.kbytes, (unsigned long)sum);
            int okk = kid >= 0;                          /* contents, then a store (full compress for the copyless) and a restore */
            for (uint32_t q = 0; okk && q < NK; q++) for (uint32_t w = 0; w < 16384 && okk; w++) okk &= rdw(VA6 + q * PGB + 4 * w) == KV(q, w);
            o = irq_disable();
            for (uint32_t q = 0; okk && q < NK; q++) if (reg[kid].apt[q]) { unsigned i = fidx(reg[kid].apt[q]); fpin[i] = 0; okk &= zr_store(i, 1) > 0; }
            tlb_flush_dyn();
            irq_restore(o);
            for (uint32_t q = 0; okk && q < NK; q++) for (uint32_t w = 0; w < 16384 && okk; w++) okk &= rdw(VA6 + q * PGB + 4 * w) == KV(q, w);
            CHECK("kept_age_contents", okk, "kid %d", kid);
            if (kid >= 0) dc_vm_anon_release(VA6, NK * PGB);
            #undef KV
            for (uint32_t it = 0; it < 3000 && oks; it++) {   /* more stores and restores after the drops */
                uint32_t p = (xr() & 3) ? xr() % 5u : xr() % NS, s = (xr() % 96u) * 10u + p % 10u, v = ver[p][s] == 255 ? 1u : ver[p][s] + 1u;
                ver[p][s] = (uint8_t)v;
                for (uint32_t w = 0; w < 13; w++) wrw(VA5 + p * PGB + s * 64u + 4 * w, SV(p, s, v, w));
                if ((it & 511) == 511) { thd_sleep(15); pressure(1); }
            }
            for (uint32_t p = 0; p < NS && oks; p++) for (uint32_t s = 0; s < 1024 && oks; s++) SCHK(p, s, ITER + 1);
            CHECK("stress_after_age", oks, "page %lu slot %lu word %lu: %08lx, model %08lx", (unsigned long)bad_p, (unsigned long)bad_s, (unsigned long)bad_w,
                  (unsigned long)bad_g, (unsigned long)bad_e);
        }
        {   /* page history (pev_add, printed by fatal_r): page 0 saw stores / restores, the release is recorded */
            int nst = 0, nrs = 0, nrel = 0;
            char hs[64]; unsigned hn = 0;
            const uint16_t *h = sid >= 0 && reg[sid].pev ? reg[sid].pev : NULL;
            for (unsigned j = 0; h && j < PEV_N - 1u; j++) {
                unsigned ev = h[(h[PEV_N - 1] + j) % (PEV_N - 1u)] >> 11;
                nst += ev == PE_STORE || ev == PE_CLEAN || ev == PE_PATCH || ev == PE_SPWB || ev == PE_SPWB8 || ev == PE_SPFREE || ev == PE_SPFREE8 || ev == PE_BGCOMMIT;
                nrs += ev == PE_RESTORE || ev == PE_SPPART || ev == PE_SPPART8 || ev == PE_SPFLAT;
                if (ev && hn < sizeof hs - 1) hs[hn++] = pe_c[ev];
            }
            hs[hn] = 0;
            if (sid >= 0) dc_vm_anon_release(VA5, NS * PGB);
            for (unsigned j = 0; h && j < PEV_N - 1u; j++) nrel += (h[(h[PEV_N - 1] + PEV_N - 2u) % (PEV_N - 1u)] >> 11) == PE_RELEASE;
            printf("INFO stress page 0 history: %s\n", hs);
            CHECK("page_history", h && nst && nrs && nrel, "stores %d restores %d release %d (%s)", nst, nrs, nrel, hs);
        }
        #undef SV
        #undef SCHK
    }
    {   /* a cyclic working set larger than the pool (DR b55: half the restores within 16 stores of the page's eviction, hot
         * pages restored 7 times per 2 s by the same code): with a plain clock every touch of the cycle misses; the protected
         * set keeps part of the cycle resident (docs/MEMORY_FIT.md 19.19) */
        const uint32_t VA3 = 0x13000000u, NC = 10, NCYC = 30, MEAS = 20;
        int cid = dc_vm_add_anon(VA3, NC * PGB), okc = cid >= 0;
        for (uint32_t q = 0; okc && q < NC; q++) reg[cid].spx[q] = 255;   /* full pages */
        for (uint32_t q = 0; okc && q < NC; q++) for (uint32_t j = 0; j < 4; j++) wrw(VA3 + q * PGB + j * 4096u + 32u, q * 16u + j + 1u);
        uint32_t r0 = 0;
        for (uint32_t c = 0; okc && c < NCYC; c++) {
            if (c == NCYC - MEAS) r0 = zs.restored;
            for (uint32_t q = 0; q < NC; q++) okc &= rdw(VA3 + q * PGB + 32u) == q * 16u + 1u;
        }
        uint32_t per10 = (zs.restored - r0) * 10u / MEAS;
        for (uint32_t q = 0; okc && q < NC; q++) for (uint32_t j = 0; j < 4; j++) okc &= rdw(VA3 + q * PGB + j * 4096u + 32u) == q * 16u + j + 1u;
#ifdef PROT_COLD
        printf("INFO cycle: %lu pages, %lu.%lu restores per cycle | protected %lu, admitted %lu swapped %lu rejected %lu cold %lu\n", (unsigned long)NC,
               (unsigned long)(per10 / 10u), (unsigned long)(per10 % 10u), (unsigned long)prs.np, (unsigned long)prs.adm, (unsigned long)prs.swap,
               (unsigned long)prs.rej, (unsigned long)prs.cold);
        CHECK("cycle_contents", okc, "-");                /* restores per cycle: tests/mem/prottest.c (a pool the size of the game's) */
#else
        printf("INFO cycle: %lu pages, %lu.%lu restores per cycle (plain clock)\n", (unsigned long)NC, (unsigned long)(per10 / 10u), (unsigned long)(per10 % 10u));
        CHECK("cycle_contents", okc, "-");
#endif
    }
#ifdef RAW_ONLY
raw:
#endif
    {   /* raw tier (docs/MEMORY_FIT.md 19.20): refused pages go to VRAM slots uncompressed, come back by copy (the slot is
         * free again: no copy is kept, a store after a read can skip the D=0 exception in flycast), a release frees the
         * slot, texture pressure moves them back into frames */
        const uint32_t VA4 = 0x14000000u, NR = 3;
        static uint32_t rx[3][16384];
        int rid = dc_vm_add_anon(VA4, 4 * PGB), o, okr = rid >= 0;
        for (uint32_t q = 0; okr && q < 4; q++) reg[rid].spx[q] = 255;
        pvr_init_defaults();
        for (unsigned k = 0; okr && k < NR; k++) for (uint32_t w = 0; w < 16384; w++) { rx[k][w] = xr(); wrw(VA4 + k * PGB + 4 * w, rx[k][w]); }
        #define RVERIFY(k) ({ int ok_ = 1; for (uint32_t w_ = 0; w_ < 16384 && ok_; w_++) if (rdw(VA4 + (k) * PGB + 4 * w_) != rx[k][w_]) { ok_ = 0; \
            printf("INFO raw page %u word %lu: %08lx != %08lx\n", (unsigned)(k), (unsigned long)w_, (unsigned long)rdw(VA4 + (k) * PGB + 4 * w_), (unsigned long)rx[k][w_]); } ok_; })
        int st[3] = { 9, 9, 9 };
        o = irq_disable();                               /* refused as the clock finds them: FR_NZ, unused since a pass */
        for (unsigned k = 0; okr && k < NR; k++) {
            unsigned i = reg[rid].apt[k] ? fidx(reg[rid].apt[k]) : 0;
            st[k] = reg[rid].apt[k] ? zr_store(i, 1) : 8;
            if (!st[k]) fref[i] = FR_NZ;
        }
        tlb_flush_dyn();
        unsigned nw, dm = rt_demand(&nw);
        irq_restore(o);
        CHECK("raw_refused", okr && !st[0] && !st[1] && !st[2] && dm >= NR && !nrt, "rid %d store rc %d %d %d demand %u slots %u", rid, st[0], st[1], st[2], dm, nrt);
        {   /* stage play, no free VRAM: a slot of the code cache, only while pages come back, and no more than there are pages for */
            dc_vm_vraw_grow(0);                          /* before the play: the pages that came back in the earlier parts do not count */
            c_play = 1; c_give = 8;
            const unsigned g0 = dc_vm_vraw_grow(0), n0 = nrt;
            zs.restored++;
            const unsigned g1 = dc_vm_vraw_grow(0), n1 = nrt;
            zs.restored++;
            const unsigned g2 = dc_vm_vraw_grow(0);
            CHECK("raw_code_slot", !g0 && !n0 && g1 >= NR && n1 == g1 && g1 <= RT_STEP && !g2 && c_give == 8 - (int)g1, "slots %u, then %u, then %u; left %d", g0, g1, g2, c_give);
            c_play = 0; c_give = 0;
            dc_vm_vraw_release(0xFFFFFFFFu); rt_rel_ms = 0;
        }
        unsigned add = dc_vm_vraw_grow((uint32_t)pvr_mem_available());
        CHECK("raw_grow", add >= NR && nrt == add && rta[0] && !(rta[0] & 31u), "added %u slots %u at %08lx (VRAM free %lu KiB)", add, nrt,
              (unsigned long)rta[0], (unsigned long)(pvr_mem_available() >> 10));
        uint32_t st0 = rts.st, rs0 = rts.rs;
        o = irq_disable();                               /* page 0 directly, pages 1 and 2 by the faults' clock */
        int s0 = reg[rid].apt[0] ? rt_store(fidx(reg[rid].apt[0])) : 0;
        tlb_flush_dyn();
        irq_restore(o);
        /* pressure rounds, slots added as a flip would (other refused pages of earlier tests lost their file records) */
        #define RPRESS(c) for (nr = 0; nr < 80 && (c); nr++) { pressure(1); dc_vm_vraw_grow((uint32_t)pvr_mem_available()); }
        /* pressure pages still stored in parts since the SP block take no frames (which ones is a matter of timing): whole again */
        for (uint32_t p = 16; p < NPG; p++) for (uint32_t k = 0; k < NSUBB; k++) (void)rdw(VA + p * PGB + (k << 12));
        unsigned nr;
        RPRESS(reg[rid].apt[1] || reg[rid].apt[2]);
        int out3 = s0 && !reg[rid].apt[0] && !reg[rid].apt[1] && !reg[rid].apt[2] && reg[rid].rti[0] && reg[rid].rti[1] && reg[rid].rti[2];
        CHECK("raw_store", out3 && rts.st - st0 >= NR, "store %d apt %lx %lx %lx rti %u %u %u stores %lu", s0, (unsigned long)reg[rid].apt[0],
              (unsigned long)reg[rid].apt[1], (unsigned long)reg[rid].apt[2], reg[rid].rti[0], reg[rid].rti[1], reg[rid].rti[2], (unsigned long)(rts.st - st0));
        uint8_t pk[64];
        int okp = dc_vm_peek(VA4 + 2 * PGB + 100 * 4, pk, 64) == 0 && !memcmp(pk, &rx[2][100], 64) && !reg[rid].apt[2];
        CHECK("raw_peek", okp, "apt2 %lx", (unsigned long)reg[rid].apt[2]);
        int okc = RVERIFY(0) && RVERIFY(1);
        CHECK("raw_restore", okc && rts.rs - rs0 >= 2 && !(reg[rid].apt[0] && reg[rid].rti[0]) && !(reg[rid].apt[1] && reg[rid].rti[1]),
              "restores %lu apt0 %lx rti0 %u held %lu", (unsigned long)(rts.rs - rs0), (unsigned long)reg[rid].apt[0], reg[rid].rti[0], (unsigned long)rts.held);
        wrw(VA4 + 1 * PGB + 4 * 33, rx[1][33] ^= 0x5A5A5A5Au);   /* page 1 stored to after a read (flycast: maybe no D=0 exception) */
        uint32_t st1 = rts.st, f1 = reg[rid].apt[1] ? fref[fidx(reg[rid].apt[1])] : 0x100u;
        RPRESS(reg[rid].apt[0] || reg[rid].apt[1]);
        o = irq_disable();                               /* (a printf may let the evictor run: the state is taken first) */
        uint32_t ra0 = reg[rid].apt[0], ra1 = reg[rid].apt[1], ri0 = reg[rid].rti[0], ri1 = reg[rid].rti[1], cp = rts.st - st1;
        uint32_t g0 = ra0 ? fref[fidx(ra0)] : 0x100u, g1 = ra1 ? fref[fidx(ra1)] : 0x100u, p1 = ra1 && fprot ? fprot[fidx(ra1)] : 9u;
        irq_restore(o);
        int okw = !ra0 && !ra1 && ri0 && ri1 && cp >= 1;
        CHECK("raw_rewrite", okw && RVERIFY(1), "apt %lx %lx rti %lu %lu copies %lu after %u rounds, fref %lx %lx (page 1 at the write %lx) prot1 %lu",
              (unsigned long)ra0, (unsigned long)ra1, (unsigned long)ri0, (unsigned long)ri1, (unsigned long)cp, nr, (unsigned long)g0, (unsigned long)g1,
              (unsigned long)f1, (unsigned long)p1);
        uint32_t pa = dc_vm_phys(VA4 + 0 * PGB + 64, NULL);   /* DMA translation of a page in the tier: restored */
        CHECK("raw_dma", pa != 0xFFFFFFFFu && reg[rid].apt[0] && !reg[rid].rti[0] && RVERIFY(0) && RVERIFY(1), "pa %lx apt0 %lx rti0 %u",
              (unsigned long)pa, (unsigned long)reg[rid].apt[0], reg[rid].rti[0]);
        fpin[fidx(reg[rid].apt[0])] = 0;
        RPRESS(reg[rid].apt[0] || reg[rid].apt[1] || reg[rid].apt[2]);
        uint32_t h0 = rts.held;
        dc_vm_anon_release(VA4 + 2 * PGB, PGB);          /* released while in the tier: the slot is free, the page reads as zero */
        uint32_t h1 = rts.held, ri2 = reg[rid].rti[2];
        CHECK("raw_release", !ri2 && h1 == h0 - 1 && rdw(VA4 + 2 * PGB + 400) == 0, "rti2 %lu held %lu -> %lu", (unsigned long)ri2,
              (unsigned long)h0, (unsigned long)h1);
        uint32_t m0 = rts.mig, got = dc_vm_vraw_release(0xFFFFFFFFu);   /* texture pressure: every slot back, pages into frames */
        CHECK("raw_vram_release", !nrt && got >= NR * DC_VM_FRAME && rts.mig > m0 && !reg[rid].rti[0] && !reg[rid].rti[1] && RVERIFY(0) && RVERIFY(1) && pverify(),
              "slots %u released %lu KiB moved %lu failed %lu", nrt, (unsigned long)(got >> 10), (unsigned long)(rts.mig - m0), (unsigned long)rts.migfail);
        CHECK("raw_calm", dc_vm_vraw_grow((uint32_t)pvr_mem_available()) == 0, "slots %u", nrt);
        printf("INFO raw: slots added %lu, held at most %lu, stores %lu (%lu us each), restores %lu + moved %lu (%lu us each)\n",
               (unsigned long)rts.grown, (unsigned long)rts.hw, (unsigned long)rts.st, (unsigned long)(rts.st ? rts.sns / rts.st / 1000u : 0), (unsigned long)rts.rs,
               (unsigned long)rts.mig, (unsigned long)(rts.rs + rts.mig ? rts.rns / (rts.rs + rts.mig) / 1000u : 0));
    }
#ifdef PLAY_ONLY
play:;
#endif
    {   /* stage play, no raw slot: pages queued for an AD never read the disc and never hold the pool. 6 file pages stored to all
         * over + 8 refused pages without a file on 9 frames; adq / adh / rt_hold in every state */
        const uint32_t VA11 = 0x1C000000u, NF = FPG, NR = 8, NQ = NF + NR;
        static uint32_t seed8[14];
        int qid = dc_vm_add_anon(VA11, NQ * PGB), o, okq = qid >= 0;
        dc_vm_anon_release(VA, NPG * PGB); dc_vm_anon_release(0x14000000u, 4 * PGB);   /* the raw section's refused pages too */
        dc_vm_set_refill(refill);
        #define QW(q_, w_) ((((w_) + 1u) * 2654435761u ^ seed8[q_]) * 0x9E3779B1u ^ ((w_) << 7))
        #define QF(q_, w_) (((uint32_t *)file)[(q_) * 16384 + (w_)] + ((w_) % 512u == 5u ? 0x00100000u : 0u))   /* a fixup in every 2 KiB */
        #define QV(q_, w_) ((q_) < NF ? QF(q_, w_) : QW(q_, w_))
        #define QCHECK(q_) ({ int ok_ = 1; for (uint32_t w_ = 0; w_ < 16384 && ok_; w_++) if (rdw(VA11 + (q_) * PGB + 4 * w_) != QV(q_, w_)) { ok_ = 0; \
            printf("INFO play page %lu word %lu: %08lx, not %08lx\n", (unsigned long)(q_), (unsigned long)w_, (unsigned long)rdw(VA11 + (q_) * PGB + 4 * w_), \
                   (unsigned long)QV(q_, w_)); } ok_; })
        #define QSLOT(q_) (reg[qid].fsi[q_] ? reg[qid].fsi[q_] - 1u : 0u)
        for (uint32_t q = 0; okq && q < NQ; q++) { reg[qid].spx[q] = 255; seed8[q] = xr(); }
        for (uint32_t q = 0; okq && q < NF; q++) for (uint32_t w = 0; w < 16384; w++) wrw(VA11 + q * PGB + 4 * w, ((uint32_t *)file)[q * 16384 + w]);
        for (uint32_t q = 0; q < NF; q++) printf("INFO play written %lu: %08lx, not %08lx apt %lx rti %u czh %u\n", (unsigned long)q, (unsigned long)rdw(VA11 + q * PGB),
                                                 (unsigned long)((uint32_t *)file)[q * 16384], (unsigned long)reg[qid].apt[q], reg[qid].rti[q], reg[qid].czh[q]);
        dc_vm_note_file(VA11, NF * PGB, 7, 0, 0);
        for (uint32_t q = 0; okq && q < NF; q++) for (uint32_t w = 5; w < 16384; w += 512) wrw(VA11 + q * PGB + 4 * w, QF(q, w));
        c_play = 1; c_held = 0; c_slots = 64;
        uint32_t nf0 = nrefill, tk0 = rts.taken, md0 = ad.made, nr0 = nrt;
        for (uint32_t q = NF; okq && q < NQ; q++) for (uint32_t w = 0; w < 16384; w++) wrw(VA11 + q * PGB + 4 * w, QW(q, w));
        int okv = 1;
        for (unsigned r = 0; r < 3; r++) for (uint32_t q = 0; q < NQ; q++) okv &= QCHECK(q);
        unsigned nres = 0, nraw = 0, nrec = 0;
        o = irq_disable();
        for (uint32_t q = 0; okq && q < NQ; q++) { nres += reg[qid].apt[q] != 0; nraw += reg[qid].rti[q] != 0; nrec += reg[qid].fsa[q] != 0; }
        irq_restore(o);
        CHECK("play_no_stuck", okv && !nr0 && rts.taken > tk0 && nrefill == nf0 && ad.made == md0 && nres + nraw == NQ, "ok %d slots %u taken %lu refills %u made %lu resident %u raw %u",
              okv, nrt, (unsigned long)(rts.taken - tk0), (unsigned)(nrefill - nf0), (unsigned long)(ad.made - md0), nres, nraw);
        printf("INFO play: %u resident, %u raw, %u with a file record, slots taken %lu, squeezes %lu\n", nres, nraw, nrec, (unsigned long)(rts.taken - tk0), (unsigned long)zs.squeeze);
        /* rt_last on a queued page with an AD and on one inside a slot release */
        dc_vm_anon_release(VA11, NQ * PGB);
        for (uint32_t w = 0; w < 16384; w++) wrw(VA11 + 4 * w, ((uint32_t *)file)[w]);
        dc_vm_note_file(VA11, PGB, 7, 0, 0);
        for (uint32_t w = 5; w < 16384; w += 512) wrw(VA11 + 4 * w, QF(0, w));
        o = irq_disable();
        for (unsigned q = 0; q < RT_MAX; q++) if (rta[q] && rto[q] == NOWN) { void *p_ = rt_take(q); pvr_mem_free(p_); }   /* no raw slot */
        c_slots = 0;
        unsigned i0 = fidx(reg[qid].apt[0]), sl = QSLOT(0);
        int d1 = fdrop(i0, 1), q1 = adq[sl], h1 = adh[sl] != 0;   /* too many changes: queued */
        fref[i0] = FR_NZ; fseen[i0] = (uint16_t)(use64() - FCOLD64);
        tlb_flush_dyn();
        irq_restore(o);
        uint32_t rf1 = nrefill; md0 = ad.made;
        for (int k = 0; k < 3; k++) ad_pass();
        int noad = !adh[sl] && adq[sl] == 1 && nrefill == rf1 && ad.made == md0;   /* bytes not in VRAM: no AD, no disc */
        c_held = 1; c_in = -2;
        for (int k = 0; k < 3 && !adh[sl]; k++) ad_pass();
        CHECK("play_ad_vram", d1 == 0 && q1 == 1 && !h1 && noad && adh[sl] && c_gets && c_in == 0 && nrefill == rf1, "drop %d adq %d adh %d noad %d adh %u gets %u in %d refills %u raced %lu free %lu", d1, q1, h1,
              noad, adh[sl], c_gets, c_in, (unsigned)(nrefill - rf1), (unsigned long)ad.raced, (unsigned long)frames_free());
        o = irq_disable();
        i0 = fidx(reg[qid].apt[0]);
        c_held = 0;
        int d2 = fdrop(i0, 1), q2 = adq[sl], h2 = adh[sl] != 0;    /* the base left VRAM: not dropped, the AD stays */
        irq_restore(o);
        CHECK("play_ad_base_gone", !d2 && q2 == 1 && h2 && reg[qid].apt[0], "drop %d adq %d adh %d", d2, q2, h2);
        {   /* no raw slot to be had and pages going round: a page out of use leaves as its AD alone, its return reads the disc */
#define OLD0() (i0 = fidx(reg[qid].apt[0]), fref[i0] = FR_NZ, fseen[i0] = (uint16_t)(use64() - FCOLD64), play64 = (uint16_t)(use64() - FCOLD64), tlb_flush_dyn())
#define DRY(on) (dry = (on), dry64 = use64())
            a_on = 1; a_slots = 0;
            o = irq_disable(); OLD0(); DRY(1); play64 = use64();
            int g0 = fdrop(i0, 1);                       /* the play has just begun: stays */
            OLD0(); DRY(0);
            g0 |= fdrop(i0, 1) || !adh[sl];              /* the code cache may still give a slot: stays */
            OLD0(); DRY(1);
            const uint32_t rf2 = nrefill;
            int g3 = fdrop(i0, 1) && !reg[qid].apt[0] && (sdm[sl] & SDM_AD);
            irq_restore(o);
            const int g4 = QCHECK(0) && nrefill == rf2 + 1 && adh[sl];
            CHECK("play_list_drop", !g0 && g3 && g4, "early %d drop %d back %d refills %u", g0, g3, g4, (unsigned)(nrefill - rf2));
            o = irq_disable(); OLD0(); DRY(1);
            const int k0 = !fdrop(i0, 1) && adh[sl];     /* asked for again in this play: stays */
            a_on = 0; play_edge(); a_on = 1; play_edge();   /* a death and the next play: play_raw() was 1 all the time */
            const int k1 = !dry && !cold_use(i0);        /* its clock starts again */
            OLD0(); DRY(1);
            const int k2 = fdrop(i0, 1) && !reg[qid].apt[0];
            irq_restore(o);
            CHECK("play_list_used_again", k0 && k1 && k2 && QCHECK(0), "kept %d new play %d goes %d", k0, k1, k2);
            wrw(VA11 + 20, QF(0, 5) ^ 1u);               /* stored to since: the list is stale, the page stays */
            o = irq_disable(); OLD0(); DRY(1);
            const int g5 = !fdrop(i0, 1) && !adh[sl] && adq[sl] == 1 && reg[qid].apt[0];
            irq_restore(o);
            CHECK("play_list_stale", g5 && rdw(VA11 + 20) == (QF(0, 5) ^ 1u), "%d", g5);
            wrw(VA11 + 20, QF(0, 5));
            kthread_t *const rt0 = ra_thd;
            ra_thd = thd_current;
            int c0 = a_calls;
            a_xor = 1;                                   /* not the file's bytes: two tries, then never again */
            for (int k = 0; k < 6; k++) { o = irq_disable(); OLD0(); irq_restore(o); ad_ahead(); }
            const int nt = a_calls - c0;
            CHECK("play_list_gives_up", !adh[sl] && nt == 2, "adh %u reads %d", adh[sl], nt);
            a_xor = 0; adt[sl] = 0; c0 = a_calls;
            o = irq_disable(); OLD0(); irq_restore(o);
            c_due = 3; ad_ahead();                       /* the sweep for code pages asks between this reader's look and its mark */
            CHECK("play_list_code_first", !adh[sl] && a_calls == c0 && !c_due && !ra.on, "adh %u reads %d due %d", adh[sl], a_calls - c0, c_due);
            c_play = 0; ad_quiet = 0;
            o = irq_disable(); OLD0(); irq_restore(o); ad_ahead();
            CHECK("load_list_gives_way", !adh[sl] && !ad_load, "adh %u", adh[sl]);   /* the drive was asked for since the look */
            c_play = 1; ad_quiet = 3; c0 = a_calls;
            for (int k = 0; k < 3; k++) { o = irq_disable(); OLD0(); irq_restore(o); ad_ahead(); }
            thd_set_prio(thd_current, PRIO_DEFAULT); ra_thd = rt0;
            const int g6 = adh[sl] != 0;
            CHECK("play_list_made", g6 && a_calls == c0 + 1, "adh %d reads %d starved %lu cut %lu free %lu", g6, a_calls - c0, (unsigned long)ad.starved, (unsigned long)ad.cut, (unsigned long)frames_free());
            o = irq_disable(); a_on = 0; play_edge(); a_on = 1; play_edge(); OLD0(); DRY(1);
            const int g7 = fdrop(i0, 1);
            irq_restore(o);
            a_on = 0; ad_back();                         /* left through the goal: stays away */
            const int g7b = reg[qid].apt[0] == 0;
            c_restart = 1; ad_back(); c_restart = 0; ad_back();   /* a death */
            const int g8 = g7b && reg[qid].apt[0] != 0;
            CHECK("play_list_back", g7 && g8 && QCHECK(0) && adh[sl], "drop %d back %d", g7, g8);
            c_play = 0;
            o = irq_disable(); OLD0(); fseen[i0] = use64();
            const int g9 = fdrop(i0, 1);                 /* a load, the page just used: stays */
            irq_restore(o);
            c_play = 1; dry = 0;
            CHECK("load_list_stays", !g9 && adh[sl] && reg[qid].apt[0], "%d", g9);
        }
        c_held = 1;
        for (int k = 0; k < 3 && !adh[sl]; k++) ad_pass();
        o = irq_disable();
        i0 = fidx(reg[qid].apt[0]);
        for (unsigned i = 0; i < zn; i++) if (i != i0) fref[i] &= ~FR_NZ;   /* page 0 is the only refused one */
        c_slots = 1; rt_hold = 1;
        int e1 = rt_last(now_ms());                      /* inside a slot release: refused, nothing taken */
        rt_hold = 0;
        int e2 = c_slots == 1, e3 = adh[sl] != 0;
        int e4 = rt_last(now_ms());                      /* with an AD: record, queue and AD go, the page to VRAM */
        tlb_flush_dyn();
        int e5 = !c_slots && !adh[sl] && !adq[sl] && !reg[qid].fsa[0] && !reg[qid].fsi[0] && !reg[qid].apt[0] && reg[qid].rti[0];
        irq_restore(o);
        CHECK("play_last", !e1 && e2 && e3 && e4 && e5 && QCHECK(0), "hold %d slot kept %d ad %d last %d state %d", e1, e2, e3, e4, e5);
        CHECK("play_raw_release", dc_vm_vraw_release(0xFFFFFFFFu) && !nrt && !rts.held && QCHECK(0), "slots %u held %lu", nrt, (unsigned long)rts.held);
        /* a page back from VRAM (its copy there a spare one), then stored to: the copy is the only one again in every branch */
        #define FRESH(n_) do { dc_vm_anon_release(VA11, NQ * PGB); for (uint32_t w_ = 0; w_ < 16384; w_++) wrw(VA11 + 4 * w_, ((uint32_t *)file)[w_]); \
            dc_vm_note_file(VA11, PGB, 7, 0, 0); for (uint32_t w_ = 5; w_ < (n_) * 1024u; w_ += 512) wrw(VA11 + 4 * w_, QF(0, w_)); sl = QSLOT(0); } while (0)
        #define FCHECK(n_) ({ int ok_ = 1; for (uint32_t w_ = 0; w_ < 16384 && ok_; w_++) ok_ = rdw(VA11 + 4 * w_) == (w_ < (n_) * 1024u ? QF(0, w_) : ((uint32_t *)file)[w_]); ok_; })
        #define COLD0() do { i0 = fidx(reg[qid].apt[0]); fref[i0] = FR_NZ; fseen[i0] = (uint16_t)(use64() - FCOLD64); tlb_flush_dyn(); } while (0)
        {   /* two changed pages of a file one behind the other in a load: t1 is left alone between the reads; with the store full it is t1 that
             * goes there, and the list in t2 is copied whole */
            static uint32_t dd[16384]; static uint16_t hh[512]; unsigned nh = 0, made1 = 0, bad = 0;
            #define DCHK(s_) do { int zb_; const uint8_t *zp_ = dc_zr_data(adh[s_], zscratch, &zb_); if (!zp_ || zb_) { bad++; break; } dc_lz_decompress(zp_, zr_len(adh[s_]), (uint8_t *)dd); \
                for (uint32_t w_ = 0; w_ < 16384; w_++) if (dd[w_] != (w_ % 512u == 5u ? 0x00100000u : 0u)) { bad++; break; } } while (0)
            /* refused by the compressor, just used: a load makes lists of such pages too, and the evictor leaves them (a cold one goes at once and
             * its list becomes the page's copy, adh 0) */
            #define NZ1(q_) do { const unsigned i_ = fidx(reg[qid].apt[q_]); fref[i_] = FR_NZ; fseen[i_] = use64(); } while (0)
            kthread_t *const rt1 = ra_thd;
            c_held = 0; c_play = 0; ra_thd = thd_current;
            FRESH(16u);
            for (uint32_t w = 0; w < 16384; w++) wrw(VA11 + PGB + 4 * w, ((uint32_t *)file)[16384 + w]);
            dc_vm_note_file(VA11 + PGB, PGB, 7, 0, PGB);
            for (uint32_t w = 5; w < 16384; w += 512) wrw(VA11 + PGB + 4 * w, QF(1, w));
            const unsigned s0 = QSLOT(0), s1 = QSLOT(1);
            const uint32_t st0 = ad.starved;
            a_nlog = 0;
            const int bad0 = a_t1bad, r1 = reg[qid].fsi[0] && reg[qid].fsi[1] && s0 != s1;
            for (int full = 0; r1 && full < 2; full++) {
                for (int k = 0; k < 4 && !(adh[s0] && adh[s1]); k++) {
                    for (;;) {                           /* both in frames */
                        (void)rdw(VA11); (void)rdw(VA11 + PGB);
                        o = irq_disable();
                        if (reg[qid].apt[0] && reg[qid].apt[1]) break;
                        irq_restore(o);
                    }
                    if (!full && !nh) {                  /* room for both lists, or the first one ends the run (t1 to the store); a block in it keeps the frame there */
                        const uint32_t zf = anon_frame_raw();
                        if (zf) { dc_zr_addframe(zf); hh[nh++] = dc_zr_put((const uint8_t *)file, 2048); }
                    }
                    if (full && !made1) while (nh < 512 && dc_zr_fits(2048) && (hh[nh] = dc_zr_put((const uint8_t *)file, 2048))) nh++;
                    if (reg[qid].apt[0]) NZ1(0);
                    if (reg[qid].apt[1]) NZ1(1);
                    adt[s0] = adt[s1] = 0;
                    adv[s0] = fhash(reg[qid].apt[0] | 0x80000000u); adv[s1] = fhash(reg[qid].apt[1] | 0x80000000u);   /* as after an earlier look */
                    tlb_flush_dyn(); irq_restore(o);
                    ad_quiet = 3; ad_ahead();
                    o = irq_disable();
                    if (full && nh && adh[s0]) { DCHK(s0); while (nh) dc_zr_free(hh[--nh]); made1 = 1; for (uint32_t zf; (zf = dc_zr_reap()); ) afree[nafree++] = zf | 0x80000000u; anon_used_update(); }
                    irq_restore(o);
                }
                o = irq_disable();
                if (adh[s0] && adh[s1]) { DCHK(s0); DCHK(s1); } else bad += 100;
                while (nh) dc_zr_free(hh[--nh]);
                irq_restore(o);
                while (!full && (adh[s0] || adh[s1])) {  /* the second round makes them again; a list is freed only while its page is in a frame */
                    (void)rdw(VA11); (void)rdw(VA11 + PGB);
                    o = irq_disable();
                    if (reg[qid].apt[0] && reg[qid].apt[1]) { if (adh[s0]) ad_free(s0); if (adh[s1]) ad_free(s1); }
                    irq_restore(o);
                }
            }
            thd_set_prio(thd_current, PRIO_DEFAULT); ra_thd = rt1;
            int pair = 0;                                /* page 1 right behind page 0 in one run, or the case says nothing about t1 */
            for (int q = 1; q < a_nlog; q++) pair |= a_log[q] == 11 && a_log[q - 1] / 10 == 0;
            printf("INFO load_list_pair: reads (page, seek)"); for (int q = 0; q < a_nlog; q++) printf(" %d", a_log[q]); printf("\n");
            const int same = QCHECK(0) && QCHECK(1);
            CHECK("load_list_pair", r1 && pair && !bad && made1 && same && a_t1bad == bad0, "same %d pair %d slots %u %u bad %u store full %u t1 overwritten %d starved %lu", same, pair, s0, s1, bad, made1, a_t1bad - bad0, (unsigned long)(ad.starved - st0));
            c_held = 1; c_play = 1;
        }
        {   /* an AD made with interrupts on: a store meanwhile, or the page released, refuses it; else it is stored */
            c_held = 1; c_play = 0;
            FRESH(16u);
            o = irq_disable(); COLD0(); adq[sl] = 1; irq_restore(o);
            const uint32_t m0 = ad.made, r0 = ad.raced;
            am_va = VA11 + 4 * 9000; am_n = 0; am_irq = 0; am_on = 1; ad_mid = am_store;
            dc_vm_ahead_stop = 0; ad_pass();
            const int n1 = am_n >= 1 && ad.made == m0 && ad.raced > r0 && !adh[sl] && !am_irq;
            const int same = rdw(am_va) == (QF(0, 9000) ^ ((am_n & 1u) ? 0x00400000u : 0u));
            am_on = 0;
            if (am_n & 1u) wrw(am_va, QF(0, 9000));
            for (int k = 0; k < 6 && !adh[sl]; k++) { o = irq_disable(); COLD0(); adq[sl] = 1; irq_restore(o); ad_pass(); }
            ad_mid = NULL;
            CHECK("ad_race", n1 && same && ad.made == m0 + 1 && adh[sl] && adv[sl] == fhash((uint32_t)(uintptr_t)apool + (fidx(reg[qid].apt[0]) << 16)) && FCHECK(16u),
                  "calls %lu made %lu -> %lu raced %lu -> %lu adh %u irq %d same %d", (unsigned long)am_n, (unsigned long)m0, (unsigned long)ad.made, (unsigned long)r0, (unsigned long)ad.raced, adh[sl], am_irq, same);
            c_play = 1;
        }
        c_held = 1; c_in = -2;
        FRESH(0u);
        o = irq_disable(); int g1 = fdrop(fidx(reg[qid].apt[0]), 1); tlb_flush_dyn(); irq_restore(o);
        rf1 = nrefill;
        int g2 = FCHECK(0u) && c_in == 1;                /* back, from VRAM: a frame holds the bytes */
        for (uint32_t w = 5; w < 2048; w += 512) wrw(VA11 + 4 * w, QF(0, w));
        o = irq_disable(); fseen[fidx(reg[qid].apt[0])] = (uint16_t)(use64() - FCOLD64);   /* unused for long: a page in use says 2 */
        int g3 = fdrop(fidx(reg[qid].apt[0]), 1), g4 = c_in; tlb_flush_dyn(); irq_restore(o);
        int g5 = FCHECK(2u);
        CHECK("play_flag_small", g1 && g2 && g3 && g4 == 0 && g5 && nrefill == rf1, "clean drop %d back %d delta drop %d in %d ok %d refills %u", g1, g2, g3, g4, g5, (unsigned)(nrefill - rf1));
        /* few changes, the file's bytes not in VRAM: the page itself goes there and comes back with no disc read; changed again, the new
         * bytes; a damaged copy or none: from the disc, with the delta */
        for (int c = 0; c < 4; c++) {
            const uint32_t nb = c == 1 ? 3u : 2u, ow = fs.own;
            c_held = 0; o_on = 1; o_puts = 0;
            if (c != 1) FRESH(2u); else for (uint32_t w = 5; w < 3072; w += 512) wrw(VA11 + 4 * w, QF(0, w));
            o = irq_disable(); g1 = fdrop(fidx(reg[qid].apt[0]), 1); tlb_flush_dyn(); irq_restore(o);
            g2 = o_puts;
            if (c == 2) o_pg[9000] ^= 4u;
            if (c == 3) o_on = 0;
            rf1 = nrefill;
            g3 = 1;                                      /* FRESH writes one word in 512: the others are the file's */
            for (uint32_t w = 0; w < 16384 && g3; w++) g3 = rdw(VA11 + 4 * w) == (w < nb * 1024u && w % 512 == 5 ? QF(0, w) : ((uint32_t *)file)[w]);
            CHECK("play_own", g1 && g2 == 1 && g3 && nrefill - rf1 == (c >= 2) && fs.own - ow == (c < 2) && !reg[qid].czh[0],
                  "case %d: drop %d filed %d ok %d refills %u from VRAM %lu", c, g1, g2, g3, (unsigned)(nrefill - rf1), (unsigned long)(fs.own - ow));
        }
        o_on = 0; c_held = 1;
        FRESH(16u); c_in = 1;
        o = irq_disable(); g3 = fdrop(fidx(reg[qid].apt[0]), 1); g4 = c_in; g5 = adq[sl]; irq_restore(o);
        CHECK("play_flag_queue", !g3 && g4 == 0 && g5 == 1, "drop %d in %d adq %d", g3, g4, g5);
        FRESH(2u); c_in = 1;
        o = irq_disable(); COLD0(); for (int k = 0; k < 3 && !adh[sl]; k++) { adq[sl] = 1; irq_restore(o); ad_pass(); o = irq_disable(); }
        g1 = adh[sl] != 0; irq_restore(o);
        for (uint32_t w = 5; w < 16384; w += 512) wrw(VA11 + 4 * w, QF(0, w));
        for (int k = 0; k < 3; k++) { o = irq_disable(); if (adh[sl] && adv[sl] != fhash((uint32_t)(uintptr_t)apool + (fidx(reg[qid].apt[0]) << 16))) ad_free(sl); COLD0(); if (!adh[sl]) adq[sl] = 1; irq_restore(o); ad_pass(); }
        c_in = 1;                                        /* (as after a refill of another page with the same bytes) */
        o = irq_disable(); g2 = adh[sl] != 0; g3 = fdrop(fidx(reg[qid].apt[0]), 1); g4 = c_in; tlb_flush_dyn(); irq_restore(o);
        CHECK("play_flag_ad", g1 && g2 && g3 && g4 == 0 && FCHECK(16u), "ad %d %d drop %d in %d", g1, g2, g3, g4);
        /* the same flag from the first moment the store is known: a mode-0 visit (hash), and iwrite (the D=0 store exception, called
         * directly: flycast skips it after a read). Spare again when the record goes */
        #define BACK() do { FRESH(0u); o = irq_disable(); g1 = fdrop(fidx(reg[qid].apt[0]), 1); tlb_flush_dyn(); irq_restore(o); \
            g2 = FCHECK(0u) && c_in == 1 && reg[qid].pst[0] == PST_CLEAN; sl = QSLOT(0); } while (0)
        c_held = 1; BACK();
        o = irq_disable(); wrw(((uint32_t)(uintptr_t)apool + (fidx(reg[qid].apt[0]) << 16)) + 20, QF(0, 5u));   /* P1: no exception in any emulator */
        g3 = fdrop(fidx(reg[qid].apt[0]), 0); g4 = c_in; g5 = reg[qid].pst[0] == PST_DIRTIED && reg[qid].fsa[0]; tlb_flush_dyn(); irq_restore(o);
        CHECK("play_flag_mode0", g1 && g2 && !g3 && g4 == 0 && g5, "clean drop %d back %d drop %d in %d state %d", g1, g2, g3, g4, g5);
        BACK();
        o = irq_disable();
        { uint32_t tea = TEA; TEA = VA11 + 20; iwrite(EXC_INITIAL_PAGE_WRITE, NULL, NULL); TEA = tea; }
        g4 = c_in; g5 = reg[qid].pst[0] == PST_DIRTIED && reg[qid].fsa[0] && reg[qid].fsi[0]; irq_restore(o);
        CHECK("play_flag_iwrite", g1 && g2 && g4 == 0 && g5, "clean drop %d back %d in %d state %d", g1, g2, g4, g5);
        FRESH(16u);
        o = irq_disable(); g3 = fdrop(fidx(reg[qid].apt[0]), 1); g4 = c_in; g5 = adq[sl] == 1; fforget(&reg[qid], 0); g2 = c_in; irq_restore(o);
        CHECK("play_flag_forget", !g3 && g4 == 0 && g5 && g2 == 1 && !reg[qid].fsa[0], "drop %d in %d queued %d, forgotten: in %d", g3, g4, g5, g2);
        FRESH(16u);
        o = irq_disable(); g3 = fdrop(fidx(reg[qid].apt[0]), 1); g4 = c_in; irq_restore(o);
        dc_vm_note_file(VA11, PGB, 7, 0, 0); g2 = c_in;   /* read again over the old record */
        CHECK("play_flag_reread", !g3 && g4 == 0 && g2 == 1 && reg[qid].pst[0] == PST_CLEAN, "drop %d in %d, read again: in %d", g3, g4, g2);
        /* few changes, the file's bytes not in VRAM: dropped all the same (never held back), one disc read at the return */
        c_held = 0; FRESH(2u); rf1 = nrefill;
        o = irq_disable(); g1 = fdrop(fidx(reg[qid].apt[0]), 1); g2 = adq[sl]; tlb_flush_dyn(); irq_restore(o);
        CHECK("play_small_base_gone", g1 && !g2 && FCHECK(2u) && nrefill == rf1 + 1, "drop %d adq %d refills %u", g1, g2, (unsigned)(nrefill - rf1));
        /* play starts while the anon thread waits for the refill lock: no AD read from the disc */
        c_held = 0; FRESH(16u); ad_pass(); ad_pass();
        mutex_lock(&refill_mtx);
        c_play = 0;
        o = irq_disable(); g1 = fdrop(fidx(reg[qid].apt[0]), 1); g2 = adq[sl]; COLD0(); irq_restore(o);
        rf1 = nrefill;
        kthread_t *at = thd_create(0, ad_thread, NULL);
        thd_sleep(60);
        c_play = 1;
        mutex_unlock(&refill_mtx);
        thd_join(at, NULL);
        CHECK("play_ad_late", !g1 && g2 == 1 && nrefill == rf1 && !adh[sl], "drop %d adq %d refills %u adh %u", g1, g2, (unsigned)(nrefill - rf1), adh[sl]);
        /* rt_last takes the last raw slot index during dc_vm_vraw_grow's allocation */
        dc_vm_vraw_release(0xFFFFFFFFu);
        {
            static uint32_t so[RT_MAX];
            o = irq_disable();
            memcpy(so, rto, sizeof so);
            for (unsigned q = 0; q < RT_MAX - 1; q++) { rta[q] = 0xA5000000u; rto[q] = 0; }
            nrt = RT_MAX - 1; rt_rel_ms = 0; rtb.on = 0; c_top = top_last;
            uint32_t v0 = (uint32_t)pvr_mem_available();
            unsigned gn = dc_vm_vraw_grow(v0), n1 = nrt;
            c_top = NULL;
            uint32_t v1 = (uint32_t)pvr_mem_available();
            memset(rta, 0, sizeof rta); memcpy(rto, so, sizeof so); nrt = 0;
            irq_restore(o);
            CHECK("raw_grow_full", !gn && n1 == RT_MAX && v1 == v0, "added %u slots %u VRAM %lu -> %lu", gn, n1, (unsigned long)v0, (unsigned long)v1);
        }
        /* the clock at an old clean file page in play. A slot may take it: dropped. None (dc_cold_file_keep): refused = kept, or into the raw tier when that has room; compressible = compressed */
        uint32_t *soft = memalign(32, PGB);                  /* a compressible page; its neighbour in each case: the victim when page 0 stays */
        for (uint32_t w = 0; w < 16384; w++) soft[w] = (w & 63u) < 6u ? xr() : 0;
        for (int c = 0; c < 4; c++) {
            const uint32_t *src = c == 3 ? soft : (uint32_t *)file; int bad = 0;
            dc_vm_anon_release(VA11, NQ * PGB);
            for (uint32_t w = 0; w < 16384; w++) wrw(VA11 + 4 * w, src[w]);
            for (uint32_t w = 0; w < 16384; w++) wrw(VA11 + PGB + 4 * w, soft[w] ^ 1u);
            dc_vm_note_file(VA11, PGB, 7, 0, 0);
            c_keep = c != 0; c_slots = 0; memset(fhot, 0, sizeof fhot);   /* (case 0 reads the entry again: hot, none of its pages is dropped) */
            if (c == 2) { void *vp = DC_PVRMEM_TOP(DC_VM_FRAME); if (!vp || !rt_add(vp)) bad |= 8; }
            const uint32_t fk0 = fs.keep, rh0 = rts.held; const unsigned nr0 = nrt;
            o = irq_disable();
            i0 = fidx(reg[qid].apt[0]); fref[i0] = (c == 3 ? 0 : FR_NZ) | FAGE_DROP; fseen[i0] = (uint16_t)(use64() - FCOLD64); tlb_flush_dyn();
            for (unsigned q = 0; q < zn; q++) if (q != i0 && fown[q] != NOWN) fref[q] |= FR_REF;   /* nothing else goes in the first look .. */
            fref[fidx(reg[qid].apt[1])] = 0;                 /* .. but this one */
            zhand = i0;
            uint32_t fr = zr_reclaim();
            if (fr) afree[nafree++] = fr | 0x80000000u;
            const int dr = fdropped(&reg[qid], 0), res = reg[qid].apt[0] != 0;
            irq_restore(o);
            if (c == 0) bad = !dr || fs.keep != fk0;
            if (c == 1) bad = dr || !res || reg[qid].apt[1];
            if (c == 2) bad = dr || res || rts.held != rh0 + 1;
            if (c == 3) bad = dr || res || rts.held != rh0 || fs.keep != fk0 + 1;
            rf1 = nrefill;
            for (uint32_t w = 0; w < 16384; w++) if (rdw(VA11 + 4 * w) != src[w] || rdw(VA11 + PGB + 4 * w) != (soft[w] ^ 1u)) { bad |= 2; break; }
            bad |= (nrefill != rf1 + (c == 0)) << 2;
            if (c == 2 && !bad) {                        /* the code wants its slot: the page goes back into a frame, no slot is added meanwhile */
                FRESH(0u); COLD0();
                o = irq_disable(); fforget(&reg[qid], 0); const int st = rt_store(i0); irq_restore(o);
                const unsigned n1 = nrt; const uint32_t bk = rts.back;
                c_spare = 0; dc_vm_vraw_grow(8u << 20); const unsigned n2 = nrt;
                c_spare = -1; c_take = 1; c_taken = 0;
                uint32_t was[RT_MAX]; unsigned nw = 0; for (unsigned q = 0; q < RT_MAX; q++) if (rta[q]) was[nw++] = (uint32_t)rta[q];
                const uint32_t fr0 = (uint32_t)pvr_mem_available();
                dc_vm_vraw_grow(0); const unsigned one = c_taken;           /* one a flip, also with no VRAM free */
                for (int q = 0; q < 40; q++) dc_vm_vraw_grow(0);
                c_spare = 0x7FFF; c_take = 0;
                unsigned own = 0; for (unsigned q = 0; q < c_taken; q++) for (unsigned w = 0; w < nw; w++) own += c_tat[q] == was[w];
                CHECK("play_raw_take", one == 1 && c_taken == n1 && own == n1 && (uint32_t)pvr_mem_available() == fr0, "first flip %u, taken %u of %u, %u of them raw slots, VRAM free %lu -> %lu", one, c_taken, n1, own, (unsigned long)fr0, (unsigned long)pvr_mem_available());
                for (unsigned q = 0; q < c_taken; q++) pvr_mem_free((void *)(uintptr_t)c_tat[q]);
                const int back = nrt == 0 && !rts.held && rts.back == bk + n1, frame = reg[qid].apt[0] != 0;
                CHECK("play_raw_back", st && n2 == n1 && back && frame && FCHECK(0u), "stored %d slots %u -> %u -> %u in a frame %d", st, n1, n2, nrt, frame);
            }
            CHECK("play_keep", !bad, "case %d: bad %d drop %d resident %d kept %lu raw %lu slots %u -> %u refills %u", c, bad, dr, res, (unsigned long)(fs.keep - fk0), (unsigned long)(rts.held - rh0), nr0, nrt, (unsigned)(nrefill - rf1));
        }
        c_keep = 0; free(soft);
        c_play = 0; c_held = 0;
        /* reading on: page 0 comes from the disc, the pages dropped with it follow by themselves; every frame comes back each time */
        {
            uint32_t ff0 = 0, t;
            int bad = 0;
            #define ALLDROP() do { for (uint32_t p = 0; p < FPG; p++) for (uint32_t w = 0; w < 16384; w++) wrw(VA11 + p * PGB + 4 * w, ((uint32_t *)file)[p * 16384 + w]); \
                dc_vm_note_file(VA11, FPG * PGB, 7, 0, 0); o = irq_disable(); \
                for (uint32_t p = 0; p < FPG; p++) if (reg[qid].apt[p]) { fpin[fidx(reg[qid].apt[p])] = 0; fdrop(fidx(reg[qid].apt[p]), 0); } \
                tlb_flush_dyn(); irq_restore(o); a_mask = 0; a_bad = a_calls = 0; ra.n = ra.stop = ra.wait = 0; rf1 = nrefill; a_on = 1; } while (0)
            #define SAME(p) (rdw(VA11 + (p) * PGB + 4000) == ((uint32_t *)file)[(p) * 16384 + 1000] && rdw(VA11 + (p) * PGB + 65532) == ((uint32_t *)file)[(p) * 16384 + 16383])
            #define IDLE() do { for (t = 0; t < 300 && (ra.on || ra.t1); t++) thd_sleep(10); thd_sleep(20); } while (0)
            #define DROPPED(n) do { unsigned c_ = 0; for (uint32_t p = 0; p < FPG; p++) c_ += fdropped(&reg[qid], p); if (c_ != (n)) bad++; } while (0)
            c_slots = 0;
            ALLDROP(); a_slots = 5; DROPPED(FPG); ff0 = frames_free();
            bad += !SAME(0); IDLE();
            CHECK("ahead_run", !bad && a_mask == 0x3Eu && ra.n == 5 && nrefill == rf1 + 1 && !a_bad && frames_free() == ff0 - 1, "bad %d mask %lx pages %lu refills %u wrong %d frames %lu -> %lu",
                  bad, (unsigned long)a_mask, (unsigned long)ra.n, (unsigned)(nrefill - rf1), a_bad, (unsigned long)ff0, (unsigned long)frames_free());
            for (uint32_t p = 1; p < FPG; p++) bad += !SAME(p);
            CHECK("ahead_used", !bad && nrefill == rf1 + 1, "bad %d refills %u", bad, (unsigned)(nrefill - rf1));
            ALLDROP(); a_slots = 2; bad += !SAME(0); IDLE();
            CHECK("ahead_room", !bad && a_mask == 6u && a_calls == 2, "mask %lx calls %d", (unsigned long)a_mask, a_calls);
            /* the game asks for the page being read, while another game thread never waits: the read goes on at once, no second one */
            ALLDROP(); a_slots = 1; bad += !SAME(0);
            for (t = 0; t < 200 && !ra.on; t++) thd_sleep(1);
            a_hog = 1; kthread_t *hg = thd_create(0, a_spin, NULL);
            thd_sleep(300);                              /* a page takes 40 ms when nobody else runs */
            const uint64_t q0 = timer_ms_gettime64(); const int c0 = a_mask != 0;
            bad += !SAME(1);
            const uint32_t qt = (uint32_t)(timer_ms_gettime64() - q0);
            CHECK("ahead_asked", !bad && !c0 && ra.wait == 1 && nrefill == rf1 + 1 && qt < 400 && ra_thd->real_prio >= PRIO_DEFAULT, "bad %d done before %d waits %lu refills %u %lu ms prio %d", bad, c0,
                  (unsigned long)ra.wait, (unsigned)(nrefill - rf1), (unsigned long)qt, (int)ra_thd->real_prio);
            /* another page: the paused run ends, both reads are right */
            ALLDROP(); a_slots = 5; bad += !SAME(0); thd_sleep(300);
            const uint32_t m0 = a_mask; bad += !SAME(4);
            CHECK("ahead_paused", !bad && !m0, "bad %d mask %lx while a game thread runs", bad, (unsigned long)m0);
            /* memory is short while a run holds its frames: it gives them back */
            ALLDROP(); a_slots = 5; bad += !SAME(0);
            for (t = 0; t < 200 && !ra.on; t++) thd_sleep(1);
            const uint32_t w0 = fs.rr_wait; dc_vm_ahead_stop = 0;
            o = irq_disable(); { uint32_t s_ = zr_squeeze(); if (s_) afree[nafree++] = s_ | 0x80000000u; } irq_restore(o);
            const int st = dc_vm_ahead_stop != 0;
            a_hog = 0; thd_join(hg, NULL); IDLE();
            CHECK("ahead_short", !bad && st && !a_mask && !ra.on && !ra.t1, "bad %d stop %d mask %lx (waits %lu)", bad, st, (unsigned long)a_mask, (unsigned long)(fs.rr_wait - w0));
            /* faults in any order against runs */
            for (uint32_t r_ = 0; r_ < 30 && !bad; r_++) {
                ALLDROP(); a_slots = (int)(xr() % 6); a_ms = 1 + (int)(xr() % 3);
                for (uint32_t q = 0; q < 8; q++) { const uint32_t p = xr() % FPG; bad += !SAME(p); if (xr() & 1) thd_sleep(1 + xr() % 40); }
                bad += a_bad;
            }
            /* a list: its pages in its order, no re-read before them, with the slots there are; asked for: the next one follows */
            IDLE(); a_ms = 2;
            #define LIST(...) do { static const uint8_t l_[] = { __VA_ARGS__ }; memcpy(l_pg, l_, sizeof l_); memset(l_gone, 0, sizeof l_gone); a_nlog = 0; l_n = sizeof l_; } while (0)
            ALLDROP(); a_slots = 5; LIST(4, 2, 3); thd_sleep(700); IDLE();
            CHECK("list_run", !bad && a_mask == 0x1Cu && a_nlog == 3 && a_log[0] == 42 && a_log[1] == 21 && a_log[2] % 10 < 2 && a_log[2] / 10 == 3 && nrefill == rf1 && !a_bad && frames_free() >= ff0,
                  "bad %d mask %lx calls %d: %d %d %d refills %u wrong %d frames %lu of %lu", bad, (unsigned long)a_mask, a_nlog, a_log[0], a_log[1], a_log[2], (unsigned)(nrefill - rf1), a_bad,
                  (unsigned long)frames_free(), (unsigned long)ff0);
            for (uint32_t p = 2; p < 5; p++) bad += !SAME(p);
            CHECK("list_used", !bad && nrefill == rf1, "bad %d refills %u", bad, (unsigned)(nrefill - rf1));
            l_n = 0; ALLDROP(); a_slots = 1; LIST(5, 1); thd_sleep(700); IDLE();
            const uint32_t m1 = a_mask; const int n1 = a_nlog;
            bad += !SAME(5); a_slots++; thd_sleep(700); IDLE();
            CHECK("list_room", !bad && m1 == 0x20u && n1 == 1 && a_mask == 0x22u && nrefill == rf1, "bad %d mask %lx then %lx calls %d", bad, (unsigned long)m1, (unsigned long)a_mask, n1);
            /* a miss outside the list: the list goes on with the frames of that re-read; the next page of the entry is not in it */
            l_n = 0; ALLDROP(); a_slots = 5; LIST(3); bad += !SAME(0); thd_sleep(700); IDLE();
            CHECK("list_miss", !bad && a_mask == 8u && a_nlog == 1 && nrefill == rf1 + 1, "bad %d mask %lx calls %d", bad, (unsigned long)a_mask, a_nlog);
            for (uint32_t r_ = 0; r_ < 20 && !bad; r_++) {
                l_n = 0; ALLDROP(); a_slots = (int)(xr() % 6); a_ms = 1 + (int)(xr() % 3); LIST(4, 0, 5, 1);
                for (uint32_t q = 0; q < 8; q++) { const uint32_t p = xr() % FPG; bad += !SAME(p); if (xr() & 1) thd_sleep(1 + xr() % 120); }
                bad += a_bad;
            }
            CHECK("list_random", !bad, "bad %d", bad);
            l_n = 0;
            IDLE(); ALLDROP(); a_on = 0; thd_sleep(30);
            CHECK("ahead_random", !bad && frames_free() >= ff0 && ra_thd->real_prio == PRIO_DEFAULT, "bad %d frames %lu of %lu prio %d", bad, (unsigned long)frames_free(), (unsigned long)ff0, (int)ra_thd->real_prio);
            a_mask = 0;
        }
    }
    printf("INFO restore: pages %lu (%lu us avg, max %lu us), prefetched %lu (%lu us avg), SP parts %lu (%lu us avg) | bg compress yielded %lu\n",
           (unsigned long)zs.restored, (unsigned long)(zs.restored ? zs.dns / 1000u / zs.restored : 0), (unsigned long)(zs.max_rest / 1000u),
           (unsigned long)pfs.pf, (unsigned long)(pfs.pf ? pfs.ns / 1000u / pfs.pf : 0), (unsigned long)sps.pr, (unsigned long)(sps.pr ? sps.ns / 1000u / sps.pr : 0),
           (unsigned long)bg.yield);
    printf("DELTATEST DONE %d\n", fails);
    printf("UNLEASHED-DC: exit\n");
    return 0;
}
