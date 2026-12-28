/* VU1 runtime: VU1 data memory, VIF1 register/UNPACK/MPG/MSCAL, translated-program dispatch, XGKICK. See dc_vu1.h. */
#include <stddef.h>
#include "../pvr/dc_stats.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef _arch_dreamcast
#include <kos/irq.h>
#endif
#include "dc_vu1.h"
#include "dc_vumem.h"
#include "dc_gspacket.h"
#if defined(DC_VU_SH4) && !defined(DC_VU1_NO_TRACE)
#include <kos/thread.h>
#include <kos/irq.h>
#endif

dc_vu1_t dc_vu1;
dc_vu1_stats_t dc_vu1_stats;
/* What the walk's packets, the noted inits and dc_nnmesh_run read and write for every mesh, in three cache lines and behind one address (it was 14 variables in as
 * many lines, each with a literal of its own).  The names below are what the code goes by; the global ones (dc_vu1.h) are symbols into it. */
#define PM_MAX 32
struct vifst {
    uint32_t row[4], col[4];
    uint32_t cl, wl, mode, offset, base, itops;       /* STCYCL, STMOD, OFFSET, BASE, ITOP (latched for next MSCAL) */
    uint32_t tops_cur, dbf;                           /* TOPS (buffer receiving FLG=1 unpacks), DBF */
    uint32_t mask;
    uint32_t fast, st;                                /* VIF1: STCYCL / STMOD allow the mesh entry; its element stride */
};
struct dc_vu1_glue {
    struct vifst v;
    uint32_t kgen, noted, cnew, undo_n;
    void (*tail)(dc_vu1_t *v);
    int native_on;
    struct { uint32_t gen, kind; } ng;                /* the generation the last noted init of `kind` stands for */
    uint16_t cur_prog, ls, rs;                        /* cur_prog: dc_vu1_progs index of the running chunk (census); ls, rs: the programs lk = note_k and lr = sd_rn are of */
    uint8_t lk, lr;
    uint32_t pm_n;
    struct { uint16_t a, n, idx, z; } pm[PM_MAX];
} dc_vu1_glue __attribute__((aligned(32))) = { .native_on = 1, .ls = 0xFFFF, .rs = 0xFFFF };
#define GL_STR(x) #x
#define GL_STR1(x) GL_STR(x)
#define GL_SYM(name, field, off, size) _Static_assert(offsetof(struct dc_vu1_glue, field) == off && sizeof dc_vu1_glue.field == size, #name); \
    __asm__(".globl " GL_STR1(__USER_LABEL_PREFIX__) #name "\n.type " GL_STR1(__USER_LABEL_PREFIX__) #name ", %object\n.size " GL_STR1(__USER_LABEL_PREFIX__) #name ", " #size \
            "\n.set " GL_STR1(__USER_LABEL_PREFIX__) #name ", " GL_STR1(__USER_LABEL_PREFIX__) "dc_vu1_glue + " #off)
GL_SYM(dc_vu1_kgen, kgen, 76, 4);
GL_SYM(dc_vu1_noted, noted, 80, 4);
GL_SYM(dc_vu1_cnew, cnew, 84, 4);
#ifdef DC_VU_SH4
GL_SYM(dc_vu1_tail, tail, 92, 4);
GL_SYM(dc_vu1_native_on, native_on, 96, 4);
GL_SYM(dc_vu1_cur_prog, cur_prog, 108, 2);
#else                                                 /* (the host's pointers are 8 bytes) */
GL_SYM(dc_vu1_tail, tail, 96, 8);
GL_SYM(dc_vu1_native_on, native_on, 104, 4);
GL_SYM(dc_vu1_cur_prog, cur_prog, 116, 2);
#endif
#define vif dc_vu1_glue.v
#define dc_vu1_kgen dc_vu1_glue.kgen
#define dc_vu1_noted dc_vu1_glue.noted
#define dc_vu1_cnew dc_vu1_glue.cnew
#define dc_vu1_tail dc_vu1_glue.tail
#define dc_vu1_native_on dc_vu1_glue.native_on
#define dc_vu1_cur_prog dc_vu1_glue.cur_prog
#define ng dc_vu1_glue.ng
#define pm_n dc_vu1_glue.pm_n
#define pm dc_vu1_glue.pm
uint32_t dc_vu1_prog_calls[DC_VU1_MAXPROG];        /* chunk-function dispatches per dc_vu1_progs[] index */

/* EE view of the VU memories (dc_vumem.h).  VU1 data IS dc_vu1.mem and VU0 data IS dc_vu0_data: no shadow copy.
 * dc_vu0_data is weak only for the transition from the old dc_ps2hw.c, which aliased it into its own 64 KiB
 * dc_vumem array (that strong alias then wins); once dc_ps2hw.c uses dc_vu_ee_ptr this is the only definition. */
dc_vq_t dc_vu0_data[256] __attribute__((weak, aligned(16)));
/* VU0 / VU1 micro memory as the EE sees it (0x11000000 / 0x11008000). VIF MPG selects a translated program and does
 * not store here, so only direct EE loads/stores use these 20 KiB: allocated at the first such access, no .bss when
 * the game never makes one. Words [0, 0x400) VU0 micro, [0x400, 0x1400) VU1 micro. The heap is not used from an
 * exception (dc_mips_rt.c hw trap): a trapped first access is reported and counted as a bad access (NULL). */
static uint32_t *vu_micro;
static uint32_t *micro_word(uint32_t byteoff) {
    if (!vu_micro) {
#ifdef _arch_dreamcast
        if (irq_inside_int()) { printf("VU: micro memory first touched from an exception (%#lx)\n", (unsigned long)byteoff); return NULL; }
#endif
        if (!(vu_micro = calloc(0x5000 / 4, sizeof *vu_micro))) return NULL;
    }
    return vu_micro + (byteoff >> 2);
}
/* Native-kernel constant cache generation (dc_vu1.h): bumped by every change to VU1 state a kernel may cache (translated
 * program runs, reset, EE access to VU1 data, UNPACK into the constant qwords). */
/* dc_vu1.h "Lazy register tail" */
static void tail_run(void);
#include "dc_strip_s.h"                  /* meshes kept: drawn before a program runs */
__attribute__((weak)) uint32_t dc_tp_n;  /* (gs_pvr.c's) */
extern __typeof__(gs_pvr_tp_flush) gs_pvr_tp_flush __attribute__((weak));
#define TAIL_SYNC() do { if (__builtin_expect(dc_vu1_tail != 0, 0)) tail_run(); } while (0)
/* A program's init, noted instead of run (dc_vu1_packet): what it sets are registers made from the constants, and the strips (dc_strip.c) take the constants themselves.
 * dc_vu1_noted: its kind + 1 (dc_vu1_native.c dc_vu1n_init_regs).  Whoever reads registers calls note_run first.  dc_vu1_cnew: a constant changed since the
 * last init: memory no longer has what the registers have (dc_strip.c rows). */
static uint32_t note_lost;                             /* asked for after its constants had changed, with no new init */
/* the constants a noted init read and that were written since: old values, oldest first (put_const); note_run runs the init on them */
#define NOTE_UNDO 32
static struct { dc_vq_t q[NOTE_UNDO]; uint32_t a[NOTE_UNDO]; } nu __attribute__((aligned(32)));   /* dc_vu1_glue.undo_n of them */
static void note_run(void);
#define NOTE_SYNC() do { if (__builtin_expect(dc_vu1_noted != 0, 0)) note_run(); } while (0)
/* [addr, last] holds a constant an init or a kernel reads: 218-221 (221: the inits write it), 496-511, 730-731, 1008- (504-505: the PRMODE packet, which is none) */
static inline __attribute__((always_inline)) void const_new(void) { dc_vu1_kgen++; dc_vu1_cnew = 1; }
static inline __attribute__((always_inline)) uint32_t kc_hit(const uint32_t addr, const uint32_t last) {
    return last >= 218 && (addr <= 221 || (addr <= 511 && last >= 496 && !(addr >= 504 && last <= 505)) || (addr <= 731 && last >= 730) || last >= 1008);
}
static inline __attribute__((always_inline)) void kc_gen(const uint32_t addr, const uint32_t last) { if (kc_hit(addr, last)) const_new(); }
/* before an UNPACK's writes: a noted init has read what they replace */
static inline __attribute__((always_inline)) void kc_new(const uint32_t addr, const uint32_t last) {
    if (kc_hit(addr, last)) NOTE_SYNC();
    kc_gen(addr, last);
}
void dc_vu1_sync(void) { TAIL_SYNC(); NOTE_SYNC(); }
uint32_t *dc_vu_ee_ptr(uint32_t ea) {
    uint32_t o = ea & 0xFFFCu;
    switch (o >> 12) {
    case 0x0: return micro_word(o);
    case 0x4: return &dc_vu0_data[0].u[0] + ((o & 0xFFF) >> 2);
    case 0x8: case 0x9: case 0xA: case 0xB: return micro_word(0x1000u + (o & 0x3FFF));
    case 0xC: case 0xD: case 0xE: case 0xF: dc_vu1_sync(); const_new(); return &dc_vu1.mem[0].u[0] + ((o & 0x3FFF) >> 2);
    default: return NULL;
    }
}
#ifndef DC_VU_SH4
float dc_xm_host[16];          /* host model of the SH-4 XMTRX bank (dc_vu1_rt.h dc_xm_*) */
#endif

static void vif_cyc(void) {                           /* after STCYCL / STMOD / reset: the mesh entry's state test */
    const uint32_t cl = vif.cl, wl = vif.wl ? vif.wl : 1;
    vif.fast = !vif.mode && cl >= wl && (cl == wl || wl == 1);
    vif.st = cl == wl ? 1 : cl;
}
/* The programs in micro memory (2048 instructions), the last uploaded first: index into dc_vu1_progs, its range.  Ranges never overlap: an
 * upload takes out whole every program it touches.  The library's four chunks and one or two of the current program are all there is in play. */
#define SEG_NONE 0xFFFFu
static __attribute__((noinline)) uint32_t prog_at_far(const uint32_t pc) {
    for (uint32_t i = 1; i < pm_n; i++) if (((pc - pm[i].a) & 0x7FF) < pm[i].n) return pm[i].idx;
    return SEG_NONE;
}
static inline __attribute__((always_inline)) uint32_t prog_at(const uint32_t pc) {
    if (__builtin_expect(((pc - pm[0].a) & 0x7FF) < pm[0].n, 1)) return pm[0].idx;      /* (none: n = 0) */
    return prog_at_far(pc);
}

int dc_vu1_ta_on = 1;
#if defined(DC_VU1_PROF) && defined(DC_VU_SH4)
/* VU1 profile (tests/vu1 meshview_<n>p; game: make VU1PROF=1, printed by dc_vu1_prof_report from the watchdog).
 * Two timer reads per stage, so the totals are inflated by ~0.5-1 us per run / kernel call / kick. */
#include <arch/timer.h>
uint64_t dc_vu1_prof_ns[4];   /* 0 native kernels (with their XGKICK / direct TA), 1 translated chunk calls, 2 UNPACK,
                               * 3 GIF consumer + direct TA conversion */
/* per program, by the dc_vu1_progs slot a run enters (the first DC_VU1_PP - 1 programs reached; later ones in pp[0]) */
#define DC_VU1_PP 24
typedef struct { uint32_t key, runs, native, fallback, kicks, direct, gsv; uint64_t ns, ns_gif; } vu1_pp_t;
static vu1_pp_t pp[DC_VU1_PP], *pp_cur = &pp[0];
static uint8_t pp_ix[DC_VU1_MAXPROG]; static unsigned pp_n = 1;
static vu1_pp_t *pp_slot(uint32_t s) {
    if (s >= DC_VU1_MAXPROG) return &pp[0];
    unsigned i = pp_ix[s];
    if (!i && pp_n < DC_VU1_PP) { i = pp_n++; pp_ix[s] = (uint8_t)i; pp[i].key = dc_vu1_progs[s].key; }
    return &pp[i];
}
#define PROF_T0() uint64_t pt0_ = timer_ns_gettime64()
#define PROF_ADD(k) (dc_vu1_prof_ns[k] += timer_ns_gettime64() - pt0_)
#define PROF_ADDG() do { const uint64_t d_ = timer_ns_gettime64() - pt0_; dc_vu1_prof_ns[3] += d_; pp_cur->ns_gif += d_; } while (0)
#define PROF_RUN0(pc) const uint64_t prun_ = timer_ns_gettime64(); pp_cur = pp_slot(prog_at(pc)); pp_cur->runs++
#define PROF_RUN1() (pp_cur->ns += timer_ns_gettime64() - prun_)
#define PROF_NAT(r) do { if ((r) < 0) pp_cur->native++; else if ((r) > 0) pp_cur->fallback++; } while (0)
#else
#define PROF_T0() ((void)0)
#define PROF_ADD(k) ((void)0)
#define PROF_ADDG() ((void)0)
#define PROF_RUN0(pc) ((void)0)
#define PROF_RUN1() ((void)0)
#define PROF_NAT(r) ((void)0)
#endif
#if DC_VU1_NATIVE
/* dc_vu1_progs index -> native kernel, looked up on the program's first run: nat_fn[s] the kernel (0: none), nat_idx[s]
 * 1 once looked up.  A run tests one cached pointer (integration19: was the index, the weak-symbol test and the table
 * entry per run) */
static dc_vu1n_fn nat_fn[DC_VU1_MAXPROG];
static uint8_t nat_idx[DC_VU1_MAXPROG];
static __attribute__((noinline)) dc_vu1n_fn nat_find(unsigned s) {
    nat_idx[s] = 1;
    if (&dc_vu1_nnatives)
        for (unsigned k = 0; k < dc_vu1_nnatives && k < 250; k++) if (dc_vu1_natives[k].key == dc_vu1_progs[s].key) { nat_fn[s] = dc_vu1_natives[k].fn; break; }
    return nat_fn[s];
}
static inline dc_vu1n_fn nat_lookup(unsigned s) {
    if (s >= DC_VU1_MAXPROG) return 0;
    const dc_vu1n_fn f = nat_fn[s];
    if (__builtin_expect(f != 0, 1) || nat_idx[s]) return f;
    return nat_find(s);
}
#endif

void dc_vu1_init(void) {
    /* VU1 reset: registers and VIF1 state.  Data memory is kept (a reset does not clear it, and the EE may have
     * stored into 0x1100C000+ before the first VIF1 code triggers this lazy init in dc_ps2hw.c). */
    dc_vu1_tail = 0;                                  /* a pending tail's registers are cleared with the rest */
    memset(&dc_vu1, 0, offsetof(dc_vu1_t, mem));
    memset(&vif, 0, sizeof(vif));
    vif.cl = vif.wl = 1;
    vif_cyc();
    memset(pm, 0, sizeof pm); pm_n = 0; dc_vu1_noted = 0;
    dc_vu1.vf[0][3] = 1.0f;
    dc_vu1_kgen++;
}

/* ---------------------------------------------------------------- program table */
static int find_prog(uint32_t key) {
    int lo = 0, hi = (int)dc_vu1_nprogs - 1;
    while (lo <= hi) {
        int mid = (lo + hi) >> 1;
        if (dc_vu1_progs[mid].key == key) return mid;
        if (dc_vu1_progs[mid].key < key) lo = mid + 1; else hi = mid - 1;
    }
    return -1;
}
static uint32_t hash_chunk(uint32_t addr, const uint32_t *w, uint32_t nwords) {
    uint32_t h = (0x811C9DC5u ^ addr) * 0x01000193u;
    for (uint32_t i = 0; i < nwords; i++) h = (h ^ w[i]) * 0x01000193u;
    return h;
}
/* program idx (-1: words without a translation) at [a, a + n): whatever the range touches goes */
static void pm_map(const int idx, const uint32_t a, const uint32_t n) {
    /* no two entries overlap and only pm[0] has a meaning by its place, so the last entry fills a gap: nothing is moved up or down */
    uint32_t k = pm_n;
    for (uint32_t i = 0; i < k; ) {
        if (((pm[i].a - a) & 0x7FF) >= n && ((a - pm[i].a) & 0x7FF) >= pm[i].n) i++;
        else pm[i] = pm[--k];
    }
    if (idx < 0) { pm_n = k; if (!k) pm[0].n = 0; return; }
    if (k == PM_MAX) k = PM_MAX - 1;                              /* (not reached: docs/DIRECT_DRAW.md) */
    pm[k] = pm[0];
    pm[0].a = (uint16_t)(a & 0x7FF); pm[0].n = (uint16_t)n; pm[0].idx = (uint16_t)idx;
    pm_n = k + 1;
}
/* An upload's program by its address: the game uploads from its image, whose program data nothing writes, so the words are hashed the first time an
 * address is met.  Words from elsewhere (a packet cut by the DMA walk, tests) are hashed each time. */
#define PK_N 64
static struct { const uint32_t *w; uint32_t at; int idx; } pk[PK_N];
static struct { const uint32_t *w; uint16_t qwc, idx, a, n, idx2, n2; } pq[PK_N];   /* whole packets, by theirs: not even the header is read.  n2: a program in two parts, the second one behind the first (0: one) */
/* a chunk's place in pk: the second part of a program begins 2056 bytes behind the first, which without its address in VU memory was the same place (each part put the other out, and
 * every upload of a two-layer skinned program was hashed whole) */
#define PK_AT(w, addr) ((((uint32_t)(uintptr_t)(w) >> 4) + ((addr) >> 4)) & (PK_N - 1))
#ifndef DC_NOSTATS
static uint32_t pk_bad;                               /* words under a known address that were not the ones hashed there, programs said to be there that were not: must stay 0 */
#endif
static inline int pk_image(const uint32_t *w) { return (uintptr_t)w - 0x000D0000u < 0x007A2C00u; }
static __attribute__((noinline)) int pk_miss(const uint32_t addr, const uint32_t *w, const uint32_t n) {
    const uint32_t key = hash_chunk(addr, w, 2 * n);
    const int idx = find_prog(key);
    if (idx < 0) {
        dc_vu1_stats.mpg_unknown++; dc_vu1_stats.last_unknown_key = key;
#ifndef DC_VU1_NO_TRACE
        if (dc_vu1_stats.mpg_unknown <= 16) printf("VU1MPG unknown key %08lx addr %u n %u (no translation)\n", (unsigned long)key, (unsigned)addr, (unsigned)n);
#endif
        return idx;
    }
    if (pk_image(w)) { const uint32_t j = PK_AT(w, addr); pk[j].w = w; pk[j].at = addr | n << 16; pk[j].idx = idx; }
#ifndef DC_VU1_NO_TRACE
    static uint8_t up_seen[DC_VU1_MAXPROG];         /* first upload of each program: the loaded set (hot/cold split) */
    if (idx < DC_VU1_MAXPROG && !up_seen[idx]) {
        up_seen[idx] = 1;
        printf("VU1MPG vu1c_%08lx addr %u n %u (mpg %u)\n", (unsigned long)dc_vu1_progs[idx].key, (unsigned)addr, (unsigned)n, dc_vu1_stats.mpg);
    }
#endif
    return idx;
}
static void mpg(uint32_t imm, const uint32_t *w, uint32_t nwords) {
    const uint32_t n = nwords / 2, addr = imm & 0xFFFF, j = PK_AT(w, addr);
    DC_STAT(dc_vu1_stats.mpg++);
    const int idx = (pk[j].w == w) & (pk[j].at == (addr | n << 16)) & (n != 0) ? pk[j].idx : pk_miss(addr, w, n);
    if (idx >= 0 && pm[0].idx == idx && pm[0].n == n) return;     /* there already, in front */
    if (n) pm_map(idx, addr, n);
}
/* a packet that is one program's upload (three NOPs, MPG, its words, NOPs to the quadword; a longer program: a NOP, MPG, the rest's words before those); 0: another packet, nothing
 * done; else its instructions */
static __attribute__((noinline)) uint32_t prog_first(const uint32_t *w, const uint32_t qwc) {
    const uint32_t d = w[3], n = d >> 16 & 0xFF ? d >> 16 & 0xFF : 256, e = 4 * qwc, a = d & 0xFFFF;
    uint32_t x = (w[0] | w[1] | w[2]) | (d >> 24 ^ 0x4A), k = 4 + 2 * n, n2 = 0;
    if (x | (uint32_t)(k > e)) return 0;
    if (k + 2 < e && w[k + 1] == (0x4A000000u | (w[k + 1] & 0xFF0000u) | (a + n))) {
        x = w[k]; n2 = w[k + 1] >> 16 & 0xFF ? w[k + 1] >> 16 & 0xFF : 256;
        k += 2 + 2 * n2;
    }
    if (x | (uint32_t)(k > e) | (uint32_t)(e - k > 3)) return 0;
    for (uint32_t i = k; i < e; i++) if (w[i]) return 0;
    TAIL_SYNC();
    if (n2) mpg(a + n, w + 6 + 2 * n, 2 * n2);                    /* (the first part, where the program starts, in front) */
    const uint32_t i2 = pm[0].idx, ok = (uint32_t)(n2 == 0) | (uint32_t)(pm_n && pm[0].n == n2 && pm[0].a == ((a + n) & 0x7FF));
    mpg(a, w + 4, 2 * n);
    if (ok && pk_image(w) && pm_n && pm[0].n == n && pm[0].a == (a & 0x7FF)) {
        const uint32_t j = (uint32_t)(uintptr_t)w >> 4 & (PK_N - 1);
        pq[j].w = w; pq[j].qwc = (uint16_t)qwc; pq[j].idx = pm[0].idx; pq[j].a = pm[0].a; pq[j].n = (uint16_t)n; pq[j].idx2 = (uint16_t)i2; pq[j].n2 = (uint16_t)n2;
    }
    return n + n2;
}
#ifndef DC_NOSTATS
/* the packet at w was marked as the program VU1 has already (dc_gspacket.c 0x536110), the last one uploaded: it must stand in front */
void dc_vu1_prog_check(const uint32_t *w) {
    const uint32_t j = (uint32_t)(uintptr_t)w >> 4 & (PK_N - 1);
    pk_bad += pq[j].w == w && ((pm_n == 0) | (pm[0].idx != pq[j].idx) | (pm[0].a != pq[j].a) | (pm[0].n != pq[j].n));
}
void dc_vu1_mask_check(void) { pk_bad += vif.mask != 0; }          /* the same for STMASK 0 */
#endif
uint32_t dc_vu1_prog(const uint32_t *w, const uint32_t qwc) {
    const uint32_t j = (uint32_t)(uintptr_t)w >> 4 & (PK_N - 1);
    if ((pq[j].w != w) | (pq[j].qwc != qwc)) return w[3] >> 24 == 0x4A ? prog_first(w, qwc) : 0;
    const uint32_t n = pq[j].n, n2 = pq[j].n2;
    DC_STAT(dc_vu1_stats.mpg += 1 + (n2 != 0); pk_bad += hash_chunk(w[3] & 0xFFFF, w + 4, 2 * n) != dc_vu1_progs[pq[j].idx].key;
            if (n2) pk_bad += hash_chunk((w[3] & 0xFFFF) + n, w + 6 + 2 * n, 2 * n2) != dc_vu1_progs[pq[j].idx2].key);
    TAIL_SYNC();
    if (n2 && ((pm_n < 2) | (pm[1].idx != pq[j].idx2))) pm_map(pq[j].idx2, pq[j].a + n, n2);      /* (mostly behind the first; elsewhere: again, which is the same) */
    if ((pm[0].idx != pq[j].idx) | (pm[0].n == 0)) pm_map(pq[j].idx, pq[j].a, n);
    return n + n2;
}

/* ---------------------------------------------------------------- execution */
/* FPSCR is written only when its value changes. The game's threads already run in the VU mode (RZ | DN: src/main.c,
 * the KOS thread default 0x00040001), so entering a run, the GIF / TA consumer's switch to the caller's mode and back
 * (gif_out, dc_vu1_caller_fp) and leaving wrote the value FPSCR already held: four to five LDS per stream-direct batch,
 * ~1,500 batches a frame in Dragon Road (b190p: dc_vu1_caller_fp alone 0.80 ms per frame for a 26-instruction
 * wrapper; LDS FPSCR serialises the FPU pipeline on the SH-4 and ends a Flycast block). FPSCR after each helper is
 * what it was before this rule, sticky flag bits included: a write is skipped only when it would store the value
 * already there. */
static inline uint32_t fpscr_enter(void) {
#ifdef DC_VU_SH4
    uint32_t o, n; __asm__ volatile("sts fpscr,%0" : "=r"(o));
    n = o | 1u | (1u << 18);                          /* RM=round-to-zero (VU truncates), DN=flush denormals */
    if (__builtin_expect(n != o, 0)) __asm__ volatile("lds %0,fpscr" : : "r"(n));
    return o;
#else
    return 0;
#endif
}
static inline void fpscr_leave(uint32_t o) {
#ifdef DC_VU_SH4
    uint32_t x; __asm__ volatile("sts fpscr,%0" : "=r"(x));
    if (__builtin_expect(x != o, 0)) __asm__ volatile("lds %0,fpscr" : : "r"(o));
#else
    (void)o;
#endif
}

uint32_t dc_vu1_run_fpscr, dc_vu1_in_run;             /* caller FPSCR while a VU1 program runs (GIF consumer; dc_vu1.h) */
#define run_fpscr dc_vu1_run_fpscr
#define in_run dc_vu1_in_run
static __attribute__((noinline)) void tail_run(void) {
    void (*const fn)(dc_vu1_t *) = dc_vu1_tail;
    dc_vu1_tail = 0;
    const uint32_t fp = fpscr_enter();                /* the tail is VU arithmetic (idempotent inside a run) */
    fn(&dc_vu1);
    fpscr_leave(fp);
}

#if defined(DC_VU_SH4) && !defined(DC_VU1_NO_TRACE)
/* COLD=1 code split (docs/MEMORY_FIT.md): translated VU1 code may be demand-paged only where a page fault can block.
 * Prints each distinct run context once: thread, SR.IMASK, inside a KOS IRQ.  imask != 0, irq 1 or the intc
 * dispatcher thread (prio 1, dc_ps2k_intc.c) mean the programs run there must be pinned resident. */
static __attribute__((noinline)) void ctx_new(uintptr_t id, kthread_t *t, unsigned im, int ii) {
    static uintptr_t seen[8]; static unsigned nseen;
    for (unsigned k = 0; k < nseen; k++) if (seen[k] == id) return;
    if (nseen == 8) return;
    seen[nseen++] = id;
    printf("VU1CTX run %u thread %d '%s' prio %d imask %u irq %d\n", dc_vu1_stats.runs, t ? (int)t->tid : -1,
           t ? t->label : "?", t ? (int)t->prio : -1, im, ii);
}
/* per run: the context id against the previous run's (integration19: was a scan of up to 8 seen ids and a
 * thd_get_current call per run; the same VU1CTX lines) */
static inline void ctx_check(void) {
    static uintptr_t last = ~(uintptr_t)0;            /* no context id: thread pointers are 4-byte aligned */
    uint32_t sr; __asm__ volatile("stc sr,%0" : "=r"(sr));
    const unsigned im = (sr >> 4) & 0xF; const int ii = irq_inside_int();
    kthread_t *const t = thd_current;
    const uintptr_t id = (uintptr_t)t ^ (im ? 1u : 0u) ^ (ii ? 2u : 0u);
    if (__builtin_expect(id == last, 1)) return;
    last = id;
    ctx_new(id, t, im, ii);
}
#else
static inline void ctx_check(void) {}
#endif

void dc_vu1_run(uint32_t pc) {
    SP_T(t10);
    DC_TP_SYNC();
    if (pc) NOTE_SYNC(); else dc_vu1_noted = dc_vu1_cnew = 0;     /* (0: another init, which sets what its program reads) */
    DC_STAT(dc_vu1_stats.runs++);
    PROF_RUN0(pc);
    ctx_check();
    uint32_t fp = fpscr_enter();
    run_fpscr = fp; in_run = 1;
    int tr = 0;                                       /* a translated chunk ran: bump dc_vu1_kgen before the next kernel / at the end */
    for (int guard = 0; guard < 1000000; guard++) {
        pc &= 0x7FF;                                  /* 11-bit micro PC (16 KiB micro memory) */
        uint16_t s = (uint16_t)prog_at(pc);
        dc_vu1_cur_prog = s;
        if (s == SEG_NONE) { dc_vu1_stats.dispatch_miss++; dc_vu1_stats.last_miss_key = 0; dc_vu1_stats.last_miss_pc = pc; break; }
        if (s < DC_VU1_MAXPROG && !dc_vu1_prog_calls[s]++) {   /* first call: the reached-program log (hot/cold code split) */
#ifndef DC_VU1_NO_TRACE
            fpscr_leave(fp);
            printf("VU1USE vu1c_%08lx first call #%u (run %u)\n", (unsigned long)dc_vu1_progs[s].key, ++dc_vu1_stats.progs_used, dc_vu1_stats.runs);
            fpscr_enter();
#else
            ++dc_vu1_stats.progs_used;
#endif
        }
#if DC_VU1_NATIVE
        if (dc_vu1_native_on) {
            dc_vu1n_fn nf = nat_lookup(s);
            if (nf) {
                if (tr) { dc_vu1_kgen++; tr = 0; }
                PROF_T0();
                SP_T(t11);
                int nr = nf(&dc_vu1, pc);
                SP_ACC(11, t11);
                PROF_ADD(0);
                PROF_NAT(nr);
                if (nr < 0) { dc_vu1_stats.native++; break; }
                if (nr > 0) dc_vu1_stats.native_fallback++;
            }
        }
#endif
        tr = 1;                                       /* a translated run may change any register or memory */
        PROF_T0();
        SP_T(t15);
        int rc = dc_vu1_progs[s].fn(&dc_vu1, pc);
        SP_ACC(15, t15);
        PROF_ADD(1);
        if (rc == -1) break;
        if (rc == -2) { dc_vu1_stats.dispatch_miss++; dc_vu1_stats.last_miss_key = dc_vu1_progs[s].key; dc_vu1_stats.last_miss_pc = dc_vu1.miss_pc; break; }
        pc = (uint32_t)rc;
    }
    if (tr) dc_vu1_kgen++;
    in_run = 0;
    fpscr_leave(fp);
    PROF_RUN1();
    SP_ACC(10, t10);
}

static inline __attribute__((always_inline)) void start_program(uint32_t pc) {   /* MSCAL/MSCNT/MSCALF: latch TOP/ITOP,
                                                                                   * flip the double buffer */
    if (pc) NOTE_SYNC();                              /* (before TOP: the registers are those of the batches so far) */
    dc_vu1.tops = vif.tops_cur;
    dc_vu1.itop = vif.itops;
    vif.dbf ^= 1;
    vif.tops_cur = (vif.base + (vif.dbf ? vif.offset : 0)) & 0x3FF;
    DC_STAT(dc_vu1_stats.mscal++);
    dc_vu1_run(pc);
}

/* ---------------------------------------------------------------- GIF kick */
/* The GIF/GS consumer is ordinary port code: run it in the caller's FPSCR, not the VU mode (RZ|DN). */
static void gif_out(const uint64_t *p, uint32_t qwc) {
#ifdef DC_VU_SH4
    if (in_run) {
        uint32_t m; __asm__ volatile("sts fpscr,%0" : "=r"(m));
        if (__builtin_expect(m != run_fpscr, 0)) __asm__ volatile("lds %0,fpscr" : : "r"(run_fpscr));
        PROF_T0();
        dc_gif_stream(p, qwc);
        PROF_ADDG();
        fpscr_leave(m);
        return;
    }
#endif
    dc_gif_stream(p, qwc);
}

/* fn(arg) in the caller's FPSCR, as the GIF consumer (the direct TA path, dc_vu1_native.c / dc_vu1_ta.h) */
int dc_vu1_caller_fp(int (*fn)(void *), void *arg) {
#ifdef DC_VU_SH4
    if (in_run) {
        uint32_t m; __asm__ volatile("sts fpscr,%0" : "=r"(m));
        if (__builtin_expect(m != run_fpscr, 0)) __asm__ volatile("lds %0,fpscr" : : "r"(run_fpscr));
        PROF_T0();
        int r = fn(arg);
        PROF_ADDG();
        fpscr_leave(m);
        return r;
    }
#endif
    return fn(arg);
}

void dc_vu1_xgkick(dc_vu1_t *v, uint32_t a) {
    uint32_t start = a & 0x3FF, total = 0, cur = start;
    DC_STAT(dc_vu1_stats.xgkick++);
#if defined(DC_VU1_PROF) && defined(DC_VU_SH4)
    pp_cur->kicks++;
#endif
    for (int g = 0; g < 1024; g++) {
        uint64_t t0 = v->mem[cur & 0x3FF].q[0];
        uint32_t nloop = t0 & 0x7FFF, eop = (t0 >> 15) & 1, flg = (t0 >> 58) & 3, nreg = (t0 >> 60) & 15, d;
        if (!nreg) nreg = 16;
        d = flg == 0 ? nloop * nreg : flg == 1 ? (nloop * nreg + 1) / 2 : nloop;
#if defined(DC_VU1_PROF) && defined(DC_VU_SH4)
        if (flg == 0) {                               /* GS vertices: NLOOP of a PACKED tag with an XYZ register */
            const uint64_t rg = v->mem[cur & 0x3FF].q[1];
            for (uint32_t k = 0; k < nreg; k++) { const uint32_t r = (rg >> (4 * k)) & 15; if (r == 4 || r == 5 || r == 0xC || r == 0xD) { pp_cur->gsv += nloop; break; } }
        }
#endif
        total += 1 + d; cur += 1 + d;
        if (eop || total >= 1024) break;
    }
    if (total > 1024) total = 1024;
    if (start + total <= 1024) gif_out(&v->mem[start].q[0], total);
    else {                                            /* wraps the 16 KiB memory */
        uint32_t first = 1024 - start;
        gif_out(&v->mem[start].q[0], first);
        gif_out(&v->mem[0].q[0], total - first);
    }
}

#if defined(DC_VU1_PROF) && defined(DC_VU_SH4)
void dc_vu1_prof_direct(uint32_t n) { pp_cur->direct++; pp_cur->gsv += n; }   /* dc_vu1_native.c: a packet sent to the TA pool */
/* One report per call over the window since the previous call (counters are read unlocked: a profile, not exact
 * accounting); nothing when no VU1 program ran.  Lines:
 *   VU1PROF: <ms> ms: runs R (native N, handed back F) | packets K direct D (P%) | GS vertices V | VU1 T us = U ns/v
 *            (kernels A, translated B, GIF/TA C) | UNPACK E us
 *   VU1PROF:  <key> runs .. native .. fb .. | pk .. direct ..% | v .. | T us U ns/v (GIF/TA C us)   (top 8 by time)
 * kernels include their own XGKICK / direct TA, which GIF/TA also counts; ns/v = run time / GS vertices. */
void dc_vu1_prof_report(void) {
    static vu1_pp_t last[DC_VU1_PP]; static uint64_t lns[4], lt;
    const uint64_t now = timer_ns_gettime64();
    vu1_pp_t d[DC_VU1_PP]; uint64_t ns[4];
    uint32_t runs = 0, nat = 0, fb = 0, pk = 0, dir = 0, gsv = 0; uint64_t tns = 0;
    const unsigned n = pp_n;
    for (unsigned i = 0; i < n; i++) {
        const vu1_pp_t c = pp[i];
        d[i].key = c.key; d[i].runs = c.runs - last[i].runs; d[i].native = c.native - last[i].native;
        d[i].fallback = c.fallback - last[i].fallback; d[i].kicks = c.kicks - last[i].kicks; d[i].direct = c.direct - last[i].direct;
        d[i].gsv = c.gsv - last[i].gsv; d[i].ns = c.ns - last[i].ns; d[i].ns_gif = c.ns_gif - last[i].ns_gif;
        last[i] = c;
        runs += d[i].runs; nat += d[i].native; fb += d[i].fallback; pk += d[i].kicks + d[i].direct; dir += d[i].direct;
        gsv += d[i].gsv; tns += d[i].ns;
    }
    for (int k = 0; k < 4; k++) { const uint64_t c = dc_vu1_prof_ns[k]; ns[k] = c - lns[k]; lns[k] = c; }
    const uint64_t win = now - lt; lt = now;           /* the first window starts at boot, like the counters */
    if (!runs) return;
    printf("VU1PROF: %lu ms: runs %lu (native %lu, handed back %lu) | packets %lu direct %lu (%lu%%) | GS vertices %lu | VU1 %lu us = %lu ns/v "
           "(kernels %lu, translated %lu, GIF/TA %lu) | UNPACK %lu us\n", (unsigned long)(win / 1000000), (unsigned long)runs,
           (unsigned long)nat, (unsigned long)fb, (unsigned long)pk, (unsigned long)dir, (unsigned long)(pk ? 100ull * dir / pk : 0),
           (unsigned long)gsv, (unsigned long)(tns / 1000), (unsigned long)(gsv ? tns / gsv : 0), (unsigned long)(ns[0] / 1000),
           (unsigned long)(ns[1] / 1000), (unsigned long)(ns[3] / 1000), (unsigned long)(ns[2] / 1000));
    for (int t = 0; t < 8; t++) {                     /* top programs by run time */
        unsigned b = DC_VU1_PP;
        for (unsigned i = 0; i < n; i++) if (d[i].runs && (b == DC_VU1_PP || d[i].ns > d[b].ns)) b = i;
        if (b == DC_VU1_PP) break;
        const vu1_pp_t *e = &d[b]; const uint32_t epk = e->kicks + e->direct;
        printf("VU1PROF:  %08lx runs %lu native %lu fb %lu | pk %lu direct %lu%% | v %lu | %lu us %lu ns/v (GIF/TA %lu us)\n",
               (unsigned long)e->key, (unsigned long)e->runs, (unsigned long)e->native, (unsigned long)e->fallback, (unsigned long)epk,
               (unsigned long)(epk ? 100ull * e->direct / epk : 0), (unsigned long)e->gsv, (unsigned long)(e->ns / 1000),
               (unsigned long)(e->gsv ? e->ns / e->gsv : 0), (unsigned long)(e->ns_gif / 1000));
        d[b].runs = 0;
    }
}
#endif

/* ---------------------------------------------------------------- UNPACK */
/* n >= 1 qwords from s to d (V4-32 with STCYCL n/n: the data is the VU memory image).  SH-4: FMOV.D pairs with FPSCR.SZ
 * set when both are 8-byte aligned (VIF data follows a 32-bit VIFcode, so the source may be only 4-byte aligned); KOS
 * saves / resets FPSCR on interrupt entry, so SZ set here never leaks into a handler.  FMOV.D moves bits unchanged and
 * source / destination never overlap (VIF packet -> VU memory).  Test: tests/vu1/qcopy.sh */
static inline void qcopy(uint32_t *d, const uint32_t *s, uint32_t n) {
#ifdef DC_VU_SH4
    if (!(((uintptr_t)d | (uintptr_t)s) & 7)) {
        /* two qwords at a time, a whole line of data memory: allocated with MOVCA.L (no read from RAM), the source's next line on its way */
        if ((uintptr_t)d & 16) { const uint32_t a = s[0], b = s[1], c = s[2], e = s[3]; d[0] = a; d[1] = b; d[2] = c; d[3] = e; d += 4; s += 4; n--; }
        uint32_t l = n >> 1, t;
        if (l) __asm__ __volatile__(
            "fschg\n\t"
            "mov %[s],%[t]\n\t"
            "add #32,%[t]\n"
            "1:\n\t"
            "pref @%[t]\n\t"
            "add #32,%[t]\n\t"
            "fmov @%[s]+,dr0\n\t"
            "fmov @%[s]+,dr2\n\t"
            "fmov @%[s]+,dr4\n\t"
            "fmov @%[s]+,dr6\n\t"
            "movca.l r0,@%[d]\n\t"
            "add #32,%[d]\n\t"
            "dt %[l]\n\t"
            "fmov dr6,@-%[d]\n\t"
            "fmov dr4,@-%[d]\n\t"
            "fmov dr2,@-%[d]\n\t"
            "fmov dr0,@-%[d]\n\t"
            "bf.s 1b\n\t"
            "add #32,%[d]\n\t"
            "fschg"
            : [s] "+r"(s), [d] "+r"(d), [l] "+r"(l), [t] "=&r"(t)
            :
            : "fr0", "fr1", "fr2", "fr3", "fr4", "fr5", "fr6", "fr7", "t", "memory");
        if (n & 1) { const uint32_t a = s[0], b = s[1], c = s[2], e = s[3]; d[0] = a; d[1] = b; d[2] = c; d[3] = e; }
        return;
    }
    do { const uint32_t a = s[0], b = s[1], c = s[2], e = s[3]; d[0] = a; d[1] = b; d[2] = c; d[3] = e; d += 4; s += 4; } while (--n);
#else
    memcpy(d, s, (size_t)n * 16);
#endif
}
#ifdef DC_VU_SH4
/* Strided V2 / V3-32 mesh streams (STCYCL 3/1: every element to its own qword, missing lanes 0) with FMOV.D pairs
 * (FPSCR.SZ set as in qcopy; FMOV.D / FLDS / FSTS / FLDI0 move bits unchanged).  sb = destination stride in bytes.
 * v2copy: s and d 8-byte aligned, n >= 1 elements: per element one pair load, two pair stores ((x, y), (0, 0)).
 * v3copy2: s and d 8-byte aligned, np >= 1 element pairs: three pair loads (w0..w5), the odd words regrouped through
 * FPUL, four pair stores ((w0, w1), (w2, 0), (w3, w4), (w5, 0)). */
static inline void v2copy(uint32_t *d, const uint32_t *s, uint32_t n, uint32_t sb) {
    uint32_t fp, t;
    __asm__ __volatile__(
        "sts fpscr,%[fp]\n\t"
        "mov %[fp],%[t]\n\t"
        "or %[sz],%[t]\n\t"
        "lds %[t],fpscr\n\t"
        "fldi0 fr2\n\t"
        "fldi0 fr3\n"
        "1:\n\t"
        "fmov @%[s]+,dr0\n\t"
        "dt %[n]\n\t"
        "fmov dr0,@%[d]\n\t"
        "fmov dr2,@(r0,%[d])\n\t"
        "bf.s 1b\n\t"
        "add %[sb],%[d]\n\t"
        "lds %[fp],fpscr\n"
        : [s] "+r"(s), [d] "+r"(d), [n] "+r"(n), [fp] "=&r"(fp), [t] "=&r"(t)
        : [sz] "r"(0x100000u), [sb] "r"(sb), "z"(8u)
        : "fr0", "fr1", "fr2", "fr3", "t", "memory");
}
static inline void v3copy2(uint32_t *d, const uint32_t *s, uint32_t np, uint32_t sb) {
    uint32_t fp, t;
    __asm__ __volatile__(
        "sts fpscr,%[fp]\n\t"
        "mov %[fp],%[t]\n\t"
        "or %[sz],%[t]\n\t"
        "lds %[t],fpscr\n\t"
        "fldi0 fr9\n"
        "1:\n\t"
        "fmov @%[s]+,dr0\n\t"
        "fmov @%[s]+,dr2\n\t"
        "fmov @%[s]+,dr4\n\t"
        "fmov dr0,@%[d]\n\t"
        "flds fr3,fpul\n\t"
        "fsts fpul,fr6\n\t"
        "fldi0 fr3\n\t"
        "fmov dr2,@(r0,%[d])\n\t"
        "add %[sb],%[d]\n\t"
        "flds fr4,fpul\n\t"
        "fsts fpul,fr7\n\t"
        "fmov dr6,@%[d]\n\t"
        "flds fr5,fpul\n\t"
        "fsts fpul,fr8\n\t"
        "fmov dr8,@(r0,%[d])\n\t"
        "dt %[n]\n\t"
        "bf.s 1b\n\t"
        "add %[sb],%[d]\n\t"
        "lds %[fp],fpscr\n"
        : [s] "+r"(s), [d] "+r"(d), [n] "+r"(np), [fp] "=&r"(fp), [t] "=&r"(t)
        : [sz] "r"(0x100000u), [sb] "r"(sb), "z"(8u)
        : "fr0", "fr1", "fr2", "fr3", "fr4", "fr5", "fr6", "fr7", "fr8", "fr9", "fpul", "t", "memory");
}
#endif
#ifdef DC_VU1N_XYCHECK
uint32_t dc_vu1_upck[2];            /* tests: strided FMOV.D UNPACK elements checked against the source, differing */
#endif
static void unpack(struct vifst *vs, dc_vq_t *mem, uint32_t amask, uint32_t code, const uint32_t *data, uint32_t avail_words) {
    uint32_t cmd = (code >> 24) & 0x7F, num = (code >> 16) & 0xFF, imm = code & 0xFFFF;
    uint32_t vl = cmd & 3, vn = (cmd >> 2) & 3, masked = (cmd >> 4) & 1, usn = (imm >> 14) & 1, flg = (imm >> 15) & 1;
    uint32_t cl = vs->cl, wl = vs->wl ? vs->wl : 1, addr = imm & amask;
    uint32_t nelem = vn + 1, bits = (32u >> vl) * nelem;
    if (vl == 3) { nelem = 4; bits = 16; }
    if (flg) addr = (addr + vs->tops_cur) & amask;
    if (mem == dc_vu1.mem) {                      /* native-kernel constant cache: qwords 218-220, 730-731, 1008-1023 */
        /* last qword written: addr + (n1 / wl) * cl + n1 % wl (CL > WL) <= addr + n1 * cl; else addr + n1 (no division;
         * a wrap past 1023 counts as reaching 1008) */
        const uint32_t n1 = (num ? num : 256) - 1, last = addr + (cl > wl ? n1 * cl : n1);
        kc_new(addr, last);
    }
    if (!num) num = 256;
    DC_STAT(dc_vu1_stats.unpack++);
    const uint8_t *src = (const uint8_t *)data;
    uint32_t bitpos = 0, srcbits = avail_words * 32;
    if (!vs->mode && vl != 3 && cl >= wl) {
        /* fast path (every mesh UNPACK of the game's Ninja draw: V4-32, V3-32 / V2-32 / V4-8 with MASK 0, STCYCL cl >= wl,
         * STMOD 0): element i -> addr + (i / wl) * cl + i % wl, elements read in order; per-format loops; same result
         * as the general loop below (tests/vu1/unpack_eq.c) */
        uint32_t have_n = num * bits <= srcbits ? num : srcbits / bits;   /* elements with full data */
        uint32_t idx = addr, j = 0;
        const uint32_t skip = cl - wl + 1;                                /* index step after the last element of a cycle */
#define UNPACK_NEXT() do { if (++j == wl) { j = 0; idx = (idx + skip) & amask; } else idx = (idx + 1) & amask; } while (0)
        if (masked && vs->mask) {                                          /* write mask: decoded per cycle position */
            uint8_t mk[4][4];
            for (int c = 0; c < 16; c++) mk[c >> 2][c & 3] = (vs->mask >> (2 * c)) & 3;
            const uint8_t *b = src;
            const uint32_t step = 4u >> vl;
            for (uint32_t i = 0; i < num; i++) {
                uint32_t *q = mem[idx].u, d[4] = { 0, 0, 0, 0 };
                if (i < have_n) {
                    for (uint32_t e = 0; e < nelem; e++, b += step) {
                        if (vl == 0) d[e] = b[0] | (b[1] << 8) | (b[2] << 16) | ((uint32_t)b[3] << 24);
                        else if (vl == 1) { uint32_t x = b[0] | (b[1] << 8); d[e] = usn ? x : (uint32_t)(int32_t)(int16_t)x; }
                        else d[e] = usn ? b[0] : (uint32_t)(int32_t)(int8_t)b[0];
                    }
                    if (vn == 0) d[1] = d[2] = d[3] = d[0];
                }
                const uint32_t jj = j > 3 ? 3 : j;
                for (int c = 0; c < 4; c++) {
                    const uint32_t m = mk[jj][c];
                    if (m == 0) q[c] = d[c];
                    else if (m == 1) q[c] = vs->row[c];
                    else if (m == 2) q[c] = vs->col[jj];
                }
                UNPACK_NEXT();
            }
            return;
        }
        uint32_t i = 0;                                                    /* MASK 0 / unmasked: data in every field */
        if (cl == wl || wl == 1) {
            /* constant stride: STCYCL n/n (every mesh V4-32: consecutive qwords) or n/1 (prelit: every cl-th); the index
             * advances by st per element, so the cycle position j plays no part; wrap at the end of data memory */
            const uint32_t st = cl == wl ? 1 : cl, nq = amask + 1;
            if (vl == 0 && vn == 3 && st == 1) {                           /* V4-32: block copy up to the wrap */
                const uint32_t *w = data;
                while (i < have_n) {
                    uint32_t run = have_n - i;
                    if (run > nq - idx) run = nq - idx;
                    qcopy(mem[idx].u, w, run);
                    i += run; w += 4 * run; idx = (idx + run) & amask;
                }
            } else {
                dc_vq_t *q = &mem[idx], *const end = mem + nq;
#define CS_NEXT() do { q += st; if (q >= end) q -= nq; } while (0)
                if (vl == 0) {
                    const uint32_t *w = data;
                    if (vn == 3) for (; i < have_n; i++, w += 4) { uint32_t *u = q->u; u[0] = w[0]; u[1] = w[1]; u[2] = w[2]; u[3] = w[3]; CS_NEXT(); }
                    else if (vn == 2) for (; i < have_n; i++, w += 3) { uint32_t *u = q->u; u[0] = w[0]; u[1] = w[1]; u[2] = w[2]; u[3] = 0; CS_NEXT(); }
                    else if (vn == 1) for (; i < have_n; i++, w += 2) { uint32_t *u = q->u; u[0] = w[0]; u[1] = w[1]; u[2] = 0; u[3] = 0; CS_NEXT(); }
                    else for (; i < have_n; i++, w++) { uint32_t *u = q->u; u[0] = u[1] = u[2] = u[3] = w[0]; CS_NEXT(); }
                } else if (vl == 2 && vn == 3) {                           /* V4-8 (vertex colours) */
                    const uint8_t *b = src;
                    if (usn) for (; i < have_n; i++, b += 4) { uint32_t *u = q->u; u[0] = b[0]; u[1] = b[1]; u[2] = b[2]; u[3] = b[3]; CS_NEXT(); }
                    else for (; i < have_n; i++, b += 4) {
                        uint32_t *u = q->u;
                        u[0] = (uint32_t)(int32_t)(int8_t)b[0]; u[1] = (uint32_t)(int32_t)(int8_t)b[1];
                        u[2] = (uint32_t)(int32_t)(int8_t)b[2]; u[3] = (uint32_t)(int32_t)(int8_t)b[3]; CS_NEXT();
                    }
                } else {                                                   /* 16-bit and other 8-bit formats */
                    const uint8_t *b = src;
                    const uint32_t step = 4u >> vl;
                    for (; i < have_n; i++) {
                        uint32_t d[4] = { 0, 0, 0, 0 };
                        for (uint32_t e = 0; e < nelem; e++, b += step) {
                            if (vl == 1) { uint32_t x = b[0] | (b[1] << 8); d[e] = usn ? x : (uint32_t)(int32_t)(int16_t)x; }
                            else d[e] = usn ? b[0] : (uint32_t)(int32_t)(int8_t)b[0];
                        }
                        if (vn == 0) d[1] = d[2] = d[3] = d[0];
                        uint32_t *u = q->u; u[0] = d[0]; u[1] = d[1]; u[2] = d[2]; u[3] = d[3];
                        CS_NEXT();
                    }
                }
                for (; i < num; i++) { uint32_t *u = q->u; u[0] = u[1] = u[2] = u[3] = 0; CS_NEXT(); }   /* short data */
#undef CS_NEXT
                return;
            }
        } else if (vl == 0) {
            const uint32_t *w = data;
            if (vn == 3) for (; i < have_n; i++, w += 4) { uint32_t *q = mem[idx].u; q[0] = w[0]; q[1] = w[1]; q[2] = w[2]; q[3] = w[3]; UNPACK_NEXT(); }
            else if (vn == 2) for (; i < have_n; i++, w += 3) { uint32_t *q = mem[idx].u; q[0] = w[0]; q[1] = w[1]; q[2] = w[2]; q[3] = 0; UNPACK_NEXT(); }
            else if (vn == 1) for (; i < have_n; i++, w += 2) { uint32_t *q = mem[idx].u; q[0] = w[0]; q[1] = w[1]; q[2] = 0; q[3] = 0; UNPACK_NEXT(); }
            else for (; i < have_n; i++, w++) { uint32_t *q = mem[idx].u; q[0] = q[1] = q[2] = q[3] = w[0]; UNPACK_NEXT(); }
        } else if (vl == 2 && vn == 3) {                                   /* V4-8 (vertex colours) */
            const uint8_t *b = src;
            if (usn) for (; i < have_n; i++, b += 4) { uint32_t *q = mem[idx].u; q[0] = b[0]; q[1] = b[1]; q[2] = b[2]; q[3] = b[3]; UNPACK_NEXT(); }
            else for (; i < have_n; i++, b += 4) {
                uint32_t *q = mem[idx].u;
                q[0] = (uint32_t)(int32_t)(int8_t)b[0]; q[1] = (uint32_t)(int32_t)(int8_t)b[1];
                q[2] = (uint32_t)(int32_t)(int8_t)b[2]; q[3] = (uint32_t)(int32_t)(int8_t)b[3]; UNPACK_NEXT();
            }
        } else {                                                           /* 16-bit and other 8-bit formats */
            const uint8_t *b = src;
            const uint32_t step = 4u >> vl;
            for (; i < have_n; i++) {
                uint32_t d[4] = { 0, 0, 0, 0 };
                for (uint32_t e = 0; e < nelem; e++, b += step) {
                    if (vl == 1) { uint32_t x = b[0] | (b[1] << 8); d[e] = usn ? x : (uint32_t)(int32_t)(int16_t)x; }
                    else d[e] = usn ? b[0] : (uint32_t)(int32_t)(int8_t)b[0];
                }
                if (vn == 0) d[1] = d[2] = d[3] = d[0];
                uint32_t *q = mem[idx].u; q[0] = d[0]; q[1] = d[1]; q[2] = d[2]; q[3] = d[3];
                UNPACK_NEXT();
            }
        }
        for (; i < num; i++) { uint32_t *q = mem[idx].u; q[0] = q[1] = q[2] = q[3] = 0; UNPACK_NEXT(); }   /* short data */
#undef UNPACK_NEXT
        return;
    }
    uint32_t g = 0, j = 0;                            /* g = i / wl, j = i % wl */
    for (uint32_t i = 0; i < num; i++, j = j + 1 == wl ? (g++, 0) : j + 1) {
        uint32_t dst = (addr + (cl >= wl ? g * cl + j : i)) & amask;
        uint32_t d[4] = { 0, 0, 0, 0 };
        int have = !(cl < wl && j >= cl);
        if (have && bitpos + bits <= srcbits) {
            uint32_t v[4] = { 0, 0, 0, 0 };
            if (vl == 3) {
                uint32_t p = src[bitpos / 8] | (src[bitpos / 8 + 1] << 8);
                v[0] = (p & 31) << 3; v[1] = ((p >> 5) & 31) << 3; v[2] = ((p >> 10) & 31) << 3; v[3] = (p >> 15) << 7;
            } else {
                for (uint32_t e = 0; e < nelem; e++) {
                    uint32_t o = bitpos / 8 + e * (4u >> vl), x;
                    if (vl == 0) x = src[o] | (src[o + 1] << 8) | (src[o + 2] << 16) | ((uint32_t)src[o + 3] << 24);
                    else if (vl == 1) { x = src[o] | (src[o + 1] << 8); if (!usn) x = (uint32_t)(int32_t)(int16_t)x; }
                    else { x = src[o]; if (!usn) x = (uint32_t)(int32_t)(int8_t)x; }
                    v[e] = x;
                }
                if (vn == 0) v[1] = v[2] = v[3] = v[0];
            }
            memcpy(d, v, sizeof(d));
            bitpos += bits;
        }
        if (vs->mode && have) {                       /* offset / difference modes add ROW */
            for (int c = 0; c < 4; c++) { d[c] += vs->row[c]; if (vs->mode == 2) vs->row[c] = d[c]; }
        }
        dc_vq_t *q = &mem[dst];
        uint32_t jj = j > 3 ? 3 : j;
        for (int c = 0; c < 4; c++) {
            uint32_t m = masked ? (vs->mask >> (2 * (4 * jj + c))) & 3 : 0;
            if (m == 0) q->u[c] = d[c];
            else if (m == 1) q->u[c] = vs->row[c];
            else if (m == 2) q->u[c] = vs->col[jj];
            /* m == 3: write-protect */
        }
    }
}

/* ---------------------------------------------------------------- VIF code dispatcher */
/* UNPACK (cmd >= 0x60): the mesh entry fast path, else unpack(); returns the words taken.  Inlined into dc_vu1_vifcode
 * and dc_vu1_vif1_run (the game's VIF1 path: no call into the general dispatcher per UNPACK) */
/* the mesh entry's stores (vif_unpack below; dc_vu1_vif1_run): element i of an UNPACK in the fast formats to addr + i * st,
 * n elements of format vl / vn from data, `last` = addr + (n - 1) * st <= 1023 */
static inline __attribute__((always_inline)) void unpack_fast(const uint32_t imm, const uint32_t *data, uint32_t n, const uint32_t vl,
                                                             const uint32_t vn, const uint32_t addr, const uint32_t st, const uint32_t last) {
    PROF_T0();
    SP_T(t12);
    kc_new(addr, last);
    DC_STAT(dc_vu1_stats.unpack++);
    uint32_t *q = dc_vu1.mem[addr].u;
    const uint32_t *w = data, sw = 4 * st;
    if (vl == 2) {                            /* V4-8 (prelit vertex colours): one word per element */
        typedef int8_t __attribute__((may_alias)) s8a;
        if (imm & 0x4000) {
            const uint8_t *b = (const uint8_t *)data;
            for (; n; n--, b += 4, q += sw) { const uint32_t a = b[0], c = b[1], d = b[2], e = b[3]; q[0] = a; q[1] = c; q[2] = d; q[3] = e; }
        } else {
            const s8a *b = (const s8a *)data;
            for (; n; n--, b += 4, q += sw) {
                const int32_t a = b[0], c = b[1], d = b[2], e = b[3];
                q[0] = (uint32_t)a; q[1] = (uint32_t)c; q[2] = (uint32_t)d; q[3] = (uint32_t)e;
            }
        }
    } else if (vl) {                          /* 16-bit fields (V2-16 uv, V3-16 normals of the scene) */
        typedef int16_t __attribute__((may_alias)) s16a;
        typedef uint16_t __attribute__((may_alias)) u16a;
        if (imm & 0x4000) {
            const u16a *h = (const u16a *)data;
            if (vn == 1) for (; n; n--, h += 2, q += sw) { const uint32_t a = h[0], b = h[1]; q[0] = a; q[1] = b; q[2] = 0; q[3] = 0; }
            else if (vn == 2) for (; n; n--, h += 3, q += sw) { const uint32_t a = h[0], b = h[1], c = h[2]; q[0] = a; q[1] = b; q[2] = c; q[3] = 0; }
            else for (; n; n--, h += 4, q += sw) { const uint32_t a = h[0], b = h[1], c = h[2], d = h[3]; q[0] = a; q[1] = b; q[2] = c; q[3] = d; }
        } else {
            const s16a *h = (const s16a *)data;
            if (vn == 1) for (; n; n--, h += 2, q += sw) { const int32_t a = h[0], b = h[1]; q[0] = (uint32_t)a; q[1] = (uint32_t)b; q[2] = 0; q[3] = 0; }
            else if (vn == 2) for (; n; n--, h += 3, q += sw) { const int32_t a = h[0], b = h[1], c = h[2]; q[0] = (uint32_t)a; q[1] = (uint32_t)b; q[2] = (uint32_t)c; q[3] = 0; }
            else for (; n; n--, h += 4, q += sw) { const int32_t a = h[0], b = h[1], c = h[2], d = h[3]; q[0] = (uint32_t)a; q[1] = (uint32_t)b; q[2] = (uint32_t)c; q[3] = (uint32_t)d; }
        }
    } else if (vn == 3) {
        if (st == 1) qcopy(q, w, n);
        else for (; n; n--, w += 4, q += sw) { const uint32_t a = w[0], b = w[1], c = w[2], d = w[3]; q[0] = a; q[1] = b; q[2] = c; q[3] = d; }
    } else {
#ifdef DC_VU_SH4
        /* V3 / V2 with FMOV.D pairs when the source is 8-byte aligned (V3: after one element in C when it
         * starts 4 bytes off; the scene's V2 streams are always 8-byte aligned, 86 % of its V3 elements) */
#ifdef DC_VU1N_XYCHECK
        uint32_t *const q0 = q; const uint32_t *const w0 = w, n0 = n;
#endif
        if (vn == 2) {
            if ((uintptr_t)w & 4) { const uint32_t a = w[0], b = w[1], c = w[2]; q[0] = a; q[1] = b; q[2] = c; q[3] = 0; n--; w += 3; q += sw; }
            if (n >= 2) { const uint32_t np = n >> 1; v3copy2(q, w, np, 4 * sw); w += 6 * np; q += 2 * sw * np; n &= 1; }
        } else if (!((uintptr_t)w & 4)) { v2copy(q, w, n, 4 * sw); w += 2 * n; q += sw * n; n = 0; }
#endif
        if (vn == 2) for (; n; n--, w += 3, q += sw) { const uint32_t a = w[0], b = w[1], c = w[2]; q[0] = a; q[1] = b; q[2] = c; q[3] = 0; }
        else for (; n; n--, w += 2, q += sw) { const uint32_t a = w[0], b = w[1]; q[0] = a; q[1] = b; q[2] = 0; q[3] = 0; }
#if defined(DC_VU_SH4) && defined(DC_VU1N_XYCHECK)
        for (uint32_t i = 0, e = vn + 1; i < n0; i++) {   /* every element against the source and lanes 0 */
            const uint32_t *u = q0 + i * sw, *x = w0 + i * e;
            dc_vu1_upck[0]++;
            if (u[0] != x[0] || u[1] != x[1] || u[2] != (e == 3 ? x[2] : 0u) || u[3]) dc_vu1_upck[1]++;
        }
#endif
    }
    SP_ACC(12, t12);
    PROF_ADD(2);
}
static inline __attribute__((always_inline)) int vif_unpack(uint32_t code, const uint32_t *data, uint32_t avail) {
    const uint32_t cmd = (code >> 24) & 0x7F, num = (code >> 16) & 0xFF, imm = code & 0xFFFF;
    {
        uint32_t vl = cmd & 3, vn = (cmd >> 2) & 3, n = num ? num : 256;
        if (vif.fast && (vl <= 1 ? vn : vl == 2 && vn == 3) && !((cmd & 0x10) && vif.mask)) {
            /* mesh entry (every V2 / V3 / V4-32, V2 / V3 / V4-16 and V4-8 UNPACK of the game's Ninja draw: STMOD 0, no write
             * mask in effect, STCYCL n/n or n/1 -- vif.fast / vif.st, kept by vif_cyc) with full data and no wrap past
             * qword 1023: unpack()'s stores without its setup -- element i to addr + i * st, missing lanes 0, 16-bit and
             * 8-bit fields sign- or (USN) zero-extended; same memory, stats and constant-cache test (tests/vu1/unpack_eq.c) */
            const uint32_t words = vl == 0 ? n * (vn + 1) : vl == 1 ? (n * (vn + 1) + 1) >> 1 : n, st = vif.st;
            uint32_t addr = imm & 0x3FF;
            if (imm & 0x8000) addr = (addr + vif.tops_cur) & 0x3FF;
            const uint32_t last = addr + (n - 1) * st;
            if (words <= avail && last <= 1023) {
                unpack_fast(imm, data, n, vl, vn, addr, st, last);
                return (int)words;
            }
        }
        const uint32_t cl = vif.cl, wl = vif.wl ? vif.wl : 1;
        uint32_t bits = vl == 3 ? 16 : (32u >> vl) * (vn + 1), reads = n;
        if (cl < wl) reads = (n / wl) * cl + ((n % wl) < cl ? (n % wl) : cl);
        uint32_t words = (reads * bits + 31) / 32;
        if (words > avail) words = avail;
        PROF_T0();
        SP_T(t12);
        unpack(&vif, dc_vu1.mem, 0x3FF, code, data, words);
        SP_ACC(12, t12);
        PROF_ADD(2);
        return (int)words;
    }
}
/* every other code dc_vu1_vifcode takes (cmd < 0x60); -1 = not taken (NOP, DIRECT*, unknown: the caller).  Inlined
 * into dc_vu1_vifcode and dc_vu1_vif1_run as vif_unpack */
static inline __attribute__((always_inline)) int vif_cmd(uint32_t code, const uint32_t *data, uint32_t avail) {
    const uint32_t cmd = (code >> 24) & 0x7F, num = (code >> 16) & 0xFF, imm = code & 0xFFFF;
    switch (cmd) {
    case 0x01: vif.cl = imm & 0xFF; vif.wl = (imm >> 8) & 0xFF; vif_cyc(); return 0;
    case 0x02: vif.offset = imm & 0x3FF; vif.dbf = 0; vif.tops_cur = vif.base; return 0;   /* OFFSET clears DBF, TOPS = BASE */
    case 0x03: vif.base = imm & 0x3FF; return 0;
    case 0x04: vif.itops = imm & 0x3FF; return 0;
    case 0x05: vif.mode = imm & 3; vif_cyc(); return 0;
    case 0x06: case 0x07: case 0x10: case 0x11: case 0x13: return 0;     /* MSKPATH3, MARK, FLUSHE, FLUSH, FLUSHA */
    case 0x14: case 0x15: start_program(imm); return 0;                   /* MSCAL, MSCALF */
    case 0x17: start_program(dc_vu1.tpc); return 0;                       /* MSCNT */
    case 0x20: if (avail < 1) return 0; vif.mask = data[0]; return 1;
    case 0x30: if (avail < 4) return 0; memcpy(vif.row, data, 16); return 4;
    case 0x31: if (avail < 4) return 0; memcpy(vif.col, data, 16); return 4;
    case 0x4A: {
        uint32_t n = (num ? num : 256) * 2;
        if (n > avail) n = avail & ~1u;
        mpg(imm, data, n);
        return (int)n;
    }
    default: return -1;                                                   /* NOP, DIRECT*, anything else: caller */
    }
}
int dc_vu1_vifcode(uint32_t code, const uint32_t *data, uint32_t avail) {
    TAIL_SYNC();
    if (((code >> 24) & 0x7F) >= 0x60) return vif_unpack(code, data, avail);
    return vif_cmd(code, data, avail);
}

/* VIF1 code run (dc_ps2hw.c vif_stream): every complete VIFcode in w[0..nwords) -- code and whole payload in the
 * packet -- in one call, each exactly as vif_stream's per-code path handles it: payload length from the caller's
 * snooped STCYCL (*cl / *wl, vif_payload_words), dc_vu1_vifcode with that many words, the same counters (vifcnt =
 * the HW report's per-command counts, *ubytes / *mbytes UNPACK / MPG payload bytes).  Stops before DIRECT / DIRECTHL,
 * before a code whose payload continues in the next packet, and before a code dc_vu1_vifcode does not take (NOP is
 * taken; the others have no side effect there): vif_stream's per-code path handles those.  Returns words consumed.
 * Saves vif_stream's per-code decode and the vif_payload_words / vif_dispatch / vu1_vifcode calls (tests/vu1/vif1run_eq.c). */
/* one code exactly as the run loop took every code before (0 = stop before it); the run loop below handles NOP, STCYCL and
 * the mesh entry's UNPACKs itself, with its counters summed locally (g67 DR: 9.1 ms per frame in this function, about
 * 60 % per-code overhead of ~10,700 codes per frame) */
static __attribute__((noinline)) uint32_t vif1_one(const uint32_t *w, const uint32_t left, unsigned *vifcnt, unsigned *ubytes,
                                                  unsigned *mbytes, uint32_t *cl, uint32_t *wl) {
    {
        const uint32_t code = w[0], cmd = (code >> 24) & 0x7F, num = (code >> 16) & 0xFF;
        uint32_t dw;
        if (cmd >= 0x60) {
            const uint32_t vl = cmd & 3, vn = (cmd >> 2) & 3, n = num ? num : 256, c = *cl, l = *wl ? *wl : 1;
            const uint32_t bits = vl == 3 ? 16 : (32u >> vl) * (vn + 1);
            uint32_t reads = n;
            if (c < l) reads = (n / l) * c + ((n % l) < c ? (n % l) : c);
            dw = (reads * bits + 31) / 32;
            if (dw >= left) return 0;
            vifcnt[0x60]++;
            vif_unpack(code, w + 1, dw);
            *ubytes += dw * 4;
        } else {
            if (cmd == 0x50 || cmd == 0x51) return 0;
            dw = cmd == 0x20 ? 1 : cmd == 0x30 || cmd == 0x31 ? 4 : cmd == 0x4A ? (num ? num : 256) * 2 : 0;
            if (dw >= left) return 0;
            if (vif_cmd(code, w + 1, dw) < 0 && cmd) return 0;
            vifcnt[cmd]++;
            if (cmd == 0x01) { *cl = code & 0xFF; *wl = (code >> 8) & 0xFF; }
            else if (cmd == 0x4A) *mbytes += dw * 4;
        }
        return 1 + dw;
    }
}
#if DC_VU1_NATIVE
/* ---------------------------------------------------------------- stream-direct batches (dc_sd.h, docs/VU1.md) */
#include "dc_sd.h"
#include "dc_nnmesh.h"
#include "dc_strip.h"
#include "dc_quad.h"
extern __typeof__(dc_quad_draw) dc_quad_draw __attribute__((weak));
extern __typeof__(dc_quads_draw) dc_quads_draw __attribute__((weak));
extern __typeof__(dc_quads_one) dc_quads_one __attribute__((weak));
int gs_pvr_prmode(uint32_t v) __attribute__((weak));     /* gs_pvr.c */
static uint32_t nm_tmp[13 + 12 * DC_NM1_VMAX] __attribute__((aligned(32)));   /* a strip record batch in the old path's form: codes or streams */
/* dc_vu1_progs index -> SD handler, looked up on the program's first match (sd_idx 1 once looked up) */
static dc_sd_fn sd_fn[DC_VU1_MAXPROG];
static uint8_t sd_idx[DC_VU1_MAXPROG];
static uint8_t sd_tb[DC_VU1_MAXPROG];                  /* 1: the handler is tail-blind (dc_vu1.h "Lazy register tail") */
static uint8_t sd_ms[DC_VU1_MAXPROG];                  /* the handler takes batches of several strips */
static uint8_t sd_rn[DC_VU1_MAXPROG];                  /* DC_STRIP_*: dc_strip_run runs the program's batches of a native mesh packet */
extern __typeof__(dc_strip_run) dc_strip_run __attribute__((weak));
extern __typeof__(dc_strip_recs) dc_strip_recs __attribute__((weak));
extern __typeof__(gs_pvr_mesh_regs) gs_pvr_mesh_regs __attribute__((weak));   /* gs_pvr.c */
extern __typeof__(dc_strip_plain) dc_strip_plain __attribute__((weak));
extern __typeof__(dc_skin_run) dc_skin_run __attribute__((weak));
static __attribute__((noinline)) dc_sd_fn sd_find(unsigned s) {
    sd_idx[s] = 1;
    if (&dc_sd_nprogs)
        for (unsigned k = 0; k < dc_sd_nprogs; k++) if (dc_sd_progs[k].key == dc_vu1_progs[s].key) {
            sd_fn[s] = dc_sd_progs[k].fn;
            sd_tb[s] = dc_sd_progs[k].key == 0x6acba9e3u || dc_sd_progs[k].key == 0xc515657bu;   /* dc_sd.c sd_nc */
            sd_ms[s] = sd_tb[s] || dc_sd_progs[k].key == 0xc7a466dau || dc_sd_progs[k].key == 0xd8dd38e2u;   /* sd_nc, sd_fast */
            sd_rn[s] = !dc_strip_run ? 0 : dc_sd_progs[k].key == 0x6acba9e3u ? DC_STRIP_NC : dc_sd_progs[k].key == 0xc7a466dau ? DC_STRIP_CLIP
                       : dc_sd_progs[k].key == 0x51e3322au ? DC_STRIP_SKIN2 : dc_sd_progs[k].key == 0x3c86d23cu ? DC_STRIP_SKIN1
                       : dc_sd_progs[k].key == 0x9e9caa29u ? DC_STRIP_SKIN2 | DC_STRIP_SKNC : dc_sd_progs[k].key == 0xa653623fu ? DC_STRIP_SKIN1 | DC_STRIP_SKNC
                       : dc_sd_progs[k].key == 0x45490daeu ? DC_STRIP_SKINC2 | DC_STRIP_SKNC : dc_sd_progs[k].key == 0x6d14ad84u ? DC_STRIP_SKINC1 | DC_STRIP_SKNC
                       : dc_sd_progs[k].key == 0xb434991bu ? DC_STRIP_SKIN1 | DC_STRIP_SKENV : dc_sd_progs[k].key == 0xaab5a9dau ? DC_STRIP_SKIN1 | DC_STRIP_SKENV | DC_STRIP_SKNC
                       : dc_sd_progs[k].key == 0x4aadfb89u ? DC_STRIP_SKIN2 | DC_STRIP_SKENV : dc_sd_progs[k].key == 0x7b733ce4u ? DC_STRIP_SKIN2 | DC_STRIP_SKENV | DC_STRIP_SKNC
                       : dc_sd_progs[k].key == 0x1a472631u ? DC_STRIP_SKINC2 : dc_sd_progs[k].key == 0xeb12b6d1u ? DC_STRIP_SKINC1
                       : dc_sd_progs[k].key == 0x404d6534u || dc_sd_progs[k].key == 0x641dc91du ? DC_STRIP_SKIN2 | DC_STRIP_ENV
                       : dc_sd_progs[k].key == 0x4428160bu || dc_sd_progs[k].key == 0x44c00b88u ? DC_STRIP_SKIN1 | DC_STRIP_ENV
                       : dc_sd_progs[k].key == 0xdb955cfau ? DC_STRIP_LIT | DC_STRIP_NC : dc_sd_progs[k].key == 0xfa46111fu ? DC_STRIP_LIT | DC_STRIP_NC | DC_STRIP_ITOF
                       : dc_sd_progs[k].key == 0x41493c4eu ? DC_STRIP_LIT | DC_STRIP_CLIP : dc_sd_progs[k].key == 0x5914e443u ? DC_STRIP_LIT | DC_STRIP_CLIP | DC_STRIP_ITOF
                       : dc_sd_progs[k].key == 0x7b747471u ? DC_STRIP_LIT | DC_STRIP_ENV | DC_STRIP_CLIP
                       : dc_sd_progs[k].key == 0x61ab6261u ? DC_STRIP_LIT | DC_STRIP_ENV | DC_STRIP_CLIP | DC_STRIP_ITOF
                       : dc_sd_progs[k].key == 0x3948d9adu ? DC_STRIP_LIT | DC_STRIP_ENV | DC_STRIP_NC
                       : dc_sd_progs[k].key == 0x45920168u ? DC_STRIP_LIT | DC_STRIP_ENV | DC_STRIP_NC | DC_STRIP_ITOF
                       : dc_sd_progs[k].key == 0x95a108bbu ? DC_STRIP_LIT | DC_STRIP_NC | DC_STRIP_TWO
                       : dc_sd_progs[k].key == 0xbca5ca92u ? DC_STRIP_LIT | DC_STRIP_NC | DC_STRIP_TWO | DC_STRIP_ENV
                       : dc_sd_progs[k].key == 0x03863a48u ? DC_STRIP_LIT | DC_STRIP_NC | DC_STRIP_TWO | DC_STRIP_ITOF
                       : dc_sd_progs[k].key == 0x1ff34e24u ? DC_STRIP_LIT | DC_STRIP_NC | DC_STRIP_TWO | DC_STRIP_ENV | DC_STRIP_ITOF
                       : dc_sd_progs[k].key == 0x82b9cf29u || dc_sd_progs[k].key == 0x7600187bu ? DC_STRIP_SKIN2 | DC_STRIP_TWO
                       : dc_sd_progs[k].key == 0xdc3bcfb6u || dc_sd_progs[k].key == 0xe06fa48au ? DC_STRIP_SKIN1 | DC_STRIP_TWO : 0;
            break;
        }
    return sd_fn[s];
}
/* UNPACK code c writes to TOP + k (relative, the game's form: one mask compare; else absolute) */
static inline int sd_at(const uint32_t c, const uint32_t k) {
    return (c & 0x83FF) == (0x8000 | k) || (!(c & 0x8000) && (c & 0x3FF) == ((vif.tops_cur + k) & 0x3FF));
}
/* a matched batch: the descriptor the handler gets, the handler, its program; out: NOPs (bit 31: shape S), payload words */
typedef struct { dc_sd_batch_t b; dc_sd_fn fn; uint32_t s, nz, pw; } sd_m_t;
typedef char sd_m_check[sizeof(void *) != 4 || (offsetof(sd_m_t, b.col) == 12 && offsetof(sd_m_t, b.n) == 20 && offsetof(sd_m_t, b.fmt) == 32
                         && offsetof(sd_m_t, nz) == 44 && offsetof(sd_m_t, pw) == 48) ? 1 : -1];   /* sd_sh4.s dc_sd_match_p */
/* [TOP, hi] (qwords) holds a constant the kernels cache (per code: the batch declined) */
static inline uint32_t sd_kc(const uint32_t top, const uint32_t hi) {   /* no branch (flycast: a block per branch) */
    return (uint32_t)(hi >= 218) & ((uint32_t)(top <= 219) | ((uint32_t)(top <= 731) & (uint32_t)(hi >= 730)) | (uint32_t)(hi >= 1008));
}
/* shape S (dc_sd.h) at p (the STCYCL 4/4): NOP*, V4-32 (num 2 + 3n) -> TOP with its payload qword-aligned (the header's
 * first halfword n), NOP*, MSCNT inside [p, e) -> the words through the MSCNT, m's b (but pc), nz (bit 31 set), pw;
 * 0 = no match */
static __attribute__((noinline)) uint32_t sd_match_s(const uint32_t *const p, const uint32_t *const e, sd_m_t *const m) {
    const uint32_t *u = p + 1;
    while (u < e && !(u[0] & 0x7F000000u)) u++;
    if (u >= e) return 0;
    const uint32_t top = vif.tops_cur, cu = u[0], num = (cu >> 16) & 0xFF;
    if (((cu >> 24) & 0x6F) != 0x6C || num < 5 || (num - 2) % 3 || !sd_at(cu, 0) || top + num > 1024
        || ((cu & 0x10000000u) && vif.mask) || sd_kc(top, top + num - 1)) return 0;
    const uint32_t n = (num - 2) / 3, *const d = u + 1;
    if (((uintptr_t)d & 15) || e - d <= 4 * (ptrdiff_t)num || (d[0] & 0xFFFF) != n) return 0;
    const uint32_t *q = d + 4 * num;                                   /* NOP*, MSCNT */
    while (q < e && !(q[0] & 0x7F000000u)) q++;
    if (q >= e || ((q[0] >> 24) & 0x7F) != 0x17) return 0;
    m->b = (dc_sd_batch_t){ d, d + 4, d + 8, NULL, NULL, n, top, 0, DC_SD_SHAPE_S };
    m->nz = 0x80000000u | (unsigned)((u - (p + 1)) + (q - (d + 4 * num))); m->pw = 4 * num;
    return (uint32_t)(q + 1 - p);
}
/* shape P / L (dc_sd.h) at p (the STCYCL 4/4, e - p >= 6): V4-32 n 2 -> TOP, STCYCL 3/1, V3-32 n -> TOP+2, V4-8 / V3-32 /
 * V3-16 n -> TOP+3, V2-16 / V2-32 n -> TOP+4, NOP*, MSCNT inside [p, e), no masked form under a write mask, the input
 * clear of the cached constants -> the words through the MSCNT, m's b.hdr tag pos col uv n top fmt, nz, pw; 0 = no
 * match, ~0 = p[1] not V4-32 n 2 (not P / L).  topm = TOP | (VIF MASK != 0) << 31.  dc_sd_match_p: this (weak), on
 * SH-4 sd_sh4.s's (the same checks; GCC 15's SH register allocation spilled most of this to the stack: b132 DR,
 * sd_try 16 ms per frame of self time) */
static __attribute__((noinline)) uint32_t sd_match_c(const uint32_t *p, const uint32_t *const e, sd_m_t *const m, const uint32_t topm) {
    const uint32_t top = topm & 0x3FF, c1 = p[1];
    if (((c1 >> 16) & 0x6FFF) != 0x6C02) return ~0u;
    if (e - p < 17) return 0;
    const uint32_t c2 = p[11];
    if (!sd_at(c1, 0) || (p[10] & 0x7FFFFFFFu) != 0x01000103u || ((c2 >> 16) & 0x6F00) != 0x6800 || !sd_at(c2, 2)) return 0;
    const uint32_t n = (c2 >> 16) & 0xFF, hi = top + 1 + 3 * n;        /* the last input qword */
    if (!n || hi > 1023 || sd_kc(top, hi)) return 0;
    m->b.n = n; m->b.top = top;
    const uint32_t *q = p + 12 + 3 * n;
    if (e - q < 3) return 0;
    uint32_t c = q[0], cm = c1 | c2 | c, fmt;
    if (!sd_at(c, 3)) return 0;
    m->b.col = q + 1;
    {
        const uint32_t k = (c >> 16) & 0x6FFF;
        if (k == (0x6E00 | n)) { fmt = (c & 0x4000) ? DC_SD_COL_USN : 0; q += 1 + n; }
        else if (k == (0x6800 | n)) { fmt = DC_SD_SHAPE_L; q += 1 + 3 * n; }
        else if (k == (0x6900 | n)) { fmt = DC_SD_SHAPE_L | DC_SD_N16 | ((c & 0x4000) ? DC_SD_N_USN : 0); q += 1 + ((3 * n + 1) >> 1); }
        else return 0;
    }
    if (e - q < 2) return 0;
    c = q[0]; cm |= c;
    if (!sd_at(c, 4)) return 0;
    m->b.uv = q + 1;
    {
        const uint32_t k = (c >> 16) & 0x6FFF;
        if (k == (0x6500 | n)) { fmt |= DC_SD_UV16 | ((c & 0x4000) ? DC_SD_UV_USN : 0); q += 1 + n; }
        else if (k == (0x6400 | n)) q += 1 + 2 * n;
        else return 0;
    }
    if ((cm & 0x10000000u) && (topm >> 31)) return 0;
    const uint32_t *r = q;
    while (r < e && !(r[0] & 0x7F000000u)) r++;
    if (r >= e || ((r[0] >> 24) & 0x7F) != 0x17) return 0;
    m->b.fmt = fmt; m->b.hdr = p + 2; m->b.tag = p + 6; m->b.pos = p + 12;
    m->nz = (unsigned)(r - q); m->pw = (unsigned)(q - p) - 6;          /* payload: [p, q) but its 6 codes */
    return (uint32_t)(r + 1 - p);
}
__attribute__((weak)) uint32_t dc_sd_match_p(const uint32_t *p, const uint32_t *e, sd_m_t *m, uint32_t topm) {
    return sd_match_c(p, e, m, topm);
}
/* Shape P memo: the game's layout (V4-8 colours, V2-16 uv: n words each; no NOP before the MSCNT) matched by word
 * compares against the codes of the last full match instead of the matcher (dc_sd_match_p: ~250 instructions and 16
 * memory operations per batch, b190p DR 2.2 ms per frame).  One entry per DBF state (TOP alternates between the two
 * buffers batch by batch); 64 bytes in all.  An entry holds the batch's six code words as matched (the three UNPACKs'
 * NUM fields cleared), topm, the layout's fmt and nmax: the n up to which the input stays clear of the cached
 * constants and of the memory end for this TOP (sd_kc fails from one hi up: hi >= 218 for TOP <= 219, 730 for TOP <=
 * 731, else 1008).  Hit: every word the matcher looks at equals the entry's but NUM, the same NUM n in the three
 * UNPACKs, 1 <= n <= nmax, the MSCNT right after the uv payload inside the packet: the matcher's result is a function
 * of exactly these, so it is the entry's with n.  Anything else (other formats, NOPs, masks, a short packet) is a miss:
 * the matcher runs (and refills the entry when the batch has the layout). */
typedef struct { uint32_t k1, k10, k2, kq, kuv, topm, nmax, fmt; } sd_pm_t;
static sd_pm_t sd_pm[2];
#ifndef DC_NOSTATS
static unsigned sd_pm_n[2];                            /* hits, misses (dc_vu1_report "VU1SD memo") */
#endif
#define SD_OPAQUE(v) __asm__("" : "+r"(v))             /* keeps a mask select a select (gcc would branch) */
static inline __attribute__((always_inline)) uint32_t sd_memo_p(const uint32_t *const p, const uint32_t *const e, sd_m_t *const m,
                                                                const uint32_t topm) {
    /* e - p >= 20 (the caller: 14 + 5n words through the MSCNT, n >= 1).  Two branches: the second stage's words lie
     * inside the packet once the first stage passed (r < e) */
    const sd_pm_t *const k = &sd_pm[vif.dbf & 1];
    const uint32_t c2 = p[11], n = (c2 >> 16) & 0xFF, nn = n << 16;
    const uint32_t *const q = p + 12 + 3 * n, *const u = q + 1 + n, *const r = u + 1 + n;
    uint32_t x = (p[1] ^ k->k1) | (p[10] ^ k->k10) | (c2 ^ nn ^ k->k2) | (topm ^ k->topm);
    SD_OPAQUE(x);
    x |= (uint32_t)(n - 1 >= k->nmax) | (uint32_t)(r >= e);
    if (__builtin_expect(x, 0)) return 0;
    x = (q[0] ^ nn ^ k->kq) | (u[0] ^ nn ^ k->kuv) | (((r[0] >> 24) & 0x7F) ^ 0x17);
    if (__builtin_expect(x, 0)) return 0;
    m->b.hdr = p + 2; m->b.tag = p + 6; m->b.pos = p + 12; m->b.col = q + 1; m->b.uv = u + 1;
    m->b.n = n; m->b.top = topm & 0x3FF; m->b.fmt = k->fmt;
    m->nz = 0; m->pw = (uint32_t)(r - p) - 6;
    const uint32_t k1 = (uint32_t)(r + 1 - p);
    if (!k1) __builtin_unreachable();                 /* (r >= p + 14: the caller's !k test folds away) */
    return k1;
}
/* after a full match k of p (shape P / L): the entry for this DBF state, when the batch has the memo's layout */
static __attribute__((noinline)) void sd_memo_fill(const uint32_t *const p, const sd_m_t *const m, const uint32_t topm) {
    const uint32_t top = topm & 0x3FF, f = m->b.fmt;
    if (m->nz | (f & (DC_SD_SHAPE_S | DC_SD_SHAPE_L)) | !(f & DC_SD_UV16)) return;
    sd_pm_t *const k = &sd_pm[vif.dbf & 1];
    const int32_t lim = top <= 219 ? 218 : top <= 731 ? 730 : 1008, room = lim - (int32_t)top - 2;   /* top + 1 + 3n < lim */
    const uint32_t nm = 0xFF00FFFFu;                                  /* the UNPACK code without NUM */
    k->k1 = p[1]; k->k10 = p[10]; k->k2 = p[11] & nm; k->kq = m->b.col[-1] & nm; k->kuv = m->b.uv[-1] & nm;
    k->topm = topm; k->fmt = f; k->nmax = room >= 3 ? (uint32_t)room / 3 : 0;
}
/* Shape S memo (skinned 51e3322a / 3c86d23c; b190p DR ~180 batches a frame through sd_memo_p's miss, dc_sd_match_p's
 * exit and sd_match_s's scans): as the shape P memo, one 20-byte entry per DBF state: the NOPs before the UNPACK (a)
 * and before the MSCNT (z) of the last full match, its V4-32 code without NUM, topm, and nummax, the NUM up to which
 * the input stays clear of the cached constants and the memory end for this TOP (TOP + NUM - 1 below sd_kc's limit).
 * Hit: the a words after the STCYCL are NOPs, the next is the entry's code with a NUM in 5 .. nummax, its payload
 * starts a qword and lies inside the packet with the z NOPs and the MSCNT, the header's n gives NUM = 2 + 3n: these
 * are sd_match_s's checks on the same words, so its result is rebuilt from them.  Programs whose last match was shape
 * S (sd_sf) try it first; a miss takes the old order (P memo, P matcher, sd_match_s) and refills. */
typedef struct { uint32_t cu, topm, nummax; uint8_t a, z, ok; } sd_sm_t;
static sd_sm_t sd_sm[2];
static uint8_t sd_sf[DC_VU1_MAXPROG];
#ifndef DC_NOSTATS
static unsigned sd_sm_n[2];                            /* hits, misses */
#endif
static inline __attribute__((always_inline)) uint32_t sd_memo_s(const uint32_t *const p, const uint32_t *const e, sd_m_t *const m,
                                                                const uint32_t topm) {
    const sd_sm_t *const k = &sd_sm[vif.dbf & 1];
    const uint32_t a = k->a, z = k->z;
    if (!k->ok | (e - p < (ptrdiff_t)(a + 2))) return 0;
    uint32_t x = 0;
    for (uint32_t i = 1; i <= a; i++) x |= p[i] & 0x7F000000u;
    const uint32_t cu = p[1 + a], num = (cu >> 16) & 0xFF;
    const uint32_t *const d = p + 2 + a, *const q = d + 4 * num;
    if (x | ((cu & 0xFF00FFFFu) ^ k->cu) | (topm ^ k->topm) | (uint32_t)(num < 5) | (uint32_t)(num > k->nummax)
        | (uint32_t)((uintptr_t)d & 15) | (uint32_t)(e - q <= (ptrdiff_t)z)) return 0;
    const uint32_t n = d[0] & 0xFFFF;
    x = (2 + 3 * n) ^ num;
    for (uint32_t i = 0; i < z; i++) x |= q[i] & 0x7F000000u;
    if (x | (((q[z] >> 24) & 0x7F) ^ 0x17)) return 0;
    m->b = (dc_sd_batch_t){ d, d + 4, d + 8, NULL, NULL, n, topm & 0x3FF, 0, DC_SD_SHAPE_S };
    m->nz = 0x80000000u | (a + z); m->pw = 4 * num;
    return (uint32_t)(q + z + 1 - p);
}
/* after sd_match_s matched p (k words): the entry for this DBF state */
static __attribute__((noinline)) void sd_memo_s_fill(const uint32_t *const p, const sd_m_t *const m, const uint32_t topm, const uint32_t k) {
    sd_sm_t *const s = &sd_sm[vif.dbf & 1];
    const uint32_t top = topm & 0x3FF, a = (uint32_t)(m->b.hdr - p) - 2, z = (m->nz & 0x7FFFFFFFu) - a;
    const int32_t lim = top <= 219 ? 218 : top <= 731 ? 730 : 1008, room = lim - (int32_t)top;    /* top + num - 1 < lim */
    s->ok = 0;
    if (a > 255 || z > 255 || p + 2 + a + m->pw + z + 1 != p + k) return;
    s->cu = m->b.hdr[-1] & 0xFF00FFFFu; s->topm = topm; s->nummax = room >= 5 ? (uint32_t)room : 0;
    s->a = (uint8_t)a; s->z = (uint8_t)z; s->ok = 1;
}
#ifdef DC_VU1_SDCHK
unsigned dc_vu1_sdchk[2];         /* tests (SH-4 sdview): matches compared, differing (dc_sd_match_p vs sd_match_c) */
#endif
/* p at a STCYCL 4/4 whose TPC program m->s has handler m->fn: the whole batch (dc_sd.h shape P / L or S) inside [p, e) and
 * taken by it -> the words through its MSCNT (m->nz NOPs, bit 31: shape S; m->pw UNPACK payload words), with the VIF /
 * VU1 state, TOPS / ITOP / DBF and the counters the per-code path leaves (the caller adds the loop's own: STCYCLs,
 * UNPACKs, NOPs, MSCNT, payload bytes, the snooped CL / WL: P 3 / 1, S 4 / 4); 0 = no match or declined: nothing changed.
 * Few branches (flycast: a block per branch, its first 3 memory ops 5 cycles each with the MMU); no ctx_check: an SD
 * handler runs no translated program (VU1CTX: where those run) */
/* a matched batch m (b but pc; fn, s) through its handler: 1 = taken, with TOPS / ITOP / DBF, CL / WL, the stride and
 * the VU1 counters as after the batch's MSCNT; 0 = declined, nothing changed */
static inline __attribute__((always_inline)) uint32_t sd_fpscr(void) {
#ifdef DC_VU_SH4
    uint32_t o; __asm__ volatile("sts fpscr,%0" : "=r"(o));
    return o;
#else
    return 1u | (1u << 18);
#endif
}
/* cnt 0: the caller counts the taken batch (dc_vu1_stats mscal / runs / native / unpack, dc_vu1_prog_calls) itself */
/* pre 0: the caller made the pre-handler checks below (dc_nnmesh_run: in its per-batch branch); fp = FPSCR before them */
static inline __attribute__((always_inline)) int sd_run_fp(sd_m_t *const m, const uint32_t cl, const uint32_t wl, const uint32_t st,
                                                           const uint32_t nu, const int cnt, const uint32_t fp, const int pre) {
    /* the rare cases around the handler call one branch each side: before, a pending tail the handler must see written
     * or an FPSCR that is not the VU mode; after, a declined batch or an FPSCR to put back */
    const uint32_t s = m->s;
    DC_TP_SYNC();
    if (pre) {
        const uint32_t fpv = fp | 1u | (1u << 18);
        if (__builtin_expect((uint32_t)((dc_vu1_tail != 0) & !sd_tb[s]) | (fp ^ fpv), 0)) {
            if ((dc_vu1_tail != 0) & !sd_tb[s]) tail_run();
            if (fp != fpv) (void)fpscr_enter();
        }
    }
    NOTE_SYNC();
    const uint32_t t0 = dc_vu1.tops, i0 = dc_vu1.itop;                 /* (a tail writes neither) */
    m->b.pc = dc_vu1.tpc & 0x7FF;
    dc_vu1.tops = m->b.top; dc_vu1.itop = vif.itops;                  /* MSCNT: start_program (the kernel reads TOPS) */
    dc_vu1_cur_prog = (uint16_t)s;
#if defined(DC_VU1_PROF) && defined(DC_VU_SH4)
    const uint64_t prun_ = timer_ns_gettime64(); pp_cur = pp_slot(s);
#endif
    run_fpscr = fp; in_run = 1;
    const int r = m->fn(&dc_vu1, &m->b);
    in_run = 0;
    if (__builtin_expect((uint32_t)(r >= 0) | (sd_fpscr() ^ fp), 0)) {
        fpscr_leave(fp);
        if (r >= 0) { dc_vu1.tops = t0; dc_vu1.itop = i0; return 0; }    /* declined */
    }
    vif.dbf ^= 1;
    vif.tops_cur = (vif.base + (vif.offset & -vif.dbf)) & 0x3FF;
    vif.cl = cl; vif.wl = wl; vif.fast = 1; vif.st = st;              /* vif_cyc with MODE 0 */
    if (cnt) {
        DC_STAT(dc_vu1_stats.mscal++; dc_vu1_stats.runs++; dc_vu1_stats.native++; dc_vu1_stats.unpack += nu); (void)nu;
        dc_vu1_prog_calls[s]++;
    }
#if defined(DC_VU1_PROF) && defined(DC_VU_SH4)
    { const uint64_t d_ = timer_ns_gettime64() - prun_; pp_cur->runs++; pp_cur->native++; pp_cur->ns += d_; dc_vu1_prof_ns[0] += d_; }
#endif
    return 1;
}
/* a single quad of d8dd38e2 as three streams, its program's init noted and its constants unchanged since: dc_quad.c, no init, no kernel.
 * (As one V4-32 UNPACK, shape S, its words are dc_quad_draw's input as they stand: what the game writes itself, vertex by vertex.) */
static __attribute__((noinline)) int sd_quad(const dc_sd_batch_t *const b) {
    if (b->fmt == DC_SD_SHAPE_S) return dc_quad_draw(&dc_vu1, b->hdr);
    uint32_t in[56] __attribute__((aligned(8)));
    const float *const uv = (const float *)b->uv;
    memcpy(in, b->hdr, 16); memcpy(in + 4, b->tag, 16);
    for (uint32_t i = 0, *w = in + 8; i < 4; i++, w += 12) {
        const uint32_t c = b->col[i];
        memcpy(w, b->pos + 3 * i, 12); w[3] = 0;
        if (b->fmt & DC_SD_COL_USN) { w[4] = c & 255; w[5] = c >> 8 & 255; w[6] = c >> 16 & 255; w[7] = c >> 24; }
        else { w[4] = (uint32_t)(int8_t)c; w[5] = (uint32_t)(int8_t)(c >> 8); w[6] = (uint32_t)(int8_t)(c >> 16); w[7] = (uint32_t)((int32_t)c >> 24); }
        memcpy(w + 8, uv + 2 * i, 8); w[10] = w[11] = 0;
    }
    return dc_quad_draw(&dc_vu1, in);
}
static __attribute__((noinline)) int sd_run(sd_m_t *const m, const uint32_t cl, const uint32_t wl, const uint32_t st, const uint32_t nu) {
    const uint32_t fp = sd_fpscr(), s = m->s;
    if ((dc_vu1_noted == 1) & (uint32_t)(m->b.n == 4) & !dc_vu1_cnew & (!(m->b.fmt & ~(uint32_t)DC_SD_COL_USN) | (m->b.fmt == DC_SD_SHAPE_S)) & (uint32_t)(fp == (fp | 1u | (1u << 18)))
        && dc_vu1_progs[s].key == 0xd8dd38e2u && dc_quad_draw) {
        TAIL_SYNC();
        if (sd_quad(&m->b)) {
            dc_vu1.tops = m->b.top; dc_vu1.itop = vif.itops; dc_vu1_cur_prog = (uint16_t)s;
            vif.dbf ^= 1; vif.tops_cur = (vif.base + (vif.offset & -vif.dbf)) & 0x3FF;
            vif.cl = cl; vif.wl = wl; vif.fast = 1; vif.st = st;      /* as sd_run_fp after a batch */
            DC_STAT(dc_vu1_stats.mscal++; dc_vu1_stats.runs++; dc_vu1_stats.native++; dc_vu1_stats.unpack += nu);
            dc_vu1_prog_calls[s]++;
            return 1;
        }
    }
    return sd_run_fp(m, cl, wl, st, nu, 1, fp, 1);
}
#ifdef DC_VU1_SDCHK
static sd_m_t sd_chk_m;                                   /* sd_match_c's result on the batch, and its k (sd_try's check) */
static uint32_t sd_chk_k;
#define SD_CHK(k, m) do { dc_vu1_sdchk[0]++;                                                                              \
    if ((k) != sd_chk_k || ((k) + 1 > 1 && (memcmp(&sd_chk_m.b, &(m)->b, offsetof(dc_sd_batch_t, pc)) || sd_chk_m.b.fmt != (m)->b.fmt \
                                       || sd_chk_m.nz != (m)->nz || sd_chk_m.pw != (m)->pw)))                                   \
        dc_vu1_sdchk[1]++; } while (0)
