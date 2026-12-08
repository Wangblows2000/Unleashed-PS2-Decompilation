/* Host differential test: hand-written C replacements in src/game/asm_c (renamed new_*) against the
 * tools/mips2c.py translation of the ORIGINAL MIPS asm (renamed ref_*). Run: tests/asm_c/run.sh
 *
 * Both implementations run on the same simulated PS2 memory (fixed host mapping of [0x00800000, 0x00A00000):
 * _null_ at 0x00872DC0, heap, object pool, tables, VM stack) from identical initial states. Callees are recording
 * fakes with the decomp semantics; every call, its arguments (object contents for by-reference objects), every
 * refcount-zero Release (through mips_resolve of the vtable word), the return value, the dc_trace ring and the full
 * memory image are compared. The translated reference keeps its MIPS frame on the host stack through 32-bit
 * addresses, so everything runs on a thread whose stack is mapped below 4 GiB (MAP_32BIT).
 *
 * Coverage beyond random single calls: every fake callee logs a digest of the simulated memory at its entry (store
 * order relative to each call, incl. refcount-zero Releases), the whole arena is compared, and dedicated cases cover
 * aliasing arguments (NewSlot val/key pointing into the live node array or the free node, val == key, val = _null_,
 * Remove(&node->key), in-call Rehash with stale pointers), FallBackGet with self/key/dest shared and placed in the VM
 * stack around _top (incl. CallMetaMethod's real Pop of its arguments), sq_call whose callee moves _top / rewrites /
 * reallocates the VM stack before or after storing the result, and sq_newclosure popping below the stack base with
 * in-place vector growth. */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <vector>
#include <pthread.h>
#include <sys/mman.h>
typedef uint32_t u32; typedef int32_t s32; typedef float f32;

/* ---------------- simulated memory ---------------- */
enum : u32 {
    AR_LO = 0x00800000, AR_HI = 0x00A00000,
    NULLOBJ = 0x00872DC0,
    HEAP = 0x00900000, HEAP_END = 0x00980000,
    POOL = 0x00980000, NPOOL = 128, POOLSZ = 0x20,
    VT = 0x00988000, RELEASE_ADDR = 0x00F00010,
    TBL = 0x00989000, SCR = 0x00989100,
    VM = 0x0098A000, VMSTK = 0x0098B000, SS = 0x0098D000,
    CMP_LO = AR_LO, CMP_HI = AR_HI,   /* whole simulated arena: a stray write anywhere in it is a mismatch */
    OT_NULL = 0x01000001, OT_INTEGER = 0x05000002, OT_FLOAT = 0x05000004, OT_BOOL = 0x01000008,
    OT_STRING = 0x08000010, OT_TABLE = 0x0A000020, OT_USERPOINTER = 0x00000800, RC = 0x08000000
};
static inline u32 &W(u32 a) { return *(u32 *)(uintptr_t)a; }

