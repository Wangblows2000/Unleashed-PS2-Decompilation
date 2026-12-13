/* Host proof for src/mem/dc_csdarena.c (freestanding i386 like heapshadow/hs.c: the decomp heap units need 32-bit
 * pointers). The PS2 range is mapped at its real addresses, arena VA hole included; the game heap units
 * (func_000D5BE0 / D59A0 / D57A0 / D56E0 / D5860 / D5900 / D5E20 / D5F50 / D55A0) run through src/mem/dc_heapshadow.c's
 * wraps as in the game. Generated op streams (seeded): CSD-allocator and other allocator calls of g55-like sizes with
 * the heap stack on TEMP / STATIC / CSD / TEMP_SMALL and the TEMP_SMALL flag on or off, frees in random / newest /
 * oldest order through the func_000D54F0 dispatch (owner word: pool / heap 10 / the rest) and dc_heaprel.c's do_free,
 * TEMP and heap 10 re-layouts. Checked on every op: the routing rule (arena exactly for CSD-allocator calls the original
 * would put in TEMP itself, while it has room), alignment, the header's size and owner, no overlap (every live block's
 * bytes keep their pattern), the arena's used bytes = its live blocks; at a TEMP layout: arena empty, csdmemo told; at
 * the end (everything freed): one free block of the whole arena. Variants: carve fails / mapping fails (all original).
 * usage: csdarena_host -SEED [NOPS] [carvefail|mapfail] */
typedef unsigned int u32;
void rt_exit(int); void *rt_mmap_fixed(u32, u32);
void *memset(void *, int, unsigned); void *memcpy(void *, const void *, unsigned);
void rt_flush(void); void ps(const char *); void pu(u32); void px(u32);

extern void *func_000D5BE0(void *, u32); extern void *func_000D59A0(void *, u32);
extern int func_000D57A0(void *); extern int func_000D56E0(void *);
extern void func_000D5E20(void *, u32, u32); extern void func_000D5F50(void *, u32, u32);
extern u32 __wrap_func_000D5BE0(u32, u32); extern u32 __wrap_func_000D59A0(u32, u32);
extern void __wrap_func_000D5E20(u32, u32, u32); extern void __wrap_func_000D5F50(u32, u32, u32);
extern int dc_heapshadow_free(u32 p, u32 H, u32 OW, u32 *m, u32 *msz);
extern void dc_heapshadow_reset(void);
u32 __real_func_000D5BE0(u32 d, u32 n) { return (u32)func_000D5BE0((void *)d, n); }
u32 __real_func_000D59A0(u32 d, u32 n) { return (u32)func_000D59A0((void *)d, n); }
void __real_func_000D5E20(u32 t, u32 b, u32 s) { func_000D5E20((void *)t, b, s); }
void __real_func_000D5F50(u32 t, u32 b, u32 s) { func_000D5F50((void *)t, b, s); }
void *func_000D64E0(int i) { return (void *)(0x877280u + (u32)i * 0x30u); }
extern u32 __wrap_func_00222D40(u32 self, u32 n);
extern u32 ca_desc_addr(void); extern int ca_state(void); extern void ca_stats(u32 *v);

#define LO 0x00800000u
#define HI 0x02000000u
#define LIVE 0x30000000u      /* id records */
#define MAXL 200000u
#define W(a) (*(volatile u32 *)(a))
#define B(a) (*(volatile unsigned char *)(a))
#define DESC(i) (0x877280u + (u32)(i) * 0x30u)
#define CA_VA 0x01F30000u
#define CA_SIZE 0x000D0000u
#define CSD_OBJ 0x00901000u
#define OTHER_OBJ 0x00901100u
static const u32 lay1[12][2] = {   /* g55 DR heap config 1 (HL R 1) */
    { 0x9a6a00, 0x400 }, { 0x9a6e00, 0x44c000 }, { 0xdf2e00, 0x10000 }, { 0xe02e00, 0xaf000 }, { 0xeb1e00, 0x32000 },
    { 0xee3e00, 0xfa000 }, { 0xfdde00, 0xcd000 }, { 0x10aae00, 0xcd000 }, { 0x1177e00, 0xcd000 }, { 0x1244e00, 0x400 },
    { 0x1245200, 0x1c2000 }, { 0x1407200, 0xb1f780 } };