#else
#define SD_CHK(k, m) ((void)0)
#endif
/* sd_try past both memos: the matcher, then the batch (its own frame: sd_try's memo paths keep CL / WL / stride /
 * UNPACK count constant) */
static __attribute__((noinline)) uint32_t sd_try_miss(const uint32_t *p, const uint32_t *const e, sd_m_t *const m, const uint32_t topm) {
    uint32_t cl = 3, wl = 1, st = 3, nu = 4;                           /* P: CL / WL, stride, UNPACKs */
    uint32_t k = dc_sd_match_p(p, e, m, topm);
    if (k + 1 > 1) sd_memo_fill(p, m, topm);
    SD_CHK(k, m);
    if (__builtin_expect(k + 1 <= 1, 0)) {                             /* 0: no match; ~0: S (NOPs, one V4-32 UNPACK)? */
        if (!k || !(k = sd_match_s(p, e, m))) return 0;
        sd_memo_s_fill(p, m, topm, k); sd_sf[m->s] = 1;
        cl = 4; wl = 4; st = 1; nu = 1;
    }
    return sd_run(m, cl, wl, st, nu) ? k : 0;
}
#ifdef DC_VU1_SDCHK
#define SD_CHK_PRE() do { sd_chk_m = *m; sd_chk_k = sd_match_c(p, e, &sd_chk_m, topm); } while (0)
#else
#define SD_CHK_PRE() ((void)0)
#endif
uint32_t dc_sd_try_calls;   /* the "nnmesh:" report: match attempts, which a native mesh packet does not make */
static __attribute__((noinline)) uint32_t sd_try(const uint32_t *p, const uint32_t *const e, sd_m_t *const m) {
    DC_STAT(dc_sd_try_calls++);
    uint32_t bad = vif.mode | (uint32_t)(e - p < 6) | !dc_vu1_prog_calls[m->s];   /* first call: dc_vu1_run logs it */
    SD_OPAQUE(bad);
    const uint32_t topm = vif.tops_cur | (uint32_t)(vif.mask != 0) << 31;
    if (__builtin_expect(bad | (uint32_t)(e - p < 20), 0)) {           /* (under 20 words: no shape P memo hit) */
        if (bad) return 0;
        SD_CHK_PRE();
        goto miss;
    }
    SD_CHK_PRE();
    {
        const uint32_t k = sd_memo_p(p, e, m, topm);
        if (__builtin_expect(k != 0, 1)) {
            DC_STAT(sd_pm_n[0]++);
            SD_CHK(k, m);
            return sd_run(m, 3, 1, 3, 4) ? k : 0;                   /* P: CL / WL 3 / 1, stride 3, UNPACKs 4 */
        }
    }
miss:
    DC_STAT(sd_pm_n[1]++);
    if (__builtin_expect(sd_sf[m->s], 0)) {                            /* the program's batches are shape S */
        const uint32_t ks = sd_memo_s(p, e, m, topm);
        DC_STAT(sd_sm_n[!ks]++);
#ifdef DC_VU1_SDCHK
        if (ks) {
            sd_m_t ms = *m;
            const uint32_t kr = sd_match_s(p, e, &ms);
            dc_vu1_sdchk[0]++;
            if (kr != ks || memcmp(&ms.b, &m->b, offsetof(dc_sd_batch_t, pc)) || ms.b.fmt != m->b.fmt || ms.nz != m->nz || ms.pw != m->pw)
                dc_vu1_sdchk[1]++;
        }
#endif
        if (ks) return sd_run(m, 4, 4, 1, 1) ? ks : 0;               /* S: CL / WL 4 / 4, stride 1, one UNPACK */
    }
    return sd_try_miss(p, e, m, topm);
}
#endif
/* dc_vu1.h "Lazy register tail" in dc_vu1_vif1_run: a pending tail survives only NOPs and a STCYCL 4/4 (the
 * stream-direct attempt, which syncs unless the handler is tail-blind and taken); only a taken stream-direct batch
 * leaves one (kernels run through dc_vu1_run write their tail at once), so it is looked at on entry and after a
 * taken batch: the UNPACK loop and the program starts carry no test.  The codes left at a
 * packet's end are the next call's. */