/* ---------------- runtime symbols the translated code needs ---------------- */
extern "C" {
volatile u32 dc_trace[32]; volatile u32 dc_trace_i; volatile u32 dc_mips_argsp;
std::vector<u32> *g_log;
static u32 heap_ptr;
static inline void L(u32 a) { g_log->push_back(a); }
/* Intermediate-state check: every fake callee (incl. the refcount-zero Release and mips_resolve) logs a digest of
 * the simulated memory at its entry, so a difference in store order relative to any call (state a real destructor /
 * VM call would observe) is caught, not only the final image. Covers _null_, the object pool, table/scratch, VM
 * struct + stacks + shared state, and the whole heap in use. */
static bool g_snap = true;
}
typedef uint64_t u64;
static u64 hreg(u64 h, u32 lo, u32 hi) {
    for (u32 a = lo; a + 8 <= hi; a += 8) { h ^= *(u64 *)(uintptr_t)a; h *= 0x100000001B3ull; h ^= h >> 29; }
    return h;
}
extern "C" {
static void SNAP() {
    if (!g_snap) return;
    u64 h = 1469598103934665603ull;
    h = hreg(h, NULLOBJ, NULLOBJ + 8);
    h = hreg(h, POOL, POOL + NPOOL * POOLSZ);
    h = hreg(h, TBL, TBL + 0x200);        /* table header + scratch objects */
    h = hreg(h, VM, SS + 0x100);          /* VM struct, VM stack, relocated stack, shared state */
    h = hreg(h, HEAP, heap_ptr);
    L('S'); L((u32)h); L((u32)(h >> 32));
}
static bool g_poison_free = true;   /* off for aliasing cases: a key/val pointer into a freed node array stays readable */
static u32 halloc(u32 n) { u32 p = heap_ptr; heap_ptr = (heap_ptr + n + 7) & ~7u; if (heap_ptr > HEAP_END) { puts("heap overflow"); exit(2); } memset((void *)(uintptr_t)p, 0xCD, n); return p; }
u32 fake_release(u32 a0, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32) { SNAP(); L('R'); L(a0); return 0x5EED; }
void *mips_resolve(u32 addr) { SNAP(); if (addr != RELEASE_ADDR) { printf("bad computed call %08x\n", addr); exit(2); } return (void *)&fake_release; }
/* jalr sites whose vtable slot can reach a wide_indirect.txt target (tools/mips2c.py): same resolution, the upper halves
 * only matter for those targets (none here) */
void *mips_resolve_w(u32 addr, u32, u32, u32) { return mips_resolve(addr); }
void mips_bad_jump(const char *, u32 t) { printf("bad jump %08x\n", t); exit(2); }
void mips_trap_insn(const char *i, const char *) { printf("trap %s\n", i); exit(2); }
u32 func_0013EAD0(u32 size) { SNAP(); L('A'); L(size); return halloc(size); }
static bool g_realloc_inplace;   /* SQ_REALLOC may grow the block in place (last heap block) */
u32 func_0013EAE0(u32 p, u32 osz, u32 nsz) {
    SNAP(); L('r'); L(p); L(osz); L(nsz);
    if (g_realloc_inplace && p && ((p + osz + 7) & ~7u) == heap_ptr) {
        heap_ptr = (p + nsz + 7) & ~7u;
        if (nsz > osz) memset((void *)(uintptr_t)(p + osz), 0xCD, nsz - osz);
        return p;
    }
    u32 q = halloc(nsz);
    if (p) { memcpy((void *)(uintptr_t)q, (void *)(uintptr_t)p, osz < nsz ? osz : nsz); if (g_poison_free) memset((void *)(uintptr_t)p, 0xDD, osz); }
    return q;
}
void __dla__FPv_thunk(u32 p, u32 size) { SNAP(); L('F'); L(p); L(size); if (g_poison_free) memset((void *)(uintptr_t)p, 0xDD, size); }
void func_00149E70(u32 a, u32 b) { SNAP(); L('C'); L(a); L(b); W(b + 0x10) = 0; W(b + 0xC) = W(a); if (W(a)) W(W(a) + 0x10) = b; W(a) = b; }
static void release_obj(u32 o) { if (--W(o + 4) == 0) fake_release(o, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0); }
u32 func_00157750(u32 v) { SNAP(); L('T'); L(v); return W(v + 0x18) + (W(v + 0x30) - 1) * 8; }        /* Top */
u32 func_00157770(u32 v, s32 n) { SNAP(); L('G'); L(v); L(n); return W(v + 0x18) + ((s32)W(v + 0x30) + n) * 8; }   /* GetUp */
static void pop1(u32 v) {
    u32 e = W(v + 0x18) + (--W(v + 0x30)) * 8;
    u32 ot = W(e), ov = W(e + 4);
    W(e + 4) = W(NULLOBJ + 4); W(e) = W(NULLOBJ);
    if (W(e) & RC) W(W(e + 4) + 4)++;
    if (ot & RC) release_obj(ov);
}
static void push_raw(u32 v, u32 t, u32 val) {   /* _stack[_top++] = SQObjectPtr{t, val} (VM-internal, not a logged callee) */
    u32 e = W(v + 0x18) + (W(v + 0x30)++) * 8;
    u32 ot = W(e), ov = W(e + 4);
    W(e + 4) = val; W(e) = t;
    if (t & RC) W(val + 4)++;
    if (ot & RC) release_obj(ov);
}
void func_00157540(u32 v) { SNAP(); L('p'); L(v); pop1(v); }                                          /* Pop() */
void func_001575E0(u32 v, s32 n) { SNAP(); L('Q'); L(v); L(n); for (s32 j = 0; j < n; j++) pop1(v); }  /* Pop(n) */
void SQVM_Push(u32 v, u32 o) {
    SNAP(); L('P'); L(v); L(W(o)); L(W(o + 4));
    u32 e = W(v + 0x18) + (W(v + 0x30)++) * 8;
    u32 ot = W(e), ov = W(e + 4);
    W(e + 4) = W(o + 4); W(e) = W(o);
    if (W(e) & RC) W(W(e + 4) + 4)++;
    if (ot & RC) release_obj(ov);
}
/* SQVM::Call. g_call_mut != 0: the call also changes the VM the way a script run can (push/pop, stack slots
 * rewritten, _stack reallocated to ALTSTK like sqvector::resize, _top left moved), before or after storing outres. */
enum : u32 { ALTSTK = 0x0098C000 };
static u32 call_res_type, call_res_val, call_ret, g_call_mut, g_call_mut_n;
static void call_mutate(u32 v) {
    switch (g_call_mut) {
    case 1: for (u32 k = 0; k < g_call_mut_n; k++) push_raw(v, (k & 1) ? OT_STRING : OT_INTEGER, (k & 1) ? POOL + (k * 7 % 40) * POOLSZ : k); break;
    case 2: for (u32 k = 0; k < g_call_mut_n && (s32)W(v + 0x30) > 0; k++) pop1(v); break;
    case 3: {   /* reallocate the stack: contents copied, old block poisoned (freed) */
        u32 old = W(v + 0x18), nw = old == (u32)ALTSTK ? (u32)VMSTK : (u32)ALTSTK;
        memcpy((void *)(uintptr_t)nw, (void *)(uintptr_t)old, 64 * 8);
        memset((void *)(uintptr_t)old, 0xDD, 64 * 8);
        W(v + 0x18) = nw; break;
    }
    case 4: {   /* overwrite the slots around _top (closure / argument slots reused by the callee frame) */
        s32 t = (s32)W(v + 0x30);
        for (s32 k = t - 3; k < t + 3; k++) if (k >= 0) { u32 e = W(v + 0x18) + k * 8; u32 ot = W(e), ov = W(e + 4); W(e) = OT_TABLE; W(e + 4) = POOL + (60 + k % 20) * POOLSZ; W(W(e + 4) + 4)++; if (ot & RC) release_obj(ov); }
        break;
    }
    case 5: W(v + 0x30) += g_call_mut_n; break;   /* _top left moved */
    default: break;
    }
}
u32 func_00157010(u32 v, u32 clo, s32 np, s32 sb, u32 outres, u32 raise) {   /* SQVM::Call */
    SNAP(); L('K'); L(v); L(clo); L(W(clo)); L(W(clo + 4)); L(np); L(sb); L(W(outres)); L(W(outres + 4)); L(raise);
    if (g_call_mut & 0x100) { g_call_mut &= 0xFF; call_mutate(v); g_call_mut |= 0x100; }
    u32 ot = W(outres), ov = W(outres + 4);
    W(outres + 4) = call_res_val; W(outres) = call_res_type;
    if (call_res_type & RC) W(call_res_val + 4)++;
    if (ot & RC) release_obj(ov);
    if (!(g_call_mut & 0x100)) call_mutate(v);
    return call_ret;
}

/* FallBackGet callees */
static u32 get_ret, get_type, get_val, getv_ret, mm_ret, g_mm_pop;
static void assign_obj(u32 d, u32 t, u32 v) {
    u32 ot = W(d), ov = W(d + 4);
    W(d + 4) = v; W(d) = t;
    if (t & RC) W(v + 4)++;
    if (ot & RC) release_obj(ov);
}
u32 func_0014B650(u32 tbl, u32 key, u32 dest) {   /* SQTable::Get: scripted */
    SNAP(); L('g'); L(tbl); L(W(key)); L(W(key + 4)); L(dest); L(W(dest)); L(W(dest + 4));
    if (get_ret) assign_obj(dest, get_type, get_val);
    return get_ret;
}
u32 func_0011A920(u32 vec, u32 idx) { SNAP(); L('i'); L(vec); L(idx); return W(vec) + (idx << 4); }
void func_0011A890(u32 d, u32 s) { SNAP(); L('a'); L(d); L(s); L(W(s)); L(W(s + 4)); assign_obj(d, W(s), W(s + 4)); }
void func_00118C60(u32 d, u32 s) { SNAP(); L('b'); L(d); L(s); L(W(s)); L(W(s + 4)); assign_obj(d, W(s), W(s + 4)); }
u32 func_00155790(u32 v, u32 self, u32 key, u32 dest, u32 raw, u32 fr) {
    SNAP(); L('V'); L(v); L(W(self)); L(W(self + 4)); L(W(key)); L(W(key + 4)); L(dest); L(raw); L(fr);
    if (getv_ret & 0xFF) assign_obj(dest, OT_INTEGER, 77);
    return getv_ret;
}
/* SQVM::CallMetaMethod: g_mm_pop = the real Pop(nparams) of the two pushed arguments (before / after outres) */
u32 func_001572A0(u32 v, u32 dg, u32 mt, u32 na, u32 out) {
    SNAP(); L('M'); L(v); L(dg); L(mt); L(na); L(out); L(W(out)); L(W(out + 4));
    if (g_mm_pop == 1) for (u32 k = 0; k < na; k++) pop1(v);
    if (mm_ret) assign_obj(out, OT_INTEGER, 99);
    if (g_mm_pop == 2) for (u32 k = 0; k < na; k++) pop1(v);
    return mm_ret;
}
s32 func_0067B578(s32 x) { SNAP(); L('B'); L(x); return x < 0 ? (s32)(0u - (u32)x) : x; }
/* implementations under test */
u32 ref_func_0014B7D0(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
u32 ref_func_0014B130(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
u32 ref_func_0014AE90(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
u32 ref_func_00117E60(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
u32 ref_func_00155A60(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
u32 new_func_00155A60(u32, u32, u32, u32, u32);
u32 ref_sq_call(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
u32 new_func_0014B7D0(u32, u32, u32);
void new_func_0014B130(u32, u32);
void new_func_0014AE90(u32, u32);
void new_func_00117E60(u32, u32, u32);
s32 new_sq_call(u32, s32, u32, u32);
}
typedef u32 (*U16)(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
static u32 call16(U16 f, u32 a0, u32 a1, u32 a2, u32 a3 = 0, u32 t0 = 0) { return f(a0, a1, a2, a3, t0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0); }
#define REF(f, ...) call16(ref_##f, __VA_ARGS__)

/* ---------------- harness ---------------- */
static u32 rng_s;
static u32 rnd() { rng_s ^= rng_s << 13; rng_s ^= rng_s >> 17; rng_s ^= rng_s << 5; return rng_s; }
static u32 rn(u32 n) { return rnd() % n; }
static u32 fbits(f32 f) { u32 u; memcpy(&u, &f, 4); return u; }

struct Trace { std::vector<u32> log; std::vector<unsigned char> mem; u32 trace[32], trace_i; };
static std::vector<u32> *cur_log;
static void begin(Trace &t) { t.log.clear(); g_log = &t.log; memset((void *)dc_trace, 0, sizeof dc_trace); dc_trace_i = 0; }
static void end(Trace &t) {
    t.mem.assign((unsigned char *)(uintptr_t)CMP_LO, (unsigned char *)(uintptr_t)CMP_HI);
    for (int i = 0; i < 32; i++) t.trace[i] = dc_trace[i];
    t.trace_i = dc_trace_i;
}
static bool same(const Trace &a, const Trace &b, const char *what, u32 seed) {
    if (a.log != b.log) {
        size_t i = 0; while (i < a.log.size() && i < b.log.size() && a.log[i] == b.log[i]) i++;
        printf("MISMATCH %s seed %u: call log differs at word %zu (ref %zu words, new %zu words)\n", what, seed, i, a.log.size(), b.log.size());
        return false;
    }
    if (a.mem != b.mem) {
        size_t i = 0; while (a.mem[i] == b.mem[i]) i++;
        printf("MISMATCH %s seed %u: memory differs at %08zx\n", what, seed, CMP_LO + i);
        return false;
    }
    if (a.trace_i != b.trace_i || memcmp(a.trace, b.trace, sizeof a.trace)) { printf("MISMATCH %s seed %u: dc_trace\n", what, seed); return false; }
    return true;
}

static void reset_world(u32 seed) {
    memset((void *)(uintptr_t)CMP_LO, 0, CMP_HI - CMP_LO);
    W(NULLOBJ) = OT_NULL; W(NULLOBJ + 4) = 0;
    g_poison_free = true; g_realloc_inplace = false; g_call_mut = 0; g_call_mut_n = 0; g_mm_pop = 0;
    rng_s = seed * 2654435761u + 1;
    heap_ptr = HEAP + rn(64) * 8;
    W(VT + 0) = 0x00123450; W(VT + 4) = 0; W(VT + 8) = 0x00F00008; W(VT + 12) = RELEASE_ADDR;
    for (u32 i = 0; i < NPOOL; i++) {
        u32 o = POOL + i * POOLSZ;
        W(o) = VT; W(o + 4) = rn(4);   /* 0 included: same-object reassignment must addref before release */
        W(o + 0x18) = rn(4) ? rn(16) : rnd();   /* SQString::_hash: mostly small -> collisions */
    }
}
/* random SQObject (key: no null) */
static void rand_obj(u32 at, bool key) {
    static const f32 fl[] = { 0.0f, -0.0f, 1.5f, -2.7f, 3.0f, 4.0f, 7.99f, 123456.7f, -1e9f, 1e9f, 3e9f, -3e9f, 0.25f };
    u32 t, v;
    switch (rn(key ? 6 : 7)) {
    case 0: t = OT_INTEGER; v = (u32)((s32)rn(48) - 6); break;
    case 1: t = OT_FLOAT; v = fbits(fl[rn(13)]); break;
    case 2: t = OT_BOOL; v = rn(2); break;
    case 3: t = OT_STRING; v = POOL + rn(40) * POOLSZ; break;
    case 4: t = OT_TABLE; v = POOL + (40 + rn(40)) * POOLSZ; break;
    case 5: t = OT_USERPOINTER; v = rn(2) ? rnd() : rn(64) << 3; break;
    default: t = OT_NULL; v = 0; break;
    }
    W(at) = t; W(at + 4) = v;
}

/* ---- SQTable: random NewSlot / Remove / Rehash sequences ---- */
static unsigned long st_ops, st_new, st_over, st_remove;
static void table_seq(bool use_new, u32 seed, Trace &tr) {
    reset_world(seed);
    static const s32 sizes[] = { 4, 4, 8, 16, 2, 1, 32 };
    s32 n = sizes[rn(7)], alloc = n < 4 ? 4 : n;
    u32 nodes = halloc(alloc * 0x14);
    for (s32 i = 0; i < alloc; i++) { u32 nd = nodes + i * 0x14; W(nd) = OT_NULL; W(nd + 4) = 0; W(nd + 8) = OT_NULL; W(nd + 12) = 0; W(nd + 16) = 0; }
    W(TBL + 0x1C) = nodes + (n - 1) * 0x14; W(TBL + 0x20) = nodes; W(TBL + 0x24) = n; W(TBL + 0x28) = 0;
    begin(tr);
    int nops = 50 + rn(400);
    for (int op = 0; op < nops; op++) {
        u32 r = rn(100), ret = 0;
        L(0xE0E0E000 | (r < 60 ? 1 : r < 85 ? 2 : r < 95 ? 3 : 4));
        if (r < 60 || r >= 95) {
            rand_obj(SCR, true); rand_obj(SCR + 8, false);
            u32 val = SCR + 8;
            if (r >= 95) {   /* key copied from a live node (overwrite / null-key-node paths) */
                s32 sz = (s32)W(TBL + 0x24); u32 nd = W(TBL + 0x20) + rn(sz) * 0x14;
                if (W(nd + 8) != OT_NULL) { W(SCR) = W(nd + 8); W(SCR + 4) = W(nd + 12); }
            }
            ret = use_new ? new_func_0014B7D0(TBL, SCR, val) : REF(func_0014B7D0, TBL, SCR, val);
            if (!use_new) { st_new += ret == 1; st_over += ret == 0; }
        } else if (r < 85) {
            rand_obj(SCR, true);
            if (use_new) new_func_0014AE90(TBL, SCR); else REF(func_0014AE90, TBL, SCR, 0);
            if (!use_new) st_remove++;
        } else {
            static const u32 forces[] = { 0, 1, 2, 0x100 };
            u32 f = forces[rn(4)];
            if (use_new) new_func_0014B130(TBL, f); else REF(func_0014B130, TBL, f, 0);
        }
        L(ret);
        /* per-op digest: table header + live nodes + object refcounts */
        u32 h = 2166136261u;
        auto mix = [&](u32 x) { h = (h ^ x) * 16777619u; };
        for (u32 a = TBL; a < TBL + 0x2C; a += 4) mix(W(a));
        s32 sz = (s32)W(TBL + 0x24);
        for (s32 i = 0; i < sz * 5; i++) mix(W(W(TBL + 0x20) + i * 4));
        for (u32 i = 0; i < NPOOL; i++) mix(W(POOL + i * POOLSZ + 4));
        L(h);
        if (!use_new) st_ops++;
    }
    end(tr);
}

/* ---- SQTable with aliasing argument pointers: val pointing into the live node array (a node that the insertion
 * moves or frees, the free node itself), val == key, val = _null_, key = &node->key (overwrite through the table's own
 * key), Remove(&node->key). No free poisoning here: after an in-call Rehash the retried NewSlot re-reads its key/val
 * from the freed array exactly like the original (both see the same stale words). */
static unsigned long sa_ops, sa_alias;
static u32 live_node(bool need_key) {
    s32 sz = (s32)W(TBL + 0x24); u32 base = W(TBL + 0x20);
    for (int t = 0; t < 8; t++) { u32 nd = base + rn(sz) * 0x14; if (!need_key || W(nd + 8) != OT_NULL) return nd; }
    return 0;
}
static void table_alias_seq(bool use_new, u32 seed, Trace &tr) {
    reset_world(seed);
    g_poison_free = false;
    s32 n = 4 << rn(3);
    u32 nodes = halloc(n * 0x14);
    for (s32 i = 0; i < n; i++) { u32 nd = nodes + i * 0x14; W(nd) = OT_NULL; W(nd + 4) = 0; W(nd + 8) = OT_NULL; W(nd + 12) = 0; W(nd + 16) = 0; }
    W(TBL + 0x1C) = nodes + (n - 1) * 0x14; W(TBL + 0x20) = nodes; W(TBL + 0x24) = n; W(TBL + 0x28) = 0;
    begin(tr);
    int nops = 50 + rn(300);
    for (int op = 0; op < nops; op++) {
        u32 r = rn(100), ret = 0, nd, al = 0;
        L(0xE1E1E100 | (r < 65 ? 1 : r < 90 ? 2 : 3));
        if (r < 65) {
            rand_obj(SCR, true); rand_obj(SCR + 8, false);
            u32 key = SCR, val = SCR + 8;
            if (rn(10) < 2 && (nd = live_node(true))) { key = nd + 8; al = 1; }
            switch (rn(10)) {
            case 0: case 1: case 2: if ((nd = live_node(false))) { val = nd; al = 1; } break;
            case 3: if ((nd = W(TBL + 0x1C))) { val = nd; al = 1; } break;   /* the current free node's value */
            case 4: val = key; al = 1; break;
            case 5: val = NULLOBJ; al = 1; break;
            case 6: if ((nd = live_node(true))) { val = nd + 8; al = 1; } break;
            default: break;
            }
            L(key); L(val);
            ret = use_new ? new_func_0014B7D0(TBL, key, val) : REF(func_0014B7D0, TBL, key, val);
        } else if (r < 90) {
            rand_obj(SCR, true);
            u32 key = SCR;
            if (rn(10) < 4 && (nd = live_node(true))) { key = nd + 8; al = 1; }
            L(key);
            if (use_new) new_func_0014AE90(TBL, key); else REF(func_0014AE90, TBL, key, 0);
        } else {
            static const u32 forces[] = { 0, 1, 2, 0x100 };
            u32 f = forces[rn(4)];
            if (use_new) new_func_0014B130(TBL, f); else REF(func_0014B130, TBL, f, 0);
        }
        L(ret);
        u32 h = 2166136261u;
        auto mix = [&](u32 x) { h = (h ^ x) * 16777619u; };
        for (u32 a = TBL; a < TBL + 0x2C; a += 4) mix(W(a));
        s32 sz = (s32)W(TBL + 0x24);
        for (s32 i = 0; i < sz * 5; i++) mix(W(W(TBL + 0x20) + i * 4));
        for (u32 i = 0; i < NPOOL; i++) mix(W(POOL + i * POOLSZ + 4));
        L(h);
        if (!use_new) { sa_ops++; sa_alias += al; }
    }
    end(tr);
}

/* ---- sq_newclosure ---- */
static void closure_case(bool use_new, u32 seed, Trace &tr, bool more = false) {
    reset_world(seed);
    u32 depth = 1 + rn(40), nfree = rn(4) ? rn(depth + 1) : 0;
    if (nfree > 12) nfree = rn(13);
    if (more) {   /* more free variables than stack entries (Top/Pop below the base), in-place vector growth */
        depth = rn(10); nfree = rn(depth + 4); g_realloc_inplace = rn(2);
    }
    W(VM + 0x18) = VMSTK; W(VM + 0x30) = depth; W(VM + 0x80) = SS;
    for (u32 i = 0; i < 64; i++) rand_obj(VMSTK + i * 8, false);
    if (rn(2)) for (u32 i = 0; i < 64; i++) if (W(VMSTK + i * 8) & RC) W(W(VMSTK + i * 8 + 4) + 4)++;   /* stack holds refs (half the cases: Pop releases to zero) */
    W(SS + 0x3C) = rn(2) ? POOL + 100 * POOLSZ : 0;
    u32 func = rnd();
    begin(tr);
    if (use_new) new_func_00117E60(VM, func, nfree); else REF(func_00117E60, VM, func, nfree);
    end(tr);
}


/* ---- SQVM::FallBackGet ---- */
static unsigned long fb_found;
static void fbget_case(bool use_new, u32 seed, Trace &tr, bool alias = false) {
    reset_world(seed);
    static const u32 types[] = { 0x08010000, 0x08001000, 0x08000200, 0x08000100, 0x08000400, OT_BOOL, OT_FLOAT, OT_INTEGER,
                                 0x0A008000, OT_STRING, 0x08000040, 0x0A000080, OT_TABLE, 0x08004000, OT_NULL, OT_USERPOINTER, 0x08002000 };
    static const u32 flags[] = { 0, 1, 2, 0x100 };
    static const f32 fl[] = { 0.0f, 2.5f, -3.7f, 19.9f, -19.9f, 1e10f, -1e10f };
    u32 top0 = rn(8);
    W(VM + 0x18) = VMSTK; W(VM + 0x30) = alias ? 2 + top0 % 6 : top0; W(VM + 0x80) = SS;
    for (u32 off = 0x40; off < 0xA0; off += 4) W(SS + off) = 0x00F10000 + off;   /* default delegate tables */
    u32 self = SCR, key = SCR + 8, dest = SCR + 16;
    u32 st = types[rn(17)], obj = POOL + rn(NPOOL) * POOLSZ;
    W(self) = st; W(self + 4) = obj;
    if (st == OT_STRING) {   /* SQString: _len +0x14, chars +0x1C (pool slots are 0x20: let it run into the next ones) */
        W(obj + 0x14) = rn(24);
        for (u32 i = 0; i < 64; i++) *(unsigned char *)(uintptr_t)(obj + 0x1C + i) = (unsigned char)rnd();
    }
    if (st == OT_TABLE || st == 0x0A000080) W(obj + 0x18) = rn(3) ? POOL + rn(NPOOL) * POOLSZ : 0;
    if (st == 0x08004000) {   /* SQClass: _members +0x18, _defaultvalues vec +0x20, _methods vec +0x2C */
        u32 dv = halloc(16 * 16), me = halloc(16 * 16), wr = POOL + 5 * POOLSZ;
        W(wr + 0xC) = OT_TABLE; W(wr + 0x10) = POOL + 7 * POOLSZ;
        for (u32 i = 0; i < 16; i++) {
            u32 e = dv + i * 16; u32 c = rn(3);
            W(e) = c == 0 ? OT_INTEGER : c == 1 ? OT_TABLE : 0x08010000; W(e + 4) = c == 0 ? rnd() : c == 1 ? POOL + rn(NPOOL) * POOLSZ : wr;
            rand_obj(me + i * 16, false);
        }
        W(obj + 0x18) = 0x00F20000; W(obj + 0x20) = dv; W(obj + 0x2C) = me;
    }
    switch (rn(4)) {
    case 0: W(key) = OT_INTEGER; W(key + 4) = (u32)((s32)rn(60) - 30); break;
    case 1: W(key) = OT_FLOAT; W(key + 4) = fbits(fl[rn(st == OT_STRING ? 5 : 7)]); break;   /* +-1e10 -> INT_MIN index: string read out of bounds */
    case 2: W(key) = OT_INTEGER; W(key + 4) = st == OT_STRING ? rnd() % 100 : 0x80000000u; break;   /* INT_MIN: abs overflow (non-string self only: a string would be read out of bounds) */
    default: rand_obj(key, true); break;
    }
    if (st == OT_STRING && W(key) == OT_FLOAT) { f32 f; memcpy(&f, (void *)(uintptr_t)(key + 4), 4); if (f > 1e9f || f < -1e9f) W(key + 4) = fbits(-5.5f); }
    rand_obj(dest, false);
    u32 raw = flags[rn(4)];
    get_ret = flags[rn(3)];
    get_type = OT_INTEGER;
    get_val = (rn(2) ? 0x02000000 : 0x01000000) | rn(16) | (rn(4) ? 0 : 0x10000000);
    if (st != 0x08004000 && rn(2)) { get_type = OT_TABLE; get_val = POOL + rn(NPOOL) * POOLSZ; }
    static const u32 vr[] = { 0, 1, 0x100, 0x101 };
    getv_ret = vr[rn(4)]; mm_ret = flags[rn(3)];
    if (alias) {   /* self/key/dest anywhere among scratch and the VM stack slots around _top (where Push writes), incl.
                    * the same object for two or three of them (sq_get passes key == dest == GetUp(-1)); real
                    * CallMetaMethod pops its two arguments (before or after writing outres) */
        u32 t = W(VM + 0x30);
        for (u32 i = 0; i < 64; i++) { rand_obj(VMSTK + i * 8, false); if (W(VMSTK + i * 8) & RC) W(W(VMSTK + i * 8 + 4) + 4)++; }
        const u32 locs[] = { SCR + 0x20, SCR + 0x28, SCR + 0x30, VMSTK + (t - 2) * 8, VMSTK + (t - 1) * 8, VMSTK + t * 8, VMSTK + (t + 1) * 8, VMSTK + (t + 2) * 8 };
        u32 ls = locs[rn(8)], lk = rn(3) ? locs[rn(8)] : ls, ld = rn(3) ? locs[rn(8)] : (rn(2) ? lk : ls);
        W(ld) = W(dest); W(ld + 4) = W(dest + 4);   /* write order dest, key, self: a shared slot holds the later object */
        W(lk) = W(key); W(lk + 4) = W(key + 4);
        W(ls) = W(self); W(ls + 4) = W(self + 4);
        self = ls; key = lk; dest = ld;
        g_mm_pop = rn(3);
    }
    begin(tr);
    u32 r = use_new ? new_func_00155A60(VM, self, key, dest, raw) : REF(func_00155A60, VM, self, key, dest, raw);
    L(r);
    end(tr);
    if (!use_new) fb_found += r != 0;
}

/* ---- sq_call ---- */
static void call_case(bool use_new, u32 seed, Trace &tr, bool mut = false) {
    reset_world(seed);
    static const u32 flags[] = { 0, 1, 2, 0x100, 0x80000000u };
    s32 params = rn(7);
    u32 depth = params + 1 + rn(20);
    if (mut) {   /* the callee moves _top, rewrites / reallocates the stack, before or after storing outres; closure slot
                  * at the stack base (params + 1 == _top) */
        g_call_mut = rn(6) | (rn(2) ? 0x100 : 0); g_call_mut_n = rn(4);
        if (rn(3) == 0) depth = params + 1;
    }
    W(VM + 0x18) = VMSTK; W(VM + 0x30) = depth; W(VM + 0x80) = SS;
    for (u32 i = 0; i < 64; i++) rand_obj(VMSTK + i * 8, false);
    for (u32 i = 0; i < 64; i++) if (W(VMSTK + i * 8) & RC) W(W(VMSTK + i * 8 + 4) + 4)++;
    u32 retval = flags[rn(5)], raise = flags[rn(5)];
    call_ret = flags[rn(4)] ;
    rand_obj(SCR, false); call_res_type = W(SCR); call_res_val = W(SCR + 4);
    begin(tr);
    s32 r = use_new ? new_sq_call(VM, params, retval, raise) : (s32)REF(sq_call, VM, (u32)params, retval, raise);
    L((u32)r);
    end(tr);
}

static int run_all() {
    Trace a, b; int bad = 0;
    const u32 NT = 3000, NC = 20000, NK = 20000;
    for (u32 s = 1; s <= NT && bad < 5; s++) { table_seq(false, s, a); table_seq(true, s, b); bad += !same(a, b, "SQTable seq", s); }
    unsigned long rel = 0;
    printf("SQTable NewSlot/Remove/Rehash: %u sequences, %lu ops (NewSlot new=%lu overwrite=%lu, Remove=%lu)\n", NT, st_ops, st_new, st_over, st_remove);
    unsigned long allocs = 0, reallocs = 0;
    for (u32 s = 1; s <= NC && bad < 5; s++) {
        closure_case(false, s, a); closure_case(true, s, b); bad += !same(a, b, "sq_newclosure", s);
        for (size_t i = 0; i + 1 < a.log.size(); i++) { reallocs += a.log[i] == 'r' && a.log[i + 1] >= HEAP; rel += a.log[i] == 'R' && a.log[i + 1] >= POOL; }
    }
    printf("sq_newclosure: %u cases (vector reallocs ~%lu, refcount-zero releases ~%lu)\n", NC, reallocs, rel);
    unsigned long fails = 0, pushes = 0;
    for (u32 s = 1; s <= NK && bad < 5; s++) {
        call_case(false, s, a); call_case(true, s, b); bad += !same(a, b, "sq_call", s);
        fails += a.log.back() == 0xFFFFFFFFu; for (u32 w : a.log) pushes += w == 'P';
    }
    printf("sq_call: %u cases (failed calls %lu)\n", NK, fails);
    (void)allocs; (void)pushes;
    const u32 NF = 40000;
    for (u32 s = 1; s <= NF && bad < 5; s++) { fbget_case(false, s, a); fbget_case(true, s, b); bad += !same(a, b, "FallBackGet", s); }
    printf("SQVM::FallBackGet: %u cases (found %lu)\n", NF, fb_found);
    /* uncovered-path extensions (aliasing, callee side effects on the VM, stack-base cases) */
    const u32 NTA = 3000, NCA = 20000, NKA = 20000, NFA = 40000;
    for (u32 s = 1; s <= NTA && bad < 5; s++) { table_alias_seq(false, s, a); table_alias_seq(true, s, b); bad += !same(a, b, "SQTable alias seq", s); }
    printf("SQTable aliasing args: %u sequences, %lu ops (%lu with aliased key/val)\n", NTA, sa_ops, sa_alias);
    for (u32 s = 1; s <= NCA && bad < 5; s++) { closure_case(false, s, a, true); closure_case(true, s, b, true); bad += !same(a, b, "sq_newclosure more", s); }
    printf("sq_newclosure (nfreevars > stack, in-place growth): %u cases\n", NCA);
    for (u32 s = 1; s <= NKA && bad < 5; s++) { call_case(false, s, a, true); call_case(true, s, b, true); bad += !same(a, b, "sq_call mut", s); }
    printf("sq_call (callee moves top / rewrites / reallocates the stack): %u cases\n", NKA);
    unsigned long fb0 = fb_found;
    for (u32 s = 1; s <= NFA && bad < 5; s++) { fbget_case(false, s, a, true); fbget_case(true, s, b, true); bad += !same(a, b, "FallBackGet alias", s); }
    printf("SQVM::FallBackGet aliasing self/key/dest + stack: %u cases (found %lu)\n", NFA, fb_found - fb0);
    printf(bad ? "FAIL: %d mismatching cases\n" : "OK: 0 mismatches\n", bad);
    return bad;
}

static int result;
static void *thread_main(void *) { result = run_all(); return 0; }
int main() {
    void *m = mmap((void *)(uintptr_t)AR_LO, AR_HI - AR_LO, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0);
    if (m != (void *)(uintptr_t)AR_LO) { perror("arena mmap"); return 2; }
    size_t ss = 8 << 20;
    void *stk = mmap(0, ss, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_32BIT, -1, 0);
    if (stk == MAP_FAILED) { perror("stack mmap"); return 2; }
    pthread_attr_t at; pthread_attr_init(&at); pthread_attr_setstack(&at, stk, ss);
    pthread_t th; pthread_create(&th, &at, thread_main, 0); pthread_join(th, 0);
    return result;
}
