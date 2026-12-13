/* Host proof for src/mem/dc_heapshadow.c (freestanding i386: the decomp units need 32-bit pointers).
 * The PS2 range is mapped at its real addresses. Each op stream runs twice on the same addresses: (0) the original
 * decomp allocator units (func_000D5BE0 / D59A0 / D57A0 / D56E0 / D5860 / D5900 / D5E20 / D5F50), (1) the shadow
 * versions (with the originals as their fallback). Compared: every op's return value, the whole range at checkpoints
 * (FNV) and byte for byte at the end; the shadow's merged-block outputs are checked against the image.
 * Op streams: a trace file (mktrace.py from a HEAPLOG=1 serial) or a generated one (seed: g55-like sizes and heaps,
 * random / newest / oldest frees, re-layouts, ops behind the shadow's back). Build and run: make -C tests/mem heapshadow_host
 * [TRACE=serial.txt]. usage: heapshadow_N TRACE.ops|-SEED [NOPS]  (N = shadow capacity) */
typedef unsigned int u32;
void rt_exit(int); int rt_open(const char *); int rt_read(int, void *, int); void *rt_mmap_fixed(u32, u32);
void *memset(void *, int, unsigned); void *memcpy(void *, const void *, unsigned); int memcmp(const void *, const void *, unsigned);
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

#define LO 0x00800000u
#define HI 0x02000000u
#define SNAP 0x03000000u
#define OPS 0x10000000u     /* op stream: u32 triples */
#define MAXOPS 3000000u
#define LIVE 0x20000000u    /* id -> pointer, id -> heap */
#define W(a) (*(volatile u32 *)(a))
#define DESC(i) (0x877280u + (u32)(i) * 0x30u)
enum { O_LAY = 1, O_ALLOC = 2, O_FREE = 3, O_BALLOC = 4, O_BFREE = 5 };

static u32 rs;
static u32 rnd(void) { rs ^= rs << 13; rs ^= rs >> 17; rs ^= rs << 5; return rs; }
static const u32 lay1[12][2] = {   /* g55 DR heap config 1 (HL R 1) */
    { 0x9a6a00, 0x400 }, { 0x9a6e00, 0x44c000 }, { 0xdf2e00, 0x10000 }, { 0xe02e00, 0xaf000 }, { 0xeb1e00, 0x32000 },
    { 0xee3e00, 0xfa000 }, { 0xfdde00, 0xcd000 }, { 0x10aae00, 0xcd000 }, { 0x1177e00, 0xcd000 }, { 0x1244e00, 0x400 },
    { 0x1245200, 0x1c2000 }, { 0x1407200, 0xb1f780 } };