static __attribute__((noinline)) void tail_peek(const uint32_t *q, const uint32_t *const e) {
    while (q < e && !(q[0] & 0x7F000000u)) q++;
#if DC_VU1_NATIVE
    if (q < e && ((q[0] & 0x7F00FFFFu) != 0x01000404u || !dc_vu1_native_on)) tail_run();
#else
    if (q < e) tail_run();
#endif
}
#if DC_VU1_NATIVE                 /* (the next code a STCYCL 4/4 or none: tail_peek would keep the tail; no call) */
#define TAIL_PEEK(q) do { if (__builtin_expect(dc_vu1_tail != 0, 0)                                                      \
                              && !((q) >= e || (((q)[0] & 0x7F00FFFFu) == 0x01000404u && dc_vu1_native_on))) tail_peek(q, e); } while (0)
#else
#define TAIL_PEEK(q) do { if (__builtin_expect(dc_vu1_tail != 0, 0)) tail_peek(q, e); } while (0)
#endif
#if DC_VU1_NATIVE
/* dc_nnmesh.h: a native mesh packet, with dc_vu1_vif1_run's contract for the VIF1 codes it stands for: per strip
 * STCYCL 4/4, UNPACK V4-32 2 -> TOP (header {n, 0, 0, n * 208}, GIF tag), STCYCL 3/1, the three stream UNPACKs, MSCNT,
 * and a last STCYCL 4/4.  A batch's streams go to TPC's program's handler (dc_sd.h) in place.  What the program change
 * decides (handler, first run) is looked up when it changes, MODE once (no handler writes the VIF state); TOP's range,
 * the cached constants and sd_run's pre-handler checks are one word per batch.  A handler gets a batch of several strips
 * only when sd_ms says it takes the strip starts (dc_sd_bound.starts); anything else runs strip by strip (nm_split), and
 * a strip no handler takes runs as those VIF codes (nm_codes).  6acba9e3 (sd_rn): batches of one TA strip batch
 * run together (dc_strip_run); a batch it stops at goes to the handler, the next one asks it again. */