static u32 rs, fails, mode;   /* mode 0 normal, 1 carve fails, 2 map fails */
static u32 rnd(void) { rs ^= rs << 13; rs ^= rs >> 17; rs ^= rs << 5; return rs; }
static void fail(const char *m, u32 a, u32 b) { if (fails < 12) { ps("FAIL "); ps(m); ps(" "); px(a); ps(" "); px(b); ps("\n"); } fails++; }

/* carve / mapping / csdmemo hooks */
static u32 carves, maps, memo_lo, memo_hi, memo_n;
void *ca_carve(u32 bytes) { carves++; if (bytes != CA_SIZE) fail("carve size", bytes, 0); return mode == 1 ? 0 : (void *)0x8C400000u; }
int ca_map(u32 va, u32 phys, u32 size) {
    maps++;
    if (va != CA_VA || size != CA_SIZE || phys != 0x0C400000u) fail("map args", va, size);
    return mode == 2 ? 2 : 0;
}
void dc_csdmemo_freed(u32 lo, u32 hi) { if (lo == CA_VA && hi == CA_VA + CA_SIZE) memo_n++; memo_lo = lo; memo_hi = hi; }

/* the original func_00222D40 = Heap_Alloc(n, 0, 0, 0) (src/gameplay/Heap_Alloc_000D6550.cpp; pools not modelled) */
static u32 heap_top(void) { return B(0x872C90u + B(0x872C98u)); }
u32 __real_func_00222D40(u32 self, u32 n) {
    (void)self;
    u32 st = heap_top();
    if (st == 11 && (W(0x872C9Cu) & 1) && n < 0x401) {
        u32 r = __wrap_func_000D59A0(DESC(10), n);
        return r ? r : __wrap_func_000D5BE0(DESC(11), n);
    }
    return st == 10 ? __wrap_func_000D59A0(DESC(10), n) : __wrap_func_000D5BE0(DESC(st), n);
}
/* func_000D54F0 (operator delete) by the owner word below the payload, then dc_heaprel.c's do_free */
static void game_free(u32 p) {
    u32 o = W(p - 4);
    if (o == 0xFEFEFEFEu) { fail("pool item", p, 0); return; }
    if (o == DESC(10)) { if (!dc_heapshadow_free(p, 0x20, 0x1C, 0, 0)) func_000D56E0((void *)p); }
    else if (!dc_heapshadow_free(p, 0x40, 0x3C, 0, 0)) func_000D57A0((void *)p);
}