static u32 gen(u32 n) {             /* generated stream: g55-like size mix, heaps, lifetimes, relayouts, behind-the-back ops */
    u32 *o = (u32 *)OPS, k = 0, id = 0, *ids = (u32 *)(LIVE + 0x4000000), nl = 0;
    for (int i = 0; i < 12; i++) { o[3 * k] = O_LAY | i << 8; o[3 * k + 1] = lay1[i][0]; o[3 * k + 2] = lay1[i][1]; k++; }
    while (k < n) {
        u32 r = rnd() % 1000;
        if (r == 0 && k > 1000 && rnd() % 64 == 0) {                    /* relayout heaps 2..11 (as func_000D61D0) */
            for (int i = 2; i < 12 && k < n; i++) { o[3 * k] = O_LAY | i << 8; o[3 * k + 1] = lay1[i][0]; o[3 * k + 2] = lay1[i][1]; k++; }
            continue;
        }
        if (r < 560 || !nl) {                        /* alloc */
            static const u32 hw[12] = { 2, 60, 20, 50, 40, 25, 40, 30, 20, 2, 0, 500 };
            u32 x = rnd() % 789, h = 0;
            while (x >= hw[h]) x -= hw[h++];
            u32 c = rnd() % 100, sz;
            sz = c < 45 ? 8 + rnd() % 120 : c < 70 ? 128 + rnd() % 896 : c < 85 ? 1024 + rnd() % 7168 : c < 95 ? 8192 + rnd() % 57344 : c < 99 ? 65536 + rnd() % 458752 : rnd() % 3 ? 0 : 0x7FFFFF00u + rnd() % 0x200;
            o[3 * k] = (r % 997 == 1 ? O_BALLOC : O_ALLOC) | h << 8; o[3 * k + 1] = sz; o[3 * k + 2] = id; k++;
            ids[nl++] = id++;
        } else {                                     /* free: random / newest / oldest live id */
            u32 c = rnd() % 10, j = c < 5 ? rnd() % nl : c < 8 ? nl - 1 : 0;
            o[3 * k] = r % 991 == 3 ? O_BFREE : O_FREE; o[3 * k + 1] = ids[j]; o[3 * k + 2] = 0; k++;
            ids[j] = ids[--nl];
        }
    }
    return k;
}
static u32 fnv(u32 a, u32 b) { u32 h = 2166136261u; for (const u32 *p = (const u32 *)a; p < (const u32 *)b; p++) h = (h ^ *p) * 16777619u; return h; }
static u32 rets0[MAXOPS / 8 + 16];   /* return values of run 0, compressed: hash per 8 ops */
static u32 ck[64];
static u32 nck, fails, nat_m;