dc_sd_bound_t dc_sd_bound;
dc_nnmesh_stats_t dc_nnmesh_stats;
/* n -> {header qword, GIF tag qword} of a strip or batch of n vertices, as the exporter wrote them */
#define NM_HT(n) { (n), 0, 0, (n) * 208u, 0x8000u | (n), 0x300E4000u, 0x412u, 0 }
static const uint32_t nm_ht[DC_NM1_VMAX + 1][8] __attribute__((aligned(32))) = {
    NM_HT(0), NM_HT(1), NM_HT(2), NM_HT(3), NM_HT(4), NM_HT(5), NM_HT(6), NM_HT(7), NM_HT(8), NM_HT(9), NM_HT(10), NM_HT(11), NM_HT(12), NM_HT(13),
    NM_HT(14), NM_HT(15), NM_HT(16), NM_HT(17), NM_HT(18), NM_HT(19), NM_HT(20), NM_HT(21), NM_HT(22), NM_HT(23), NM_HT(24), NM_HT(25), NM_HT(26) };
typedef struct { unsigned *vifcnt, *ubytes, *mbytes; uint32_t *cl, *wl; } nm_ctx_t;
static inline uint32_t nm_colw(const uint32_t n, const uint32_t fmt) { return !(fmt & DC_SD_SHAPE_L) ? n : (fmt & DC_SD_N16) ? (3 * n + 1) >> 1 : 3 * n; }
static inline uint32_t nm_uvw(const uint32_t n, const uint32_t fmt) { return (fmt & DC_SD_UV16) ? n : 2 * n; }
/* one strip as VIF1 codes: the STCYCL 4/4 consumed here (no second attempt with the handler), the UNPACKs relative to
 * TOPS (the game's packets name the same TOP absolutely), the next strip's STCYCL 4/4 at the end */