typedef struct { u32 p, n, id, kind; } rec;   /* kind: 0 TEMP lifetime (TEMP / arena), 1 heap 10, 2 other heap */
static rec *L = (rec *)LIVE;
static u32 nl, nid;
static int in_arena(u32 p) { return p - CA_VA < CA_SIZE; }
static void fill(rec *r) { for (u32 k = 0; k < r->n; k += 64) W(r->p + (k & ~3u)) = r->id * 2654435761u + k; W(r->p + ((r->n - 1) & ~3u)) = r->id ^ 0x5A5A5A5Au; }
static void check(rec *r) {
    for (u32 k = 0; k < r->n; k += 64) {
        if ((k & ~3u) == ((r->n - 1) & ~3u)) break;
        if (W(r->p + (k & ~3u)) != r->id * 2654435761u + k) { fail("overwritten", r->p, k); return; }
    }
    if (W(r->p + ((r->n - 1) & ~3u)) != (r->id ^ 0x5A5A5A5Au)) fail("tail overwritten", r->p, r->n);
}
static u32 arena_live_bytes(void) { u32 s = 0; for (u32 i = 0; i < nl; i++) if (in_arena(L[i].p)) s += W(L[i].p - 0x40 + 0x10) >> 1; return s; }
static u32 sz_mix(void) {   /* g55 CSD block sizes (owners.py: 2^5..2^17, a few 190-240 KiB project blocks) */
    u32 c = rnd() % 100;
    return c < 40 ? 8 + rnd() % 600 : c < 70 ? 600 + rnd() % 3000 : c < 92 ? 4096 + rnd() % 28672 : c < 98 ? 32768 + rnd() % 98304 : 0x2F000 + rnd() % 0xC000;
}
static void layout(u32 h) {
    if (h == 10) __wrap_func_000D5E20(DESC(10), lay1[10][0], lay1[10][1]);
    else __wrap_func_000D5F50(DESC(h), lay1[h][0], lay1[h][1]);
    u32 j = 0;   /* blocks of the old layout are gone (TEMP: the arena's too) */
    for (u32 i = 0; i < nl; i++) if (!((h == 11 && L[i].kind == 0) || (h == 10 && L[i].kind == 1) || (L[i].kind == 2 && L[i].id >> 28 == h))) L[j++] = L[i];
    nl = j;
}
static u32 routed, served, fellback;
static void op_alloc(void) {
    static const u32 heaps[] = { 11, 11, 11, 11, 11, 11, 1, 4, 10 };
    u32 h = heaps[rnd() % 9], csd = rnd() % 5 != 0, flag = rnd() % 2, n = sz_mix();
    B(0x872C98u) = 1; B(0x872C91u) = (unsigned char)h; W(0x872C9Cu) = flag;
    int st0 = ca_state();
    u32 v0[9]; ca_stats(v0);
    u32 p = __wrap_func_00222D40(csd ? CSD_OBJ : OTHER_OBJ, n);
    u32 v1[9]; ca_stats(v1);
    int route = st0 >= 0 && csd && h == 11 && !(flag && n < 0x401);
    if (route) routed++;
    if (!p) { if (route && ca_state() > 0) fail("routed call got no block (TEMP has room)", n, v1[2] - v0[2]); return; }
    if (p & (W(p - 4) == DESC(10) ? 0x1Fu : 0x3Fu)) fail("alignment", p, n);
    if (in_arena(p)) {
        if (!route || ca_state() <= 0) fail("arena block not routed", p, n);
        if (W(p - 4) != ca_desc_addr()) fail("arena owner", p, W(p - 4));
        if ((W(p - 0x40 + 0x10) >> 1) < n + 0x40 || !(W(p - 0x40 + 0x10) & 1)) fail("arena header", p, W(p - 0x40 + 0x10));
        if (v1[0] != v0[0] + 1) fail("arena count", v0[0], v1[0]);
        served++;
    } else if (route && ca_state() > 0) {
        if (v1[2] != v0[2] + 1) fail("routed call in TEMP without a fallback", p, n);
        fellback++;
    } else if (v1[2] != v0[2] || v1[0] != v0[0]) fail("stats moved for an unrouted call", p, n);
    if (mode && in_arena(p)) fail("arena used while off", p, n);
    if (nl == MAXL) { game_free(p); return; }
    rec *r = &L[nl++];
    u32 o = W(p - 4);
    r->p = p; r->n = n; r->id = (nid++ & 0x0FFFFFFFu) | (o == DESC(10) ? 10u : (o - DESC(0)) / 0x30u) << 28;
    r->kind = in_arena(p) || o == DESC(11) ? 0 : o == DESC(10) ? 1 : 2;
    if (in_arena(p) && r->kind) fail("kind", p, 0);
    fill(r);
}
static void op_free(void) {
    if (!nl) return;
    u32 c = rnd() % 10, j = c < 5 ? rnd() % nl : c < 8 ? nl - 1 : 0;
    check(&L[j]);
    game_free(L[j].p);
    L[j] = L[--nl];
}
static void verify_all(void) {
    for (u32 i = 0; i < nl; i++) check(&L[i]);
    u32 v[9]; ca_stats(v);
    if (ca_state() > 0 && v[8] != arena_live_bytes()) fail("arena used != live", v[8], arena_live_bytes());
}
void main_(int argc, char **argv) {
    if (rt_mmap_fixed(LO, HI - LO) != (void *)LO || rt_mmap_fixed(LIVE, MAXL * sizeof(rec)) != (void *)LIVE) { ps("FAIL mmap\n"); rt_flush(); rt_exit(2); }
    rs = 2463534242u;
    if (argc > 1 && argv[1][0] == '-') for (const char *s = argv[1] + 1; *s; s++) rs = rs * 10 + (u32)(*s - '0');
    u32 nops = 400000;
    if (argc > 2) { nops = 0; for (const char *s = argv[2]; *s; s++) nops = nops * 10 + (u32)(*s - '0'); }
    if (argc > 3) mode = argv[3][0] == 'c' ? 1 : argv[3][0] == 'm' ? 2 : 0;
    memset((void *)LO, 0xA5, HI - LO);
    W(0x873170u) = CSD_OBJ;
    dc_heapshadow_reset();
    for (u32 h = 0; h < 12; h++) layout(h);
    u32 lays = 0, memo0;
    for (u32 k = 0; k < nops; k++) {
        u32 r = rnd() % 1000;
        if (r == 0 && rnd() % 8 == 0) {                 /* TEMP (+ heap 10) re-layout, as func_000D61D0 / heap reset */
            u32 v0[9]; ca_stats(v0);
            memo0 = memo_n;
            if (rnd() % 2) layout(10);
            layout(11); lays++;
            u32 v1[9]; ca_stats(v1);
            if (ca_state() > 0) {
                u32 d = ca_desc_addr();
                if (v1[4] != v0[4] + 1 || memo_n != memo0 + 1) fail("TEMP layout: arena not reset / csdmemo not told", v1[4], memo_n);
                if (W(d + 0xC) || v1[8] || W(d + 0x14) != CA_VA || W(CA_VA + 0xC)) fail("arena not empty after TEMP layout", W(d + 0xC), v1[8]);
            }
            verify_all();
            continue;
        }
        if (nl < 500 ? r < 560 : r < 440) op_alloc(); else op_free();   /* live set hovers near 500 blocks */
        if ((k & 4095) == 0) verify_all();
    }
    verify_all();
    while (nl) { check(&L[nl - 1]); game_free(L[nl - 1].p); nl--; }
    u32 v[9]; ca_stats(v);
    if (ca_state() > 0) {
        u32 d = ca_desc_addr();
        if (v[8] || W(d + 0xC) || W(d + 0x14) != CA_VA || (W(CA_VA + 0x10) >> 1) != W(d + 8) || W(CA_VA + 0xC) || W(CA_VA + 4))
            fail("arena not whole after freeing everything", v[8], W(CA_VA + 0x10));
        if (!served || !fellback || !v[4]) fail("stream did not exercise arena / fallback / reset", served, fellback);
    } else if (mode == 0) fail("arena off", (u32)ca_state(), carves);
    if (mode && (served || ca_state() != -1 || carves != 1 || maps != (mode == 2))) fail("off variant", served, carves);
    ps(argv[1]); ps(mode == 1 ? " carvefail" : mode == 2 ? " mapfail" : ""); ps(": "); pu(nops); ps(" ops, "); pu(lays);
    ps(" TEMP layouts; "); pu(routed); ps(" routed calls: "); pu(v[0]); ps(" arena allocs ("); pu(v[1] >> 10); ps(" KiB), ");
    pu(v[2]); ps(" fell back; used high-water "); pu(v[7] >> 10); ps(" KiB, extent "); pu(v[6] >> 10); ps(" KiB, ");
    pu(v[5]); ps(" blocks dropped by layouts; "); ps(fails ? "FAIL" : "OK"); ps("\n");
    rt_flush();
    rt_exit(fails != 0);
}
__asm__(".globl _start\n_start:\n\txor %ebp, %ebp\n\tmov (%esp), %eax\n\tlea 4(%esp), %edx\n\tand $-16, %esp\n\tsub $8, %esp\n\tpush %edx\n\tpush %eax\n\tcall main_\n\thlt\n");