static u32 do_alloc(int mode, u32 h, u32 sz) {
    u32 (*a5b)(u32, u32) = mode ? __wrap_func_000D5BE0 : __real_func_000D5BE0;
    u32 (*a59)(u32, u32) = mode ? __wrap_func_000D59A0 : __real_func_000D59A0;
    if (h == 11 && sz < 0x401) {                     /* Heap_Alloc: small TEMP -> heap 10 (pool < 0x35 not modelled) */
        if (sz < 0x35) return 0;
        u32 r = a59(DESC(10), sz);
        return r ? r : a5b(DESC(11), sz);
    }
    if (h == 5) sz = (sz + 0xFF) & ~0xFFu;
    return h == 10 ? a59(DESC(10), sz) : a5b(DESC(h), sz);
}
static u32 run(int mode, u32 n) {
    u32 *o = (u32 *)OPS, *ptr = (u32 *)LIVE, *hof = (u32 *)(LIVE + 0x2000000), acc = 0, kc = 0, maxid = 0;
    memset(ptr, 0, MAXOPS * 4);
    memset((void *)LO, 0xA5, HI - LO);
    memset((void *)DESC(0), 0, 12 * 0x30);
    if (mode) dc_heapshadow_reset();
    for (u32 k = 0; k < n; k++) {
        u32 op = o[3 * k] & 0xFF, h = o[3 * k] >> 8, a = o[3 * k + 1], b = o[3 * k + 2], r = 0;
        if (op == O_LAY) {
            if (mode) (h == 10 ? __wrap_func_000D5E20 : __wrap_func_000D5F50)(DESC(h), a, b);
            else (h == 10 ? func_000D5E20 : func_000D5F50)((void *)DESC(h), a, b);
            if (mode && h == 11) dc_heapshadow_reset();
            for (u32 j = 0; j < maxid; j++) if (ptr[j] && hof[j] == h) ptr[j] = 0;   /* blocks of the old layout: gone */
        } else if (op == O_ALLOC || op == O_BALLOC) {
            r = do_alloc(op == O_ALLOC ? mode : 0, h, a);
            ptr[b] = r; if (b + 1 > maxid) maxid = b + 1;
            hof[b] = r >= W(DESC(10)) && r < W(DESC(10)) + W(DESC(10) + 4) ? 10 : h;
        } else if (op == O_FREE || op == O_BFREE) {
            u32 p = ptr[a];
            if (p) {
                u32 t = hof[a] == 10, H = t ? 0x20 : 0x40, OW = t ? 0x1C : 0x3C, m = 0, msz = 0;
                if (mode && op == O_FREE && dc_heapshadow_free(p, H, OW, &m, &msz)) {
                    r = 1; nat_m++;
                    if (W(m + 0x10) != msz << 1) { if (fails < 10) { ps("FAIL merged block "); px(m); ps("\n"); } fails++; }
                } else r = (u32)(t ? func_000D56E0((void *)p) : func_000D57A0((void *)p));
                ptr[a] = 0;
            }
        }
        acc = (acc ^ r) * 16777619u + k;
        if ((k & 7) == 7 || k + 1 == n) {
            if (!mode) rets0[k >> 3] = acc;
            else if (rets0[k >> 3] != acc) { if (fails < 10) { ps("FAIL returns differ by op "); pu(k); ps("\n"); } fails++; return 1; }
            acc = 0;
        }
        if (k % (n / 16 + 1) == 0) {
            u32 f = fnv(LO, HI);
            if (!mode) ck[kc++] = f;
            else if (ck[kc++] != f) { if (fails < 10) { ps("FAIL image differs at op "); pu(k); ps("\n"); } fails++; return 1; }
        }
    }
    if (!mode) memcpy((void *)SNAP, (void *)LO, HI - LO);
    else if (memcmp((void *)SNAP, (void *)LO, HI - LO)) { ps("FAIL final image differs\n"); fails++; }
    nck = kc;
    return 0;
}
extern void hs_stats(u32 *v);
void main_(int argc, char **argv) {
    if (rt_mmap_fixed(LO, HI - LO) != (void *)LO || rt_mmap_fixed(SNAP, HI - LO) != (void *)SNAP ||
        rt_mmap_fixed(OPS, MAXOPS * 12) != (void *)OPS || rt_mmap_fixed(LIVE, 0x8000000) != (void *)LIVE) { ps("FAIL mmap\n"); rt_flush(); rt_exit(2); }
    u32 n = 0;
    if (argc > 1 && argv[1][0] == '-') {
        rs = 2463534242u; for (const char *s = argv[1] + 1; *s; s++) rs = rs * 10 + (u32)(*s - '0');
        u32 want = 2000000;
        if (argc > 2) { want = 0; for (const char *s = argv[2]; *s; s++) want = want * 10 + (u32)(*s - '0'); }
        n = gen(want > MAXOPS ? MAXOPS : want);
    } else if (argc > 1) {
        int fd = rt_open(argv[1]), r;
        char *p = (char *)OPS;
        if (fd < 0) { ps("FAIL open\n"); rt_flush(); rt_exit(2); }
        while ((r = rt_read(fd, p, 1 << 20)) > 0) p += r;
        n = (u32)(p - (char *)OPS) / 12;
    }
    run(0, n);
    run(1, n);
    u32 v[10]; hs_stats(v);
    ps(argv[1]); ps(": "); pu(n); ps(" ops, "); pu(nck); ps(" image checkpoints; shadow: "); pu(v[0]); ps(" allocs + "); pu(v[1]);
    ps(" frees native, "); pu(v[6]); ps(" original, "); pu(v[2]); ps(" builds, "); pu(v[3]); ps(" resyncs, "); pu(v[4]); ps(" full, ");
    pu(v[5]); ps(" inconsistent, peak "); pu(v[8]); ps(" blocks, "); pu(v[9]); ps(" header reads moved; "); ps(fails ? "FAIL" : "OK, identical"); ps("\n");
    rt_flush();
    rt_exit(fails != 0);
}
__asm__(".globl _start\n_start:\n\txor %ebp, %ebp\n\tmov (%esp), %eax\n\tlea 4(%esp), %edx\n\tand $-16, %esp\n\tsub $8, %esp\n\tpush %edx\n\tpush %eax\n\tcall main_\n\thlt\n");