static __attribute__((noinline)) void nm_codes(const dc_sd_batch_t *const b, const nm_ctx_t *const x) {
    static uint32_t c[24 + 8 * DC_NM1_VMAX] __attribute__((aligned(16)));
    const uint32_t n = b->n, f = b->fmt, k = n << 16 | 0x8000u;
    uint32_t *d = c + 3;                                               /* (the header qword-aligned, as in the exporter's packets) */
    dc_sd_bound.t = 0; dc_sd_bound.starts = 0;                         /* (kernels the codes start take their input from VU memory) */
    TAIL_SYNC();
    if (4 != vif.cl || 4 != vif.wl) { vif.cl = 4; vif.wl = 4; vif_cyc(); }
    *x->cl = 4; *x->wl = 4; x->vifcnt[0x01]++;
    *d++ = 0x6C028000u; memcpy(d, b->hdr, 16); memcpy(d + 4, b->tag, 16); d += 8;
    *d++ = 0x01000103u;
    *d++ = 0x78000002u | k; memcpy(d, b->pos, 12 * n); d += 3 * n;
    *d++ = ((f & DC_SD_SHAPE_L) ? (f & DC_SD_N16) ? 0x79000003u : 0x78000003u : 0x7E004003u) | k; memcpy(d, b->col, 4 * nm_colw(n, f)); d += nm_colw(n, f);
    *d++ = ((f & DC_SD_UV16) ? 0x75000004u : 0x74000004u) | k; memcpy(d, b->uv, 4 * nm_uvw(n, f)); d += nm_uvw(n, f);
    *d++ = 0x17000000u; *d++ = 0x01000404u;
    dc_vu1_vif1_run(c + 3, (uint32_t)(d - (c + 3)), x->vifcnt, x->ubytes, x->mbytes, x->cl, x->wl);
    DC_STAT(dc_nnmesh_stats.codes++);
}
/* TPC's program and its handler (0: none, or its first run, which dc_vu1_run logs) */
static inline __attribute__((always_inline)) uint32_t nm_prog(sd_m_t *const m) {
    const uint32_t s = prog_at(dc_vu1.tpc);
    dc_sd_fn f = 0;
    m->fn = 0;
    if (s < DC_VU1_MAXPROG && ((f = sd_fn[s]) || (!sd_idx[s] && (f = sd_find(s)))) && dc_vu1_prog_calls[s]) { m->fn = f; m->s = s; }
    return s;
}
/* n DC_NM1_LIT records as b's streams, in nm_tmp */
static void nm_lit(dc_sd_batch_t *const b, const uint32_t *const rec, const uint32_t n, const uint32_t lf) {
    dc_nnmesh_raw_lit(nm_tmp, rec, n, lf);
    b->pos = nm_tmp; b->col = nm_tmp + 3 * n; b->uv = b->col + nm_colw(n, lf);
}
/* the batch m->b (n vertices, its strip starts) one strip at a time, a strip its handler declines as VIF codes; lit: its DC_NM1_LIT records
 * (format lf) or NULL, m->b's streams in nm_tmp written again for each strip */
static __attribute__((noinline)) void nm_split(sd_m_t *const m, const uint32_t starts, const uint32_t *const lit, const uint32_t lf, const nm_ctx_t *const x) {
    const dc_sd_batch_t b = m->b;
    const dc_nnmesh_pk_t *const t = dc_sd_bound.t;
    const uint32_t uw = (b.fmt & DC_SD_UV16) ? 1 : 2;
    DC_STAT(dc_nnmesh_stats.split += starts != 0);
    for (uint32_t i = 0; i < b.n;) {
        const uint32_t st = starts >> i >> 1;                          /* the starts after this one */
        const uint32_t n = st ? 1u + (uint32_t)__builtin_ctz(st) : b.n - i;
        const uint32_t *const h = nm_ht[n];
        m->b.hdr = h; m->b.tag = h + 4; m->b.n = n; m->b.top = vif.tops_cur;
        if (lit) nm_lit(&m->b, lit + 6 * i, n, lf);
        else { m->b.pos = b.pos + 3 * i; m->b.col = b.col + i; m->b.uv = b.uv + uw * i; }
        const uint32_t hi = m->b.top + 1 + 3 * n;
        int r = 0;
        nm_prog(m);
        if (m->fn && hi <= 1023 && !sd_kc(m->b.top, hi)) {
            dc_sd_bound.t = t; dc_sd_bound.starts = 0;                                     /* (t: a sphere round the whole batch) */
            r = sd_run(m, 4, 4, 1, 4);
        }
        if (!r) nm_codes(&m->b, x);
        i += n;
    }
}
/* a strip of n vertices of a skinned part as the exporter's codes: STCYCL 4/4, NOP, NOP, UNPACK V4-32 to TOP, MSCNT */
static void nm_skin_codes(const dc_nm1_part_t *const p, const dc_nm1_ev_t *e, const uint32_t n, const uint32_t one, const uint32_t color, const nm_ctx_t *const x) {
    uint32_t *const c = nm_tmp, *d = c + 12;
    const dc_nm1_sk_t *const u = dc_nm1_verts(p, color);
    c[0] = 0x01000404u; c[1] = c[2] = 0; c[3] = 0x6C000000u | (2 + 3 * n) << 16 | (vif.tops_cur & 0x3FF); memcpy(c + 4, nm_ht[n], 32);
    for (uint32_t i = 0; i < n; i++, e++, d += 12) {
        float *const f = (float *)d;
        const dc_nm1_run_t *q = dc_nm1_runs(p);
        uint32_t k = e->o / 24u;
        const dc_nm1_sk_t *const r = u + k;
        while (k >= q->n) k -= q++->n;
        const uint32_t b = 4u * q->b, a = 4u * q->a;
        f[0] = r->p[0]; f[1] = r->p[1]; f[2] = r->p[2]; f[3] = (float)r->w * (1.0f / 65535.0f);
        f[4] = (float)r->n[0] * (1.0f / 32767.0f); f[5] = (float)r->n[1] * (1.0f / 32767.0f); f[6] = (float)r->n[2] * (1.0f / 32767.0f); f[7] = 1.0f;
        f[8] = (float)e->uv[0] * (1.0f / 2048.0f); f[9] = (float)e->uv[1] * (1.0f / 2048.0f); d[10] = b; d[11] = a;
        if (color) { const uint32_t c = dc_nm1_sk_col(r), h = (c >> 1 & 0x7F7F7F7Fu) + (c & 0x01010101u); d[4] = h >> 16 & 255; d[5] = h >> 8 & 255; d[6] = h & 255; d[7] = h >> 24; }
        if (one) { d[3] = b; f[10] = 1.0f; f[11] = 1.0f; }   /* uv 1 1 (a653623f: 1 / w = Q x the first 1; 4428160b sets that word itself, pc 111) */
    }
    *d++ = 0x17000000u;
    dc_vu1_vif1_run(c, (uint32_t)(d - c), x->vifcnt, x->ubytes, x->mbytes, x->cl, x->wl);
}
/* the skinned programs with a second layer are in two parts, a batch resumes in the second: s is that one or the first, which is loaded too */
static int nm_two(const uint32_t s, const uint32_t one) {
    static const uint32_t part1[2][2] = { { 0x404d6534u, 0x4428160bu }, { 0x82b9cf29u, 0xdc3bcfb6u } };
    const uint32_t f = prog_at(2), k = one ? DC_STRIP_SKIN1 : DC_STRIP_SKIN2, u = sd_rn[s] == (k | DC_STRIP_TWO);
    return (u || sd_rn[s] == (k | DC_STRIP_ENV)) && f < DC_VU1_MAXPROG && dc_vu1_progs[f].key == part1[u][one != 0];
}
uint32_t dc_skin_mesh, dc_skin_more; float dc_skin_uvmax[2];
static __attribute__((noinline)) uint32_t nm_skin(const uint32_t *w, const uint32_t nwords, const nm_ctx_t *const x) {
    const dc_nm1_t *const h = (const dc_nm1_t *)w;
    const uint32_t one = h->fmt & DC_NM1_BONE1, color = h->fmt & DC_NM1_TA;
    const uint32_t plain = color ? one ? DC_STRIP_SKINC1 : DC_STRIP_SKINC2 : one ? DC_STRIP_SKIN1 : DC_STRIP_SKIN2;
    const dc_nm1_part_t *p = (const dc_nm1_part_t *)(h + 1);
    uint32_t ask, over = 0;                                       /* over: batches of the next parts that a run took too */
    dc_skin_mesh = 0; dc_skin_uvmax[0] = h->grid[2]; dc_skin_uvmax[1] = h->grid[3];
    DC_STAT(dc_nnmesh_stats.packets++; dc_nnmesh_stats.batches += h->nb);
    for (uint32_t np = w[5]; np; np--, p = (const dc_nm1_part_t *)((const uint32_t *)p + p->words)) {
    const uint32_t *const ns = (const uint32_t *)(p + 1), nb = p->nb;
    const dc_nm1_ev_t *r = (const dc_nm1_ev_t *)(dc_nm1_verts(p, color) + p->nu);
    if (over >= nb) { over -= nb; continue; }
    uint32_t i = 0;
    ask = (uint32_t)!over | dc_skin_mesh >> 2; dc_skin_mesh &= 3;           /* (0: a run ended before its part did, and not for want of room) */
    for (; over; over--) r += ns[i++] >> 26;
    while (i < nb) {
        sd_m_t m;
        const uint32_t s = nm_prog(&m), top = vif.tops_cur;
        if (ask & (uint32_t)(m.fn != 0) && ((sd_rn[s] & ~(uint32_t)(DC_STRIP_SKNC | DC_STRIP_SKENV)) == plain || (!color && nm_two(s, one))) && dc_skin_run && dc_vu1_native_on && !vif.mode && !vif.mask) {
            const uint32_t tb[2] = { (vif.base + (vif.offset & -vif.dbf)) & 0x3FF, (vif.base + (vif.offset & -(vif.dbf ^ 1))) & 0x3FF };
            uint32_t c = 0;
            if ((dc_vu1_tail != 0) & !sd_tb[s]) { tail_run(); dc_skin_mesh = 0; }
            const uint32_t fp = sd_fpscr();
            dc_vu1_cur_prog = (uint16_t)s; dc_skin_more = np - 1;
            if (tb[0] == top && fp == (fp | 1u | (1u << 18)) && (c = dc_skin_run(&dc_vu1, sd_rn[s], ns + i, nb - i, w[4], r, tb, p))) {
                dc_vu1.itop = vif.itops;
                vif.dbf ^= c & 1; vif.tops_cur = tb[c & 1];
                vif.cl = 4; vif.wl = 4; vif.fast = 1; vif.st = 1;
                *x->cl = 4; *x->wl = 4;
                DC_STAT(dc_vu1_prog_calls[s] += c; dc_vu1_stats.mscal += c; dc_vu1_stats.runs += c; dc_vu1_stats.native += c; dc_vu1_stats.unpack += c; x->vifcnt[0x17] += c);
                if (c > nb - i) { over = c - (nb - i); i = nb; }
                else for (; c; c--) r += ns[i++] >> 26;
                ask = 0;
                continue;
            }
        }
        ask = 1; dc_skin_mesh = 0;
        for (uint32_t n = ns[i] >> 26, st = ns[i] & 0x3FFFFFFu, j = 0, e; j < n; j = e, st &= st - 1) {
            e = st ? (uint32_t)__builtin_ctz(st) : n;
            nm_skin_codes(p, r, e - j, one, color, x);
            r += e - j;
        }
        i++;
    }
    }
    return nwords;
}
/* the packet from batch t on, its records at p */
static __attribute__((noinline)) uint32_t nm_rest(const uint32_t *w, uint32_t nwords, const dc_nnmesh_pk_t *t, const uint32_t *p, unsigned *vifcnt, unsigned *ubytes, unsigned *mbytes, uint32_t *cl, uint32_t *wl) {
    const dc_nm1_t *const h = (const dc_nm1_t *)w;
    const dc_nnmesh_pk_t *const te = dc_nm1_batches(h) + h->nb;
    const uint32_t rec = h->fmt & (DC_NM1_TA | DC_NM1_LIT), lit = h->fmt & DC_NM1_LIT, fmt = h->fmt & DC_NM1_FMT, on = (dc_vu1_native_on != 0) & (vif.mode == 0) & (vif.mask == 0), uw = (fmt & DC_SD_UV16) ? 1 : 2;
    const nm_ctx_t x = { vifcnt, ubytes, mbytes, cl, wl };
    sd_m_t m;
    uint32_t *const raw = nm_tmp;              /* a batch's records as streams, for the handlers */
    uint32_t ls = ~0u, sm = 0, nt = 0, nc = 0;       /* nt - nc: taken batches of program m.s not yet counted */
    dc_sd_bound.grid = h->grid;
    m.fn = 0; m.s = 0; m.b.fmt = fmt;
    const uint32_t rfmt = on & (uint32_t)((fmt == (DC_SD_UV16 | DC_SD_COL_USN)) | (lit != 0));
    const uint32_t fam = !lit ? 0 : fmt & DC_SD_N16 ? DC_STRIP_LIT | DC_STRIP_ITOF : DC_STRIP_LIT;   /* the programs for these records (dc_strip.h) */
    uint32_t ask = 1;
    /* the taken batches' VU1 counters once per packet, dc_vu1_prog_calls before anything that may read it */
#define NM_TCOUNT() do { dc_vu1_prog_calls[m.s] += nt - nc; nc = nt; } while (0)
    for (; t < te; t++) {
        const uint32_t n = t->ns >> 26, starts = t->ns & 0x3FFFFFFu, top = vif.tops_cur, hi = top + 1 + 3 * n, s = prog_at(dc_vu1.tpc);
        const uint32_t *const hd = nm_ht[n], cw = (fmt & DC_SD_SHAPE_L) ? nm_colw(n, fmt) : n;
        const uint32_t fp = sd_fpscr(), fpv = fp | 1u | (1u << 18);
        const uint32_t cond = (uint32_t)(hi <= 1023) & !sd_kc(top, hi) & on;
        if (__builtin_expect((uint32_t)(s != ls) & rfmt, 0)) { NM_TCOUNT(); m.s = 0; ls = nm_prog(&m); sm = sd_ms[m.s] ? 0 : ~0u; }   /* (as below) */
        if (__builtin_expect((lit != 0) & (uint32_t)(dc_vu1_tail != 0) & !sd_tb[m.s], 0)) tail_run();
        const uint32_t pre = (uint32_t)((dc_vu1_tail == 0) | sd_tb[m.s]) & (uint32_t)(fp == fpv);   /* (m.s: s when s == ls, m.fn) */
        if (ask & rfmt & (uint32_t)(rec != 0) & (uint32_t)(s == ls) & (uint32_t)(m.fn != 0) & (uint32_t)((sd_rn[m.s] != 0) & ((sd_rn[m.s] & (DC_STRIP_LIT | DC_STRIP_ITOF)) == fam)) & pre) {
            const uint32_t tb[2] = { (vif.base + (vif.offset & -vif.dbf)) & 0x3FF, (vif.base + (vif.offset & -(vif.dbf ^ 1))) & 0x3FF };
            uint32_t c = 0;
            ask = 0; dc_vu1_cur_prog = (uint16_t)s;
            if (tb[0] == top && (c = dc_strip_run(&dc_vu1, sd_rn[m.s], h, t, (uint32_t)(te - t), &p, tb))) {
                dc_vu1.itop = vif.itops;
                vif.dbf ^= c & 1; vif.tops_cur = tb[c & 1];
                vif.cl = 4; vif.wl = 4; vif.fast = 1; vif.st = 1;     /* as sd_run_fp after a batch */
                nt += c; t += c - 1;
                continue;
            }
        }
        ask = 1;
        m.b.hdr = hd; m.b.tag = hd + 4; m.b.pos = p; m.b.col = p + 3 * n; m.b.uv = p + 3 * n + cw; m.b.n = n; m.b.top = top;
        const uint32_t *const lr = lit ? p : NULL;
        p = m.b.uv + uw * n;
        if (lit) { p = lr + 6 * n; nm_lit(&m.b, lr, n, h->fmt); }
        else if (rec) { dc_nnmesh_raw(raw, m.b.pos, n); m.b.pos = raw; m.b.col = raw + 3 * n; m.b.uv = raw + 4 * n; }
        dc_sd_bound.t = t; dc_sd_bound.starts = starts;
        if (__builtin_expect(!((uint32_t)(s == ls) & (uint32_t)(m.fn != 0) & cond & pre & (uint32_t)((starts & sm) == 0)), 0)) {
            if (s != ls) { NM_TCOUNT(); m.s = 0; ls = nm_prog(&m); sm = sd_ms[m.s] ? 0 : ~0u; }   /* TPC's program changed: its handler */
            if (!((uint32_t)(m.fn != 0) & cond & (uint32_t)((starts & sm) == 0))) goto split;
            if ((dc_vu1_tail != 0) & !sd_tb[m.s]) tail_run();             /* sd_run's pre-handler checks */
            if (fp != fpv) (void)fpscr_enter();
        }
        if (__builtin_expect(sd_run_fp(&m, 4, 4, 1, 4, 0, fp, 0) != 0, 1)) { nt++; continue; }
        if (!starts) { nm_codes(&m.b, &x); ls = ~0u; continue; }          /* declined: not asked again */
    split:
        NM_TCOUNT();
        if (on) nm_split(&m, starts, lr, h->fmt, &x);
        else {                                                            /* natives off, MODE set: every strip as codes */
            const dc_sd_batch_t b = m.b;
            for (uint32_t i = 0; i < b.n; i += m.b.n) {
                const uint32_t c = starts >> i >> 1;
                m.b.n = c ? 1u + (uint32_t)__builtin_ctz(c) : b.n - i;
                m.b.hdr = nm_ht[m.b.n]; m.b.tag = m.b.hdr + 4; m.b.pos = b.pos + 3 * i; m.b.col = b.col + i; m.b.uv = b.uv + uw * i;
                if (lit) nm_lit(&m.b, lr + 6 * i, m.b.n, h->fmt);
                nm_codes(&m.b, &x);
            }
        }
        m.fn = 0; ls = ~0u;                                               /* (the program may have changed) */
    }
    NM_TCOUNT();
#undef NM_TCOUNT
    dc_sd_bound.t = 0; dc_sd_bound.starts = 0;
    *cl = 4; *wl = 4;                                                     /* the packet's last STCYCL 4/4 */
    DC_STAT(dc_vu1_stats.mscal += nt; dc_vu1_stats.runs += nt; dc_vu1_stats.native += nt; dc_vu1_stats.unpack += 4 * nt);
    DC_STAT(vifcnt[0x01] += 2 * nt; vifcnt[0x60] += 4 * nt; vifcnt[0x17] += nt; *ubytes += 4 * nwords);
    return nwords;
}
uint32_t dc_nnmesh_run(const uint32_t *w, uint32_t nwords, unsigned *vifcnt, unsigned *ubytes, unsigned *mbytes, uint32_t *cl, uint32_t *wl) {
    const dc_nm1_t *const h = (const dc_nm1_t *)w;
    if (h->fmt & DC_NM1_SKIN) { const nm_ctx_t y = { vifcnt, ubytes, mbytes, cl, wl }; return nm_skin(w, nwords, &y); }
    const dc_nnmesh_pk_t *const t = dc_nm1_batches(h);
    const uint32_t *p = (const uint32_t *)(t + h->nb), nb = h->nb, fmt = h->fmt, s = prog_at(dc_vu1.tpc), fp = sd_fpscr();
    uint32_t c = 0;
    DC_STAT(dc_nnmesh_stats.packets++; dc_nnmesh_stats.batches += nb);
    /* nearly every rigid mesh: its program's init is noted, the strips take all its batches */
    if ((dc_vu1_noted != 0) & (uint32_t)(s < DC_VU1_MAXPROG) & (uint32_t)((vif.mode | vif.mask) == 0) & (uint32_t)((fmt & (DC_NM1_TA | DC_NM1_LIT)) != 0) & (uint32_t)(fp == (fp | 1u | (1u << 18)))) {
        uint32_t rn = dc_vu1_glue.lr;
        if (dc_vu1_glue.rs != s && (rn = sd_rn[s])) { dc_vu1_glue.rs = (uint16_t)s; dc_vu1_glue.lr = (uint8_t)rn; }   /* (0: not looked up yet, or none) */
        const uint32_t fam = !(fmt & DC_NM1_LIT) ? 0 : fmt & DC_SD_N16 ? DC_STRIP_LIT | DC_STRIP_ITOF : DC_STRIP_LIT;
        const uint32_t tb[2] = { (vif.base + (vif.offset & -vif.dbf)) & 0x3FF, (vif.base + (vif.offset & -(vif.dbf ^ 1))) & 0x3FF };
        if (rn && (rn & (DC_STRIP_LIT | DC_STRIP_ITOF)) == fam && tb[0] == vif.tops_cur) {
            dc_vu1_cur_prog = (uint16_t)s;
            if ((rn == DC_STRIP_CLIP) | (rn == DC_STRIP_NC)) c = dc_strip_plain(&dc_vu1, rn, h, &p, tb);
            else if ((rn & (DC_STRIP_LIT | DC_STRIP_TWO | DC_STRIP_LAYER2)) == DC_STRIP_LIT) c = dc_strip_lit(&dc_vu1, rn, h, tb);
            if (c < nb) { const uint32_t tc[2] = { tb[c & 1], tb[~c & 1] }; c += dc_strip_run(&dc_vu1, rn, h, t + c, nb - c, &p, tc); }
            if (c) {
                dc_vu1.itop = vif.itops;
                vif.dbf ^= c & 1; vif.tops_cur = tb[c & 1];
                vif.cl = 4; vif.wl = 4; vif.fast = 1; vif.st = 1;     /* as sd_run_fp after a batch */
                *cl = 4; *wl = 4;
                DC_STAT(dc_vu1_prog_calls[s] += c; dc_vu1_stats.mscal += c; dc_vu1_stats.runs += c; dc_vu1_stats.native += c; dc_vu1_stats.unpack += 4 * c;
                        vifcnt[0x01] += 2 * c; vifcnt[0x60] += 4 * c; vifcnt[0x17] += c);
                if (c == nb) { DC_STAT(*ubytes += 4 * nwords); return nwords; }
            }
        }
    }
    return nm_rest(w, nwords, t + c, p, vifcnt, ubytes, mbytes, cl, wl);
}
uint32_t dc_nnmesh_next(const uint32_t *w, uint32_t nwords, unsigned *vifcnt, unsigned *ubytes, unsigned *mbytes, uint32_t *cl, uint32_t *wl) {
    const dc_nm1_t *const h = (const dc_nm1_t *)w;
    const uint32_t fmt = h->fmt, nb = h->nb, s = dc_vu1_glue.cur_prog, rn = dc_vu1_glue.lr, fp = sd_fpscr();
    const uint32_t fam = !(fmt & DC_NM1_LIT) ? 0 : fmt & DC_SD_N16 ? DC_STRIP_LIT | DC_STRIP_ITOF : DC_STRIP_LIT;
    if ((fmt & DC_NM1_SKIN) | (uint32_t)((fmt & (DC_NM1_LIT | DC_NM1_TA)) == 0) | (uint32_t)(dc_vu1_glue.rs != s) | (uint32_t)(rn == 0) | ((rn & (DC_STRIP_LIT | DC_STRIP_ITOF)) ^ fam)
        | (uint32_t)(dc_vu1_noted == 0) | dc_vu1_cnew | (uint32_t)(dc_vu1_tail != 0) | vif.mode | vif.mask | vif.base | (vif.offset ^ 0x200) | (uint32_t)(fp != (fp | 1u | (1u << 18)))) return 0;
    const dc_nnmesh_pk_t *const t = dc_nm1_batches(h);
    const uint32_t *p = (const uint32_t *)(t + nb);
    static const uint32_t tb[2] = { 0x200, 0 };                   /* the init took the batch at 0 */
    uint32_t c = dc_strip_rec(&dc_vu1, rn, h, &p, tb);
    if (__builtin_expect((uint32_t)(c < nb) & (uint32_t)(fam == 0), 0)) { const uint32_t tc[2] = { tb[c & 1], tb[~c & 1] }; c += dc_strip_run(&dc_vu1, rn, h, t + c, nb - c, &p, tc); }
    dc_vu1.itop = vif.itops;
    vif.dbf = ~c & 1; vif.tops_cur = tb[c & 1];
    vif.cl = 4; vif.wl = 4; vif.fast = 1; vif.st = 1; *cl = 4; *wl = 4;
    DC_STAT(dc_nnmesh_stats.packets++; dc_nnmesh_stats.batches += nb; dc_vu1_prog_calls[s] += c; dc_vu1_stats.mscal += c; dc_vu1_stats.runs += c; dc_vu1_stats.native += c; dc_vu1_stats.unpack += 4 * c;
            vifcnt[0x01] += 2 * c; vifcnt[0x60] += 4 * c; vifcnt[0x17] += c; if (c == nb) *ubytes += 4 * nwords);
    if (__builtin_expect(c < nb, 0)) nm_rest(w, nwords, t + c, p, vifcnt, ubytes, mbytes, cl, wl);
    return 1;
}
/* n meshes of a GP_MESHES_CODE tag, their entries at e */
void dc_nnmesh_many(const uint32_t *e, uint32_t n, unsigned *vifcnt, unsigned *ubytes, unsigned *mbytes, uint32_t *cl, uint32_t *wl) {
    static const uint32_t tb[2] = { 0x200, 0 };
    while (n) {
        const uint32_t s = dc_vu1_glue.cur_prog, rn = dc_vu1_glue.lr, fp = sd_fpscr();
        if (((rn == DC_STRIP_CLIP) | (rn == DC_STRIP_NC)) & !((uint32_t)(dc_vu1_glue.rs != s) | (uint32_t)(dc_vu1_noted == 0) | dc_vu1_cnew | (uint32_t)(dc_vu1_tail != 0)
            | vif.mode | vif.mask | vif.base | (vif.offset ^ 0x200) | (uint32_t)(fp != (fp | 1u | (1u << 18))))) {      /* as dc_nnmesh_next */
            const uint32_t *q = e, *p; uint32_t c, d;
            const dc_nm1_t *h = NULL;
            d = dc_strip_recs(&dc_vu1, rn, &e, n, tb, &c, &h, &p);
            uint32_t last = 0, t = c == ~0u ? 0 : c;
            for (uint32_t i = 0; i < d; i++) {
                const dc_nm1_t *const g = (const dc_nm1_t *)(uintptr_t)q[1];
                last = g->nb; q = gp_mesh_next(q);
                DC_STAT(dc_nnmesh_stats.packets++; dc_nnmesh_stats.batches += last; *ubytes += 4 * g->nwords; t += last);
            }
            if (c != ~0u) {
                const dc_nnmesh_pk_t *const b = dc_nm1_batches(h);
                const uint32_t tc[2] = { tb[c & 1], tb[~c & 1] }, x = dc_strip_run(&dc_vu1, rn, h, b + c, h->nb - c, &p, tc);
                last = c += x;
                DC_STAT(dc_nnmesh_stats.packets++; dc_nnmesh_stats.batches += h->nb; t += x; if (c == h->nb) *ubytes += 4 * h->nwords);
            }
            if (d | (uint32_t)(c != ~0u)) {
                dc_vu1.itop = vif.itops;
                vif.dbf = ~last & 1; vif.tops_cur = tb[last & 1];
                vif.cl = 4; vif.wl = 4; vif.fast = 1; vif.st = 1; *cl = 4; *wl = 4;
                DC_STAT(dc_vu1_prog_calls[s] += t; dc_vu1_stats.mscal += t; dc_vu1_stats.runs += t; dc_vu1_stats.native += t; dc_vu1_stats.unpack += 4 * t; vifcnt[0x01] += 2 * t; vifcnt[0x60] += 4 * t; vifcnt[0x17] += t);
                (void)t;
                if (c != ~0u) {
                    d++;
                    if (c < h->nb) nm_rest((const uint32_t *)h, h->nwords, dc_nm1_batches(h) + c, p, vifcnt, ubytes, mbytes, cl, wl);
                }
                n -= d;
                continue;
            }
        }
        const uint32_t *const w = (const uint32_t *)(uintptr_t)e[1], nw = w[1];      /* one by one: a lit mesh, another program than before, another target */
        e = gs_pvr_mesh_regs(e); n--;
        if (dc_nnmesh_next(w, nw, vifcnt, ubytes, mbytes, cl, wl)) continue;
        DC_STAT(vifcnt[0x03]++; vifcnt[0x02]++; vifcnt[0x14]++);
        if (dc_nnmesh_call(w, nw, vifcnt, ubytes, mbytes, cl, wl, 0)) continue;
        dc_vu1_call(0);
        dc_nnmesh_run(w, nw, vifcnt, ubytes, mbytes, cl, wl);
    }
}
void dc_nnmesh_report(void) {
    const dc_nnmesh_stats_t *const s = &dc_nnmesh_stats;
    printf("nnmesh: native packets %lu, batches %lu; run strip by strip %lu, strips as VIF codes %lu; sd_try calls %lu\n", (unsigned long)s->packets,
           (unsigned long)s->batches, (unsigned long)s->split, (unsigned long)s->codes, (unsigned long)dc_sd_try_calls);
}
#endif
/* The matrix at 508-511 was written.  Its floats are the SH-4's: an overflow or 0 x infinity in the game's code leaves an infinity or a NaN, which the EE and the VU do not have.  A sphere
 * test with a NaN is false, so the strips would be taken as inside and NaN positions sent to the TA.  Such a matrix is replaced by one with every vertex behind the eye (0 0 0 -1):
 * its mesh does not show, whichever path draws it.  Once a matrix, by the sum of its squares; the game's values are below 1e12 */
static inline __attribute__((always_inline)) void mvp_check(dc_vq_t *const m) {
    float s = 0.0f;
#ifdef __sh__
    const float *p = m->f;
    for (int i = 0; i < 4; i++) {
        register float x __asm__("fr0"), y __asm__("fr1"), z __asm__("fr2"), w __asm__("fr3");
        __asm__("fmov.s @%4+,%0\n\tfmov.s @%4+,%1\n\tfmov.s @%4+,%2\n\tfmov.s @%4+,%3\n\tfipr fv0,fv0" : "=&f"(x), "=&f"(y), "=&f"(z), "=&f"(w), "+&r"(p) : "m"(*(const float (*)[16])m->f));
        s += w;
    }
#else
    for (int i = 0; i < 16; i++) s += m->f[i] * m->f[i];
#endif
    union { float f; uint32_t u; } b = { s };
    if (__builtin_expect(b.u < 0x7149F2CAu, 1)) return;           /* 1e30, on the bits: also a NaN, of either sign, is above */
    memset(m, 0, 64);
    m[3].f[3] = -1.0f;
#ifndef DC_NOSTATS
    static uint32_t bad;
    if (++bad <= 4 || (bad & 1023) == 0) printf("VU1-GUARD matrix not finite, mesh dropped #%lu\n", (unsigned long)bad);
#endif
}
/* n quadwords to VU memory from addr, inside it: unpack_fast's V4-32 with STCYCL n/n; written, and the constants' generation, only when a
 * value changed (the game sends a mesh its light, fog and matrix again for every material); what a noted init read is kept (nu) */
static __attribute__((noinline)) void put_const(const uint32_t addr, const uint32_t *s, uint32_t n) {   /* one copy: two callers a mesh */
    dc_vq_t *d = &dc_vu1.mem[addr];
    uint32_t x, k = n;
    DC_STAT(dc_vu1_stats.unpack++);
    __builtin_prefetch(s + 8);                                    /* (the packet's next line: it is read here for the first time) */
    do {                                                          /* mostly the first one differs (a matrix) */
        x = ((d->u[0] ^ s[0]) | (d->u[1] ^ s[1])) | ((d->u[2] ^ s[2]) | (d->u[3] ^ s[3]));
        s += 4; d++;
    } while (!x && --k);
    if (!x) return;
    s -= 4 * (n - k + 1); d -= n - k + 1;
    /* kc_hit and kc_gen in one, without branches. HIT: [addr, addr + n - 1] meets [lo, hi] */
    x = addr + n - 1;
#define HIT(lo, hi) ((uint32_t)(x - (lo) < n + ((hi) - (lo))))
    const uint32_t g = HIT(218, 221) | HIT(496, 503) | HIT(506, 511) | HIT(730, 731) | HIT(1008, 1023);
    const uint32_t m508 = HIT(508, 511), step = (uint32_t)(addr >= 508) & (uint32_t)(x <= 511) ? DC_KGEN_MAT : g;   /* (g is 1 there) */
    dc_vq_t *o = NULL;
    if ((dc_vu1_noted != 0) & g) {
        if (dc_vu1_glue.undo_n + n > NOTE_UNDO) note_run();
        else o = &nu.q[dc_vu1_glue.undo_n];
    }
#undef HIT
    if (o) {
        uint32_t *at = &nu.a[dc_vu1_glue.undo_n];
        dc_vu1_glue.undo_n += n; x = addr; k = n;
        do *at++ = x++; while (--k);
#ifdef __sh__
        __asm__ __volatile__(                                     /* the old words to o, the new ones into their place */
            "fschg\n"
            "1: fmov @%0+,dr0\n   fmov @%0+,dr2\n   fmov @%1+,dr4\n   add #16,%2\n   fmov @%1+,dr6\n   dt %3\n"
            "   fmov dr2,@-%1\n   fmov dr6,@-%2\n   fmov dr0,@-%1\n   add #16,%1\n   fmov dr4,@-%2\n   bf.s 1b\n   add #16,%2\n"
            "fschg" : "+r"(s), "+r"(d), "+r"(o), "+r"(n) : : "fr0", "fr1", "fr2", "fr3", "fr4", "fr5", "fr6", "fr7", "t", "memory");
#else
        do { *o++ = *d; memcpy(d++, s, 16); s += 4; } while (--n);
#endif
    } else {
#ifdef __sh__
        __asm__ __volatile__(
            "fschg\n"
            "1: fmov @%0+,dr0\n   add #16,%1\n   fmov @%0+,dr2\n   dt %2\n   fmov dr2,@-%1\n   fmov dr0,@-%1\n   bf.s 1b\n   add #16,%1\n"
            "fschg" : "+r"(s), "+r"(d), "+r"(n) : : "fr0", "fr1", "fr2", "fr3", "t", "memory");
#else
        do { memcpy(d++, s, 16); s += 4; } while (--n);
#endif
    }
    if (m508) mvp_check(&dc_vu1.mem[508]);
    dc_vu1_kgen += step; dc_vu1_cnew |= g;
}
#if DC_VU1_NATIVE
static const uint8_t note_pc[7] = { 24, 34, 33, 47, 34, 36, 23 };  /* the kinds' batch entries (TPC after the init) */
static uint8_t note_k[DC_VU1_MAXPROG];                /* 0: not looked up; 1: its init runs; kind + 2 */
static __attribute__((noinline)) uint32_t note_find(const uint32_t s) {   /* another program than the last one's.  0: none, or one that has not run yet */
    if (s >= DC_VU1_MAXPROG || !dc_vu1_native_on || !dc_vu1_prog_calls[s]) return 0;
    const int k = note_k[s] ? note_k[s] - 2 : dc_vu1n_init_kind && dc_strip_run && gs_pvr_prmode ? dc_vu1n_init_kind(dc_vu1_progs[s].key) : -1;
    dc_vu1_glue.ls = (uint16_t)s;
    return dc_vu1_glue.lk = note_k[s] = (uint8_t)(k + 2);
}
/* MSCAL 0 of a program the strips draw: the PRMODE packet at 504 goes to the GS, the rest is noted.  0: not one of those, nothing done */
static uint32_t note_init(void) {
    const uint32_t s = prog_at(0);
    const uint32_t k = dc_vu1_glue.ls == s ? dc_vu1_glue.lk : note_find(s);
    dc_vq_t *const m = dc_vu1.mem;
    if ((uint32_t)(k < 2) | (uint32_t)(dc_vu1_native_on == 0) | ((m[504].u[0] ^ 0x8001u) & 0xFFFFu) | ((m[504].u[1] ^ 0x10000000u) & 0xFC004000u) | (m[504].u[2] ^ 0xEu) | ((m[505].u[2] ^ 0x1Bu) & 0xFFu)) return 0;
    const uint32_t kind = k - 2;
    if (kind != 5 && !gs_pvr_prmode(m[505].u[0])) return 0;       /* (5: the batches send it) */
    dc_vu1.tops = vif.tops_cur; dc_vu1.itop = vif.itops;          /* start_program */
    vif.dbf ^= 1; vif.tops_cur = (vif.base + (vif.dbf ? vif.offset : 0)) & 0x3FF;
    DC_STAT(dc_vu1_stats.mscal++; dc_vu1_stats.runs++; dc_vu1_stats.native++; dc_vu1_stats.xgkick++);
    DC_STAT(dc_vu1_prog_calls[s]++);                              /* (not its first call: note_find) */
    dc_vu1_cur_prog = (uint16_t)s;
    if ((kind != 3) & (kind != 5)) m[221].u[0] = (uint32_t)(kind != 2) & (uint32_t)(kind != 6);
    if (kind == 4) memcpy(dc_vu1.vf[28], &m[218], 32);            /* at once: other programs read VF28 / VF29 from before their init (note_eq.c live) */
    dc_vu1.tpc = note_pc[kind];          /* what is read of it without its registers */
    if ((ng.gen ^ dc_vu1_kgen) | (ng.kind ^ kind)) { ng.gen = dc_vu1_kgen += DC_KGEN_MAT; ng.kind = kind; }
    dc_vu1_noted = kind + 1; dc_vu1_cnew = 0; dc_vu1_glue.undo_n = 0;
    return 1;
}
static __attribute__((noinline)) void note_run(void) {
    const uint32_t k = dc_vu1_noted - 1, pc = dc_vu1.tpc;
    const uint32_t un = dc_vu1_glue.undo_n;
    note_lost += dc_vu1_cnew;
    dc_vu1_noted = 0; dc_vu1_glue.undo_n = 0;
    for (uint32_t i = un; i--;) {                                 /* (newest first: the oldest value stays; word by word: a copy of 16 bytes is a call of memcpy) */
        uint32_t *const x = dc_vu1.mem[nu.a[i]].u, *const y = nu.q[i].u;
        for (int j = 0; j < 4; j++) { const uint32_t p = x[j], q = y[j]; x[j] = q; y[j] = p; }
    }
    if (un) dc_vu1_kgen++;                                        /* (nothing kept from the present constants is taken for these, or the other way round) */
    const uint32_t fp = fpscr_enter();
    dc_vu1n_init_regs(&dc_vu1, (int)k);
    fpscr_leave(fp);
    dc_vu1.tpc = pc;
    if (pc != note_pc[k] && k != 3 && k != 5) {                             /* batches ran since: what dc_strip_run and dc_skin_run leave */
        memcpy(dc_vu1.vf[16], &dc_vu1.mem[506], 16);
        dc_vu1.vi[6] = 506; dc_vu1.vi[7] = dc_vu1.tops & 0xFFFF; dc_vu1.i = 255.0f;
    }
    for (uint32_t i = 0; i < un; i++) dc_vu1.mem[nu.a[i]] = nu.q[i];     /* the present ones again */
    if (un) dc_vu1_kgen++;
}
#else
static inline uint32_t note_init(void) { return 0; }
static void note_run(void) { dc_vu1_noted = 0; }
#endif
#if DC_VU1_NATIVE
/* dc_vu1_call(0) and dc_nnmesh_run of the mesh in the same tag as one piece: BASE, OFFSET, DBF, TOP and the program are known behind the call.  0: nothing done (skinned, another program than the
 * last mesh's, a tail, MODE or MASK set, a kind that is not the common ones ...): the two calls.  rec: only the matrices are others than the last mesh's
 * (GP_CALL_NEXTM), dc_strip_rec as in dc_nnmesh_next.  Leaves what they leave (tests/vu1/call_eq.sh) */
uint32_t dc_nnmesh_call(const uint32_t *w, const uint32_t nwords, unsigned *vifcnt, unsigned *ubytes, unsigned *mbytes, uint32_t *cl, uint32_t *wl, const uint32_t rec) {
    const dc_nm1_t *const h = (const dc_nm1_t *)w;
    const uint32_t fmt = h->fmt, nb = h->nb, s = dc_vu1_glue.ls, rn = dc_vu1_glue.lr, kind = dc_vu1_glue.lk - 2u, fp = sd_fpscr();
    dc_vq_t *const q = &dc_vu1.mem[504];
    const uint32_t fam = (fmt & DC_NM1_LIT) ? (fmt & DC_SD_N16 ? DC_STRIP_LIT | DC_STRIP_ITOF : DC_STRIP_LIT) : 0;
    if ((uint32_t)(((0u - pm[0].a) & 0x7FF) >= pm[0].n) | (pm[0].idx ^ s) | (dc_vu1_glue.rs ^ s) | (uint32_t)(s >= DC_VU1_MAXPROG) | (uint32_t)(kind > 4) | (uint32_t)(rn == 0) | ((rn & (DC_STRIP_LIT | DC_STRIP_ITOF)) ^ fam)
        | (fmt & DC_NM1_SKIN) | (uint32_t)((fmt & (DC_NM1_TA | DC_NM1_LIT)) == 0) | (uint32_t)(dc_vu1_tail != 0) | (uint32_t)(dc_vu1_native_on == 0) | vif.mode | vif.mask
        | ((q[0].u[0] ^ 0x8001u) & 0xFFFFu) | ((q[0].u[1] ^ 0x10000000u) & 0xFC004000u) | (q[0].u[2] ^ 0xEu) | ((q[1].u[2] ^ 0x1Bu) & 0xFFu) | (uint32_t)(fp != (fp | 1u | (1u << 18)))) return 0;
    if (!gs_pvr_prmode(q[1].u[0])) return 0;
    /* the call: note_init's, BASE 0, OFFSET 0x200 */
    const uint32_t it = vif.itops;
    vif.base = 0; vif.offset = 0x200;
    dc_vu1_cur_prog = (uint16_t)s;
    if (kind != 3) dc_vu1.mem[221].u[0] = kind != 2;
    if (kind == 4) memcpy(dc_vu1.vf[28], &dc_vu1.mem[218], 32);   /* (as note_init) */
    dc_vu1.tops = 0; dc_vu1.itop = it; dc_vu1.tpc = note_pc[kind];
    if ((ng.gen ^ dc_vu1_kgen) | (ng.kind ^ kind)) { ng.gen = dc_vu1_kgen += DC_KGEN_MAT; ng.kind = kind; }
    dc_vu1_noted = kind + 1; dc_vu1_cnew = 0; dc_vu1_glue.undo_n = 0;
    vif.dbf = 1; vif.tops_cur = 0x200;
    DC_STAT(dc_vu1_stats.mscal++; dc_vu1_stats.runs++; dc_vu1_stats.native++; dc_vu1_stats.xgkick++; dc_vu1_prog_calls[s]++; dc_nnmesh_stats.packets++; dc_nnmesh_stats.batches += nb);
    /* the mesh: dc_nnmesh_run's */
    static const uint32_t tb[3] = { 0x200, 0, 0x200 };
    const dc_nnmesh_pk_t *const t = dc_nm1_batches(h);
    const uint32_t *p = (const uint32_t *)(t + nb);
    uint32_t c = 0;
    if (rec) c = dc_strip_rec(&dc_vu1, rn, h, &p, tb);
    else if ((rn == DC_STRIP_CLIP) | (rn == DC_STRIP_NC)) c = dc_strip_plain(&dc_vu1, rn, h, &p, tb);
    else if ((rn & (DC_STRIP_LIT | DC_STRIP_TWO | DC_STRIP_LAYER2)) == DC_STRIP_LIT) c = dc_strip_lit(&dc_vu1, rn, h, tb);
    if ((c < nb) & (uint32_t)((rec == 0) | (fam == 0))) c += dc_strip_run(&dc_vu1, rn, h, t + c, nb - c, &p, &tb[c & 1]);
    if (c | rec) {
        dc_vu1.itop = it;
        vif.dbf = ~c & 1; vif.tops_cur = tb[c & 1];
        vif.cl = 4; vif.wl = 4; vif.fast = 1; vif.st = 1;
        *cl = 4; *wl = 4;
        DC_STAT(dc_vu1_prog_calls[s] += c; dc_vu1_stats.mscal += c; dc_vu1_stats.runs += c; dc_vu1_stats.native += c; dc_vu1_stats.unpack += 4 * c;
                vifcnt[0x01] += 2 * c; vifcnt[0x60] += 4 * c; vifcnt[0x17] += c; if (c == nb) *ubytes += 4 * nwords);
        if (c == nb) return 1;
    }
    nm_rest(w, nwords, t + c, p, vifcnt, ubytes, mbytes, cl, wl);
    return 1;
}
/* dc_particle.c's packet: matrix to 508, program start, 4 vertices to TOP, MSCNT.  A quad dc_quad_draw does not take: its codes one by one */
static __attribute__((noinline)) uint32_t quad_packet(const uint32_t *w, uint32_t *cl, uint32_t *wl) {
    if ((w[1] | w[2] | w[23] | w[25] | w[26] | w[85] | w[86] | w[87]) | (w[3] ^ 0x6C0401FCu) | (w[20] ^ 0x03000000u) | (w[21] ^ 0x02000200u) | (w[22] ^ 0x14000000u)
        | (w[24] ^ 0x01000404u) | (w[27] ^ 0x6C0E0200u) | (w[84] ^ 0x17000000u) | vif.mode | vif.mask) return DC_PKT_NO;
    const uint32_t s = prog_at(0), fp = sd_fpscr();
    if (s >= DC_VU1_MAXPROG || dc_vu1_progs[s].key != 0xd8dd38e2u || fp != (fp | 1u | (1u << 18))) return DC_PKT_NO;
    TAIL_SYNC();
    vif.cl = vif.wl = 4; vif.fast = 1; vif.st = 1; *cl = *wl = 4;
    put_const(508, w + 4, 4);
    vif.base = vif.tops_cur = 0; vif.offset = 0x200; vif.dbf = 0;
    if (!note_init()) start_program(0);
    if (dc_vu1_noted == 1 && vif.tops_cur == 0x200 && dc_quad_draw(&dc_vu1, w + 28)) {
        dc_vu1.tops = vif.tops_cur; dc_vu1.itop = vif.itops;      /* start_program */
        vif.dbf ^= 1; vif.tops_cur = 0;
        dc_vu1_prog_calls[s]++;
        DC_STAT(dc_vu1_stats.mscal++; dc_vu1_stats.runs++; dc_vu1_stats.native++; dc_vu1_stats.unpack++);
        return DC_PKT_QUAD;
    }
    unsigned c[128] = { 0 }, ub = 0, mb = 0;
    dc_vu1_vif1_run(w + 24, 64, c, &ub, &mb, cl, wl);
    return DC_PKT_QUAD;
}
/* DC_QUADS (dc_quad.h): what is left behind is what the last quad's own packet leaves.  A quad dc_quads_draw does not take: its own packet */
static __attribute__((noinline)) uint32_t quads_packet(const uint32_t *w, uint32_t *cl, uint32_t *wl) {
    static uint32_t o[88] __attribute__((aligned(16)));
    const uint32_t n = w[1], *const last = w + DC_QUADS_HEAD + DC_QUADS_EACH * (n - 1);
    for (uint32_t i = 0; i < n; i++) {
        const uint32_t s = prog_at(0), fp = sd_fpscr();
        if (s < DC_VU1_MAXPROG && dc_vu1_progs[s].key == 0xd8dd38e2u && fp == (fp | 1u | (1u << 18)) && !(vif.mode | vif.mask)) {
            TAIL_SYNC();
            vif.cl = vif.wl = 4; vif.fast = 1; vif.st = 1; *cl = *wl = 4;
            put_const(508, last, 4);
            vif.base = vif.tops_cur = 0; vif.offset = 0x200; vif.dbf = 0;
            if (note_init() && dc_vu1_noted == 1 && vif.tops_cur == 0x200) {
                const uint32_t k = dc_quads_draw(&dc_vu1, w, i);
                dc_vu1_prog_calls[s] += k - i;
                DC_STAT(dc_vu1_stats.mscal += k - i; dc_vu1_stats.runs += k - i; dc_vu1_stats.native += k - i; dc_vu1_stats.unpack += k - i);
                if (k == n) {
                    dc_vu1.tops = vif.tops_cur; dc_vu1.itop = vif.itops;      /* start_program */
                    vif.dbf ^= 1; vif.tops_cur = 0;
                    break;
                }
                i = k;
            }
        }
        dc_quads_one(w, i, o);
        if (quad_packet(o, cl, wl) == DC_PKT_NO) {
            unsigned c[128] = { 0 }, ub = 0, mb = 0;
            dc_vu1_vif1_run(o, 88, c, &ub, &mb, cl, wl);
        }
    }
    return DC_PKT_QUADS;
}
/* DC_RINGS (dc_quad.h), directly behind the last ring drawn as a mesh: flat (dc_strip.c), or each as the mesh it is, under that ring's matrix moved to its place; the matrix is as it was behind it */
static __attribute__((noinline)) uint32_t rings_packet(const uint32_t *w, uint32_t *cl, uint32_t *wl) {
    const uint32_t *const p = (const uint32_t *)(uintptr_t)w[3];
    const dc_nm1_t *const h = (const dc_nm1_t *)p;
    const float *d = (const float *)w + 4;
    TAIL_SYNC();
    const uint32_t n = w[1], s = dc_vu1_glue.cur_prog, rn = dc_vu1_glue.lr, fp = sd_fpscr();
    if (dc_strip_rings && !((uint32_t)(dc_vu1_glue.rs != s) | (uint32_t)(rn == 0) | (uint32_t)(dc_vu1_noted == 0) | dc_vu1_cnew | vif.mode | vif.mask | (uint32_t)(fp != (fp | 1u | (1u << 18))))
        && dc_strip_rings(&dc_vu1, rn, h, d, n)) return DC_PKT_MASK;
    float a[16], m[16] __attribute__((aligned(16)));
    unsigned c[128] = { 0 }, ub = 0, mb = 0;
    memcpy(a, dc_vu1.mem[508].f, 64); memcpy(m, a, 64);
    for (uint32_t i = 0; i < n; i++, d += 4) {
        for (int j = 0; j < 4; j++) m[12 + j] = a[j] * d[0] + a[4 + j] * d[1] + a[8 + j] * d[2] + a[12 + j];
        TAIL_SYNC();
        put_const(508, (const uint32_t *)m, 4);
        if (!dc_nnmesh_call(p, h->nwords, c, &ub, &mb, cl, wl, 1)) { dc_vu1_call(0); dc_nnmesh_run(p, h->nwords, c, &ub, &mb, cl, wl); }
    }
    TAIL_SYNC();
    put_const(508, (const uint32_t *)a, 4);
    return DC_PKT_MASK;
}
#endif
#ifndef DC_NOSTATS
static uint32_t same_n, same_bad, ref_n, ref_same, ref_bad, ref_new;
/* a packet dc_gspacket.c leaves out in the builds without statistics: VU1 must have its words already, and STCYCL be 4/4 */
static __attribute__((noinline)) void same_check(const uint32_t ad, const uint32_t *w, const uint32_t n) {
    uint32_t bad = 0;
    same_n++;
    for (uint32_t i = 0; i < 4 * n; i++) bad |= (dc_vu1.mem[ad].u[i] ^ w[i]) & -(uint32_t)(ad + i / 4 != 220 || i % 4 != 2);   /* 220.z: the clip library's own word */
    if ((bad | (vif.cl ^ 4) | (vif.wl ^ 4) | vif.mode) && ++same_bad <= 16)
        printf("VU1-GUARD constant left out: %#lx, %lu qwords, %s, STCYCL %lu/%lu, prog %u\n", (unsigned long)ad, (unsigned long)n, bad ? "other words" : "same words",
               (unsigned long)vif.cl, (unsigned long)vif.wl, dc_vu1_cur_prog);
}
/* a material by reference, at the kick: written to since the draw? (a line, no fault by itself)  marked "same": VU1 must have its words */
void dc_vu1_ref_check(const uint32_t flush, const uint32_t code, const uint32_t *w, const uint32_t qwc) {
    const uint32_t ad = code & 0x3FF;
    if (flush >> 24 != 0x11 || !(flush & 0x4000) || ad + qwc > 1024) return;
    ref_n++;
    if (((flush ^ gp_ref_sum(w, qwc)) & 0x3FFF) && ++ref_new <= 8) printf("VU1 material %p for %#lx written to between draw and kick\n", (const void *)w, (unsigned long)ad);
    if (!(flush & 0x8000)) return;
    ref_same++;
    if (memcmp(&dc_vu1.mem[ad], w, 16 * qwc) && ++ref_bad <= 16)
        printf("VU1-GUARD material left out: %p for %#lx, other words, prog %u\n", (const void *)w, (unsigned long)ad, dc_vu1_cur_prog);
}
#endif
uint32_t dc_vu1_packet(const uint32_t *w, const uint32_t qwc, uint32_t *cl, uint32_t *wl) {
#ifdef DC_NOSTATS
    const uint32_t b = w[1], d = w[3];
#else
    const uint32_t d = w[3];
    uint32_t b = w[1];
    if (b == GP_SAME && w[0] == 0x01000404u && qwc - 2 < 254) { same_check(d & 0x3FF, w + 4, qwc - 1); b = 0; }
#endif
    const uint32_t a = w[0], c = w[2];
    if (a == 0x01000404u) {                           /* STCYCL 4/4, NOP, NOP, UNPACK V4-32 of the rest */
        __builtin_prefetch(w + 8);                    /* a matrix lies in three lines; the walk has asked for the first */
#if DC_VU1_NATIVE
        if (qwc == 22 && dc_quad_draw) return quad_packet(w, cl, wl);
#endif
        const uint32_t n = qwc - 1, ad = d & 0x7FFF;
        if ((b | c | ((d & 0xFFFF8000u) ^ (0x6C000000u | n << 16))) | (n - 1 > 254) | vif.mode | (ad + n > 1024)) return DC_PKT_NO;
        TAIL_SYNC();
        vif.cl = vif.wl = 4; vif.fast = 1; vif.st = 1; *cl = *wl = 4;
        put_const(ad, w + 4, n);
        return DC_PKT_CONST;
    }
#if DC_VU1_NATIVE
    if (a == DC_QUADS && c == DC_RINGS) return rings_packet(w, cl, wl);
    if (a == DC_QUADS && dc_quads_draw) return quads_packet(w, cl, wl);
#endif
    if (qwc != 1 || d) return DC_PKT_NO;
    if ((((a ^ 0x03000000u) | (b ^ 0x02000000u) | (c ^ 0x14000000u)) & 0xFF000000u) == 0) {   /* BASE, OFFSET, MSCAL, NOP */
        TAIL_SYNC();
        vif.base = vif.tops_cur = a & 0x3FF; vif.offset = b & 0x3FF; vif.dbf = 0;
        if ((c & 0xFFFF) || !note_init()) start_program(c & 0xFFFF);
        return DC_PKT_INIT;
    }
    if (a >> 24 != 0x20 || c) return DC_PKT_NO;       /* STMASK, NOP, NOP */
    TAIL_SYNC();
    vif.mask = b;
    return DC_PKT_MASK;
}
void dc_vu1_call(const uint32_t what) {
    TAIL_SYNC();
    if (what) { vif.mask = 0; return; }
    vif.base = vif.tops_cur = 0; vif.offset = 0x200; vif.dbf = 0;
    if (!note_init()) start_program(0);
}
uint32_t dc_vu1_const(const uint32_t code, const uint32_t *w, uint32_t *cl, uint32_t *wl) {
    const uint32_t n = code >> 16 & 0xFF, ad = code & 0x3FF;
    if (__builtin_expect(vif.mode != 0, 0)) return 0;
#ifndef DC_NOSTATS
    if (code & GP_CONST_SAME) same_check(ad, w, n);
#endif
    TAIL_SYNC();
    vif.cl = vif.wl = 4; vif.fast = 1; vif.st = 1; *cl = *wl = 4;
    put_const(ad, w, n);
    return 1;
}
uint32_t dc_vu1_tag_unpack(const uint32_t code, const uint32_t *w, const uint32_t qwc) {
    const uint32_t ad = code & 0xFFFF;
    if (!vif.fast | (vif.st != 1) | (ad + qwc > 1024)) return 0;
    TAIL_SYNC();
    put_const(ad, w, qwc);
    return 1;
}
uint32_t dc_vu1_vif1_run(const uint32_t *w, uint32_t nwords, unsigned *vifcnt, unsigned *ubytes, unsigned *mbytes,
                         uint32_t *cl, uint32_t *wl) {
    const uint32_t *p = w, *const e = w + nwords;
    TAIL_PEEK(p);
    uint32_t c = *cl, l = *wl ? *wl : 1;              /* the caller's snooped STCYCL (payload lengths) */
    unsigned nu = 0, nn = 0, ns = 0, ub = 0;
    while (p < e) {
        const uint32_t code = p[0], cmd = (code >> 24) & 0x7F;
#if DC_VU1_NATIVE
        if ((code & 0x7F00FFFFu) == 0x01000404u) {                     /* STCYCL 4/4 (tested first): a stream-direct batch? */
            /* one branch for native on, TPC's program index and its handler (the table read at index 0 when the
             * index is out of range); the rare case: no handler yet (sd_find) or native off */
            const uint32_t s = prog_at(dc_vu1.tpc);
            uint32_t in = (uint32_t)(s < DC_VU1_MAXPROG);
            SD_OPAQUE(in);
            dc_sd_fn f = sd_fn[s & -in];
            uint32_t go = (uint32_t)(dc_vu1_native_on != 0) & in & (uint32_t)(f != 0);
            SD_OPAQUE(go);
            if (__builtin_expect(go, 1) || (dc_vu1_native_on && in && !sd_idx[s] && (f = sd_find(s)))) {
                sd_m_t m;
                m.fn = f; m.s = s;
                const uint32_t k = sd_try(p, e, &m);
                if (k) {
                    /* S (nz bit 31): STCYCL 4/4, V4-32; P: ... STCYCL 3/1, 3 UNPACKs (no branch: a flycast block) */
                    const uint32_t sS = m.nz >> 31;
                    *cl = c = 3 + sS; *wl = l = 1 + 3 * sS; ns += 2 - sS; nu += 4 - 3 * sS;
                    nn += m.nz & 0x7FFFFFFFu; ub += 4 * m.pw; vifcnt[0x17]++; p += k;
                    TAIL_PEEK(p);
                    continue;
                }
            }
            if (__builtin_expect((uint32_t)(dc_vu1_tail != 0) & (uint32_t)(dc_vu1_native_on != 0), 0)) tail_run();   /* not taken: the codes one by one */
        }
#endif
        if (cmd >= 0x60) {
            const uint32_t vl = cmd & 3, vn = (cmd >> 2) & 3;
            if (vif.fast && c >= l && (vl <= 1 ? vn : vl == 2 && vn == 3) && !((cmd & 0x10) && vif.mask)) {
                const uint32_t num = (code >> 16) & 0xFF, n = num ? num : 256;   /* c >= l: every element read */
                const uint32_t dw = vl == 0 ? n * (vn + 1) : vl == 1 ? (n * (vn + 1) + 1) >> 1 : n, st = vif.st;
                if (dw >= (uint32_t)(e - p)) break;       /* payload continues in the next packet */
                uint32_t addr = code & 0x3FF;
                if (code & 0x8000) addr = (addr + vif.tops_cur) & 0x3FF;
                const uint32_t last = addr + (n - 1) * st;
                if (last <= 1023) {
                    unpack_fast(code & 0xFFFF, p + 1, n, vl, vn, addr, st, last);
                    nu++; ub += dw * 4; p += 1 + dw;
                    continue;
                }
            }
        } else if (cmd == 0x00) { nn++; p++; continue; }                     /* NOP */
        else if (cmd == 0x01) {                                              /* STCYCL (4/4: tried above) */
            if ((code & 0xFF) != vif.cl || ((code >> 8) & 0xFF) != vif.wl) {   /* vif_cyc: a function of CL, WL, MODE */
                vif.cl = code & 0xFF; vif.wl = (code >> 8) & 0xFF; vif_cyc();
            }
            *cl = c = code & 0xFF; *wl = (code >> 8) & 0xFF; l = *wl ? *wl : 1;
            ns++; p++; continue;
        }
        else if (cmd == 0x17 || cmd == 0x14 || cmd == 0x15) {               /* MSCNT, MSCAL, MSCALF: one VU1 batch */
            start_program(cmd == 0x17 ? dc_vu1.tpc : code & 0xFFFF);        /* as vif_cmd; counted as vif1_one does */
            vifcnt[cmd]++; p++; continue;
        }
        const uint32_t k = vif1_one(p, (uint32_t)(e - p), vifcnt, ubytes, mbytes, cl, wl);
        if (!k) break;
        p += k; c = *cl; l = *wl ? *wl : 1;
    }
    vifcnt[0x60] += nu; vifcnt[0x00] += nn; vifcnt[0x01] += ns; *ubytes += ub;
    return (uint32_t)(p - w);
}

void dc_vu1n_bf_report(void) __attribute__((weak));
/* One stats line (dc_ps2hw.c report, every DC_PS2HW_REPORT_MS): cumulative VU1 counters of every build. */
void dc_vu1_report(void) {
    const dc_vu1_stats_t *s = &dc_vu1_stats;
    printf("VU1: runs %u native %u fb %u lib %u clip %u direct %u xgkick %u unpack %u mscal %u miss %u progs %u cull %u"
           " libcull %u bf %u (%u tris) | TA tris %u adc %u\n",
           s->runs, s->native, s->native_fallback, s->native_lib, s->lib_clip, s->ta_direct, s->xgkick, s->unpack, s->mscal,
           s->dispatch_miss, s->progs_used, s->native_cull, s->cull_lib, s->cull_bf, s->cull_bf_tris, s->ta_tris, s->ta_adc);
    DC_STAT(printf("VU1 constants left out without statistics: %lu, not the same %lu\n", (unsigned long)same_n, (unsigned long)same_bad));
    DC_STAT(printf("VU1 materials by reference: %lu, left out without statistics %lu, not the same %lu, written to before the kick %lu\n", (unsigned long)ref_n, (unsigned long)ref_same, (unsigned long)ref_bad, (unsigned long)ref_new));
    DC_STAT(printf("VU1 noted inits: registers asked for after a constant had changed %u | program words changed %u | in micro memory %u\n", (unsigned)note_lost, (unsigned)pk_bad, (unsigned)pm_n));
#if DC_VU1_NATIVE
    if (dc_vu1n_bf_report) dc_vu1n_bf_report();    /* weak here: dc_vu1.c alone (tests/vu1 vif1run_eq, unpack_eq) links */
    if (dc_sd_report) dc_sd_report();
    DC_STAT(printf("VU1SD memo: shape P hits %u misses %u | shape S hits %u misses %u\n", sd_pm_n[0], sd_pm_n[1], sd_sm_n[0], sd_sm_n[1]));
#endif
}

/* ================================================================ VU0 micro mode
 * VIF0 (DMA ch0) uploads/unpacks into VU0 micro/data memory; VCALLMS/VCALLMSR (EE COP2) and VIF0 MSCAL run the
 * translated microprogram (tools/vu0_extract.py + vu1c.py --vu0) to completion. Synchronous execution is exact for
 * the EE side: COP2 macro instructions interlock while VU0 micro runs. VF/VI/ACC/Q/I are the SAME registers as COP2
 * macro mode (dc_vu0_* in dc_mips_rt.c): copied into the VU0 context before the run and back after it.
 * Data memory dc_vu0_data (EE 0x11004000, dc_vumem.h), 256 qwords, addresses wrap & 0xFF. */
#include <stddef.h>
extern const dc_vu1_prog_t dc_vu0_progs[];
extern const unsigned dc_vu0_nprogs;
extern float dc_vu0_vf[32][4], dc_vu0_acc[4], dc_vu0_q, dc_vu0_i;
extern uint32_t dc_vu0_vi[32];
static struct vifst vif0;
static uint16_t seg_at0[512];                        /* VU0 micro memory: 4 KiB = 512 instructions */
static uint8_t vu0_ctx[offsetof(dc_vu1_t, mem)] __attribute__((aligned(32)));   /* VU0 code never touches ->mem */
#define VU0C ((dc_vu1_t *)vu0_ctx)
static int vu0_ready;
dc_vu1_stats_t dc_vu0_stats;

static void vu0_init(void) {
    if (vu0_ready) return;
    vu0_ready = 1; memset(seg_at0, 0xFF, sizeof seg_at0); memset(&vif0, 0, sizeof vif0); vif0.cl = vif0.wl = 1;
}
static int find_prog0(uint32_t key) {
    for (unsigned k = 0; k < dc_vu0_nprogs; k++) if (dc_vu0_progs[k].key == key) return (int)k;
    return -1;
}
/* The game uploads its two programs (256 and 45 instructions) again and again, each to a place of its own.  An upload from the image is hashed the first time its address is met (as pk above); a
 * program that is there already stays: its marks in seg_at0 are written all at once and go all at once, so the first one tells */
static struct { const uint32_t *w; uint32_t at; int idx; } pk0[2];
static void mpg0(uint32_t imm, const uint32_t *w, uint32_t nwords) {
    const uint32_t n = nwords / 2, addr = imm & 0x1FF, at = (imm & 0xFFFF) | nwords << 16, j = imm >> 8 & 1;
    int idx;
    DC_STAT(dc_vu0_stats.mpg++);
    if (!n) return;
    if ((pk0[j].w == w) & (pk0[j].at == at)) {
        idx = pk0[j].idx;
        DC_STAT(pk_bad += hash_chunk(imm & 0xFFFF, w, nwords) != dc_vu0_progs[idx].key);
        if (seg_at0[addr] == idx) return;
    } else {
        const uint32_t key = hash_chunk(imm & 0xFFFF, w, nwords);
        idx = find_prog0(key);
        if (idx >= 0) {
            if (pk_image(w)) { pk0[j].w = w; pk0[j].at = at; pk0[j].idx = idx; }
            if (seg_at0[addr] == idx) return;
        } else {
            dc_vu0_stats.mpg_unknown++; dc_vu0_stats.last_unknown_key = key;
            printf("VU0: MPG addr %u x%u has no translation (key %08lx)\n", (unsigned)addr, (unsigned)n, (unsigned long)key);
        }
    }
    for (uint32_t k = 0; k < n; k++) {
        uint16_t s = seg_at0[(addr + k) & 0x1FF];
        if (s == SEG_NONE) continue;
        const dc_vu1_prog_t *p = &dc_vu0_progs[s];
        for (uint32_t i = 0; i < p->num; i++) if (seg_at0[(p->addr + i) & 0x1FF] == s) seg_at0[(p->addr + i) & 0x1FF] = SEG_NONE;
    }
    if (idx >= 0) for (uint32_t k = 0; k < n; k++) seg_at0[(addr + k) & 0x1FF] = (uint16_t)idx;
}
#pragma GCC diagnostic ignored "-Warray-bounds"   /* rest of file (VU0): VU0C is the register prefix of dc_vu1_t only, ->mem never touched */
static void vu0_run(uint32_t pc) {
    dc_vu1_t *v = VU0C;
    memcpy(v->vf, dc_vu0_vf, sizeof v->vf);
    v->vf[0][0] = v->vf[0][1] = v->vf[0][2] = 0.0f; v->vf[0][3] = 1.0f;
    memcpy(v->acc, dc_vu0_acc, sizeof v->acc); v->q = dc_vu0_q; v->i = dc_vu0_i;
    for (int k = 0; k < 16; k++) v->vi[k] = dc_vu0_vi[k] & 0xFFFF;
    v->status = dc_vu0_vi[16]; v->mac = dc_vu0_vi[17]; v->clip = dc_vu0_vi[18];
    v->itop = vif0.itops;
    uint32_t fp = fpscr_enter();
    DC_STAT(dc_vu0_stats.runs++);
    for (int guard = 0; guard < 1000000; guard++) {
        uint16_t s = seg_at0[pc & 0x1FF];
        if (s == SEG_NONE) { dc_vu0_stats.dispatch_miss++; dc_vu0_stats.last_miss_pc = pc; break; }
        int rc = dc_vu0_progs[s].fn(v, pc);
        if (rc == -1) break;
        if (rc == -2) { dc_vu0_stats.dispatch_miss++; dc_vu0_stats.last_miss_key = dc_vu0_progs[s].key; dc_vu0_stats.last_miss_pc = v->miss_pc; break; }
        pc = (uint32_t)rc;
    }
    fpscr_leave(fp);
    if (dc_vu0_stats.dispatch_miss && dc_vu0_stats.dispatch_miss < 4)
        printf("VU0: dispatch miss pc %lu key %08lx\n", (unsigned long)dc_vu0_stats.last_miss_pc, (unsigned long)dc_vu0_stats.last_miss_key);
    memcpy(dc_vu0_vf[1], v->vf[1], sizeof v->vf - sizeof v->vf[0]);
    memcpy(dc_vu0_acc, v->acc, sizeof v->acc); dc_vu0_q = v->q; dc_vu0_i = v->i;
    for (int k = 1; k < 16; k++) dc_vu0_vi[k] = v->vi[k] & 0xFFFF;
    dc_vu0_vi[16] = v->status; dc_vu0_vi[17] = v->mac; dc_vu0_vi[18] = v->clip;
}
/* EE COP2 VCALLMS imm (byte address in micro memory) / VCALLMSR (CMSAR0 = vi27, instruction index) */
void dc_vu0_callms(uint32_t byteaddr) { vu0_init(); dc_vu0_stats.mscal++; vu0_run((byteaddr >> 3) & 0x1FF); }
void dc_vu0_callmsr(void) { vu0_init(); dc_vu0_stats.mscal++; vu0_run(dc_vu0_vi[27] & 0x1FF); }

/* One VIF0 code (dc_ps2hw.c dc_vif0_stream). Returns words consumed after the code, or -1 (not a VIF0 code). */
int dc_vu0_vifcode(uint32_t code, const uint32_t *data, uint32_t avail) {
    uint32_t cmd = (code >> 24) & 0x7F, num = (code >> 16) & 0xFF, imm = code & 0xFFFF;
    vu0_init();
    if (cmd >= 0x60) {
        uint32_t vl = cmd & 3, vn = (cmd >> 2) & 3, n = num ? num : 256, cl = vif0.cl, wl = vif0.wl ? vif0.wl : 1;
        uint32_t bits = vl == 3 ? 16 : (32u >> vl) * (vn + 1), reads = n;
        if (cl < wl) reads = (n / wl) * cl + ((n % wl) < cl ? (n % wl) : cl);
        uint32_t words = (reads * bits + 31) / 32;
        if (words > avail) words = avail;
        unpack(&vif0, dc_vu0_data, 0xFF, code & ~0x8000u, data, words);   /* VIF0 has no TOPS double buffer */
        return (int)words;
    }
    switch (cmd) {
    case 0x00: return 0;                                                  /* NOP */
    case 0x01: vif0.cl = imm & 0xFF; vif0.wl = (imm >> 8) & 0xFF; return 0;
    case 0x04: vif0.itops = imm & 0x3FF; return 0;
    case 0x05: vif0.mode = imm & 3; return 0;
    case 0x07: case 0x10: case 0x11: case 0x13: return 0;                /* MARK, FLUSHE, FLUSH, FLUSHA */
    case 0x14: case 0x15: dc_vu0_stats.mscal++; vu0_run(imm & 0x1FF); return 0;   /* MSCAL, MSCALF */
    case 0x17: dc_vu0_stats.mscal++; vu0_run(VU0C->tpc & 0x1FF); return 0;          /* MSCNT */
    case 0x20: if (avail < 1) return 0; vif0.mask = data[0]; return 1;
    case 0x30: if (avail < 4) return 0; memcpy(vif0.row, data, 16); return 4;
    case 0x31: if (avail < 4) return 0; memcpy(vif0.col, data, 16); return 4;
    case 0x4A: {
        uint32_t n = (num ? num : 256) * 2;
        if (n > avail) n = avail & ~1u;
        mpg0(imm, data, n);
        return (int)n;
    }
    default: return -1;
    }
}
