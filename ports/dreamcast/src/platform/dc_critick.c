/* CRI server ticks only when they have work (CRI middleware, not decompiled: bin2asm of SLUS_218.46; ld --wrap,
 * Makefile GAME_WRAPS). Every vblank the original wakes the two server threads; each walks all ADXT / SJD / PS2RNA /
 * DTR / SJX / DTX / ADXSTM / AIXP objects under the CRI locks, and in play nothing is there to do (streams are native
 * AST1, src/aica/cri_adxt_dc.c). Before waking them, cri_quiet() reads the same state the servers would act on. Only if
 * no server would change anything but its own counters is the wake left out; any doubt = the original tick, the same
 * field. No timer and no memory of earlier ticks but which handle slots are in use: a start / stop / pause / seek / volume / create / destroy / error
 * leaves its request in that state, so the next vblank ticks as the original does.
 *
 * func_006A61B8 (arg): vblank entry. vcount 0x784038 += 1; re-entry flag 0x784DFC; library started (0x784CE4 > 0): wakes
 *   thread A (0x784D80) and B (0x784D84) if waiting, u64 0x784D70 += 1; func_006A4AF8 (manual server modes); user
 *   callback 0x784E00.
 *   Thread A (0x6A5028): suspend the main-side thread 0x784D8C; callback 0x8B9B40 if 0x784E08 == 0; 0x784E08 = 0; wake the
 *   main thread out of ADXM_WaitVsync (0x6A6398: 0x784D3C == 1 and the thread waits); servers type 2 (0x6B0878 AIXP / AIXT,
 *   0x6A3F70 ADXT). Thread B (0x6A5130): servers type 4 (0x6A3F90 file system).
 *   A quiet field does thread A's part except the servers here, at the same point: nothing the game can see is later.
 * func_006A6310 (): ADXM_WaitVsync's first step: resume + wake thread 0x784D8C (body 0x6A5220: servers type 6, callback
 *   0x8B9B40, 0x784E08 = 1, sleep). With no type 6 server and no callback only 0x784E08 = 1 is left of it: two thread
 *   switches less per frame.
 * Not kept in a quiet field, read by nobody but their owner: thread counters 0x784D50 / 58 / 60, server counters 0x7A2328 +
 *   4 type (getter 0x6C5298 has no caller), DTX exchange counter 0x790648 and its sequence numbers.
 * Test: tests/asm_c/test_critick.sh (the original middleware interpreted, sessions with and without the skip). */
#include <stdint.h>
#include <kos.h>
#include "dc_rna.h"

extern int adxt_dc_reissue(void);   /* src/aica/cri_adxt_dc.c */

#define W(a)  (*(volatile uint32_t *)(uintptr_t)(a))
#define S8(a) (*(volatile int8_t *)(uintptr_t)(a))
#define U16(a) (*(volatile uint16_t *)(uintptr_t)(a))
#define ARGS uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t t0, uint32_t t1, uint32_t t2, uint32_t t3, \
    float f12, float f13, float f14, float f15, float f16, float f17, float f18, float f19
#define PASS a0, a1, a2, a3, t0, t1, t2, t3, f12, f13, f14, f15, f16, f17, f18, f19
uint32_t __real_func_006A61B8(ARGS);
uint32_t __real_func_006A6310(ARGS);
uint32_t func_006A4AF8(ARGS);
uint32_t dc_ps2k_ee_refer(uint32_t id, uint32_t status_ptr);   /* dc_ps2k_thread.c */
uint32_t dc_ps2k_thread_call(int n, uint32_t a0, uint32_t a1);
void *mips_resolve_w(uint32_t addr, uint32_t hi_a1, uint32_t hi_a2, uint32_t hi_a3);   /* gamelink wide_ind.c */

#define WAIT  4u     /* EE thread states */
#define SUSP  8u
#define WSUSP 0xCu
#define TID_A 0x00784D80u
#define TID_B 0x00784D84u
#define TID_M 0x00784D8Cu   /* main-side server thread */
#define SVM(type, slot) (0x008BC640u + 72u * (type) + 12u * (slot))   /* {fn, arg, name} */

/* Slots in use, a bit each. The tables have 264 slots on 300 cache lines and about 60 of them are taken in play: only those are
 * looked at. A slot is taken in one place per table, its create function (__wrap below); from its start until the first vblank
 * after its return every tick looks the slots up again. A slot given back keeps its bit until then: its used byte is still tested. */
enum { T_ADXT, T_SJD, T_RNA, T_DTR, T_DTX, T_SJX, T_AIXP, T_AIXT, T_DEV, T_CDV, T_CDV1, T_STM, T_STM1, T_N };
static const struct { uint32_t base; uint16_t stride, n; } tab[T_N] = {
    { 0x00784040, 0xC8, 16 }, { 0x0078C648, 0xB4, 16 }, { 0x0079AD40, 0x64, 16 }, { 0x0078FE30, 0x40, 32 }, { 0x00790650, 0x44, 16 },
    { 0x007A17C0, 0x14, 32 }, { 0x0078E6A0, 0x27C, 4 }, { 0x0078F0A8, 0x32C, 4 }, { 0x008B9EB0, 0x10, 32 },
    { 0x007912E0, 0x48, 32 }, { 0x007912E0 + 32 * 0x48, 0x48, 8 }, { 0x0078D1B0, 0x68, 32 }, { 0x0078D1B0 + 32 * 0x68, 0x68, 8 } };
static uint32_t used[T_N];
static volatile uint8_t making_stale = 1, making;   /* a slot may have been taken since find_used; create functions running */
static __attribute__((noinline)) int find_used(void) {
    /* ADXF handles: native here (cri_adxf_dc.c), the original table stays empty (its create 0x6A1310 is not in the game link) */
    for (uint32_t h = 0x00781620u, i = 16; i; i--, h += 0x34) if (S8(h)) return 0;
    /* before the look, not after it: the look may sleep on a page that is away, and a create function that runs meanwhile leaves its note */
    making_stale = 0;
    if (making) making_stale = 1;
    for (int t = 0; t < T_N; t++) {
        uint32_t b = 0;
        for (uint32_t i = 0, h = tab[t].base; i < tab[t].n; i++, h += tab[t].stride) if (t == T_DEV ? W(h) != 0 : S8(h) == 1) b |= 1u << i;
        used[t] = b;
    }
    return 1;
}
typedef uint32_t create_t(uint32_t, uint32_t, uint32_t, uint32_t);   /* none of them reads more, all 32 bits */
static __attribute__((noinline)) uint32_t create(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, create_t *f) {
    int o = irq_disable();          /* two threads may create at once */
    making++; making_stale = 1;
    irq_restore(o);
    const uint32_t r = f(a0, a1, a2, a3);
    o = irq_disable();
    making_stale = 1; making--;
    irq_restore(o);
    return r;
}
create_t __real_func_006AAE38, __real_func_006A7298, __real_func_006C0430, __real_func_006B88E0, __real_func_006B8D78, __real_func_006C46B8,
    __real_func_006B0C70, __real_func_006B3738, __real_func_006B4F18, __real_func_006B9850, __real_func_006A8E60;
uint32_t __wrap_func_006AAE38(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3) { return create(a0, a1, a2, a3, __real_func_006AAE38); }   /* ADXT */
uint32_t __wrap_func_006A7298(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3) { return create(a0, a1, a2, a3, __real_func_006A7298); }   /* SJD */
uint32_t __wrap_func_006C0430(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3) { return create(a0, a1, a2, a3, __real_func_006C0430); }   /* PS2RNA */
uint32_t __wrap_func_006B88E0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3) { return create(a0, a1, a2, a3, __real_func_006B88E0); }   /* DTR */
uint32_t __wrap_func_006B8D78(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3) { return create(a0, a1, a2, a3, __real_func_006B8D78); }   /* DTX */
uint32_t __wrap_func_006C46B8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3) { return create(a0, a1, a2, a3, __real_func_006C46B8); }   /* SJX */
uint32_t __wrap_func_006B0C70(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3) { return create(a0, a1, a2, a3, __real_func_006B0C70); }   /* AIXP */
uint32_t __wrap_func_006B3738(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3) { return create(a0, a1, a2, a3, __real_func_006B3738); }   /* AIXT */
uint32_t __wrap_func_006B4F18(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3) { return create(a0, a1, a2, a3, __real_func_006B4F18); }   /* CVFS device */
uint32_t __wrap_func_006B9850(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3) { return create(a0, a1, a2, a3, __real_func_006B9850); }   /* disc file */
uint32_t __wrap_func_006A8E60(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3) { return create(a0, a1, a2, a3, __real_func_006A8E60); }   /* ADXSTM: the one way to 0x6A8B48, whose a3 is 64 bits */

/* linked address of a function the game stores in memory (gamelink writes the linked one into code-built pointers) */
#ifndef CRI_FN
#define CRI_FN(n) ((uint32_t)(uintptr_t)func_##n)
extern char func_006B0878[], func_006A3F70[], func_006A3F90[], func_006BDF60[], func_006B95A8[];
#endif

/* Words that are all 0 unless something is in progress, locked or hooked (a non-zero one = tick) */
static const uint32_t zero_w[] = {
    0x00784D28, 0x00784D30, 0x00784CE8, 0x00784D24, 0x00784E04,   /* server A / B in a pass; idle-mode thread; border flag; debug */
    0x00784DB8, 0x00784DBC, 0x00784DC8, 0x00784DCC, 0x00784DD8, 0x00784DDC,   /* threads asked to end (u64) */
    0x00784D20, 0x007A2320,                                       /* ADX / SJ lock held: the holder is changing state */
    0x008B9B40,                                                   /* frame callback */
    0x007A2350, 0x007A2358,                                       /* server types 2, 4 in a pass (0x6C5078) */
    0x0078E250, 0x0078E684, 0x0078FDD4, 0x0078D19C, 0x00783FF8, 0x00791270,   /* server passes under way */
    0x0078E22C, 0x0078E234, 0x0078E23C, 0x0078E244,               /* ADXT server callbacks */
    0x0078C634, 0x0078C63C,                                       /* SJD */
    0x0078E68C, 0x0078E694, 0x0078F094, 0x0078F09C,               /* AIXP, AIXT */
    0x00784000, 0x00784008, 0x0078FE10,                           /* file system server; disc status polling */
    SVM(2, 2), SVM(2, 3), SVM(2, 4), SVM(2, 5), SVM(4, 1), SVM(4, 2), SVM(4, 3), SVM(4, 4), SVM(4, 5),   /* other servers */
};
static int cri_quiet(void) {
    uint32_t o = 0, h, i, m;
    if (making_stale && !find_used()) return 0;
    for (i = 0; i < sizeof zero_w / sizeof *zero_w; i++) o |= W(zero_w[i]);
    if (o) return 0;
    if (W(SVM(2, 0)) != CRI_FN(006B0878) || W(SVM(2, 1)) != CRI_FN(006A3F70) || W(SVM(4, 0)) != CRI_FN(006A3F90)) return 0;
    /* ADXT 0x6B0208: status 1..5 has a step each; 0x6B0140 (stream ready), 0x6B00C0 (stream / decoder error) */
    for (h = 0x00784040u, m = used[T_ADXT]; m; m >>= 1, h += 0xC8) if ((m & 1) && S8(h) == 1) {
        if ((uint8_t)(S8(h + 1) - 1) < 5) return 0;
        const uint32_t st = W(h + 8), dc = W(h + 0x94);
        if (st && (S8(st + 1) == 3 || S8(st + 1) == 4 || S8(h + 2) == 2)) return 0;
        if (dc && S8(dc + 1) == 3) return 0;
    }
    /* SJD decoder 0x6A81F0 */
    for (h = 0x0078C648u, m = used[T_SJD]; m; m >>= 1, h += 0xB4)
        if ((m & 1) && S8(h) == 1 && ((int32_t)W(h + 0xA8) > 0 || (int32_t)W(h + 0xAC) > 0 || S8(h + 1) == 1 || S8(h + 1) == 2)) return 0;
    /* PS2RNA 0x6C0E90 / 0x6BF8B8: flush, and settings not yet sent (each value has the last sent one beside it) */
    for (h = 0x0079AD40u, m = used[T_RNA]; m; m >>= 1, h += 0x64) if ((m & 1) && S8(h) == 1) {
        if (S8(h + 0x58) == 1 || S8(h + 0x5B) != S8(h + 0x5A) || S8(h + 0x54) != S8(h + 0x55) || S8(h + 0x56) != S8(h + 0x57)
            || S8(h + 0x52) != S8(h + 0x53) || U16(h + 0x50) == 0x100 || U16(h + 0x50) == 1) return 0;
        if (W(h + 0x30) != W(h + 0x34) || W(h + 0x38) != W(h + 0x3C) || W(h + 0x5C) != W(h + 0x60)
            || W(h + 0x40) != W(h + 0x48) || W(h + 0x44) != W(h + 0x4C)) return 0;
    }
    /* DTR transfer running */
    for (h = 0x0078FE30u, m = used[T_DTR]; m; m >>= 1, h += 0x40) if ((m & 1) && S8(h) == 1 && S8(h + 1) == 1) return 0;
    /* DTX 0x6B8F98: switched off, no exchange under way (busy: its reply is there), or a reply that carries entries */
    if (W(0x0079063C) != 1) return 0;
    for (h = 0x00790650u, m = used[T_DTX]; m; m >>= 1, h += 0x44)
        if ((m & 1) && S8(h) == 1 && (S8(h + 1) != 1 || S8(h + 2) != 1 || W(W(h + 0xC)))) return 0;
    /* SJX: a chunk waiting to be sent on the exchange's line */
    for (h = 0x007A17C0u, m = used[T_SJX]; m; m >>= 1, h += 0x14)
        if ((m & 1) && S8(h) == 1 && (W(h + 0xC) >= 4 || W(W(h + 4) + 0x18 + 4 * W(h + 0xC)))) return 0;
    /* the other end of DTX: channels playing (the ring position moves on), chunks to give back */
    if (!dc_rna_quiet()) return 0;
    /* a start of a file that is not AST1: the ADXT server's GetStat (0x6B0140) gives it to the original decoder */
    if (adxt_dc_reissue()) return 0;
    /* AIXP 0x6B2640, AIXT 0x6B47D0 (as adx_quiet, cri_adxlock_dc.c) */
    for (h = 0x0078E6A0u, m = used[T_AIXP]; m; m >>= 1, h += 0x27C) if ((m & 1) && S8(h) == 1) {
        const uint32_t st = W(h + 0xC);
        if (S8(h + 1) == 1 || S8(h + 1) == 2 || (st && S8(st + 1) == 4)) return 0;
    }
    for (h = 0x0078F0A8u, m = used[T_AIXT]; m; m >>= 1, h += 0x32C)
        if ((m & 1) && S8(h) == 1 && (S8(h + 1) == 1 || (S8(h + 1) == 2 && !S8(h + 3) && W(h + 0x320) <= 1))) return 0;
    /* files: disc drive 0x6B7B48; CVFS devices 0x6B5988 (memory: does nothing, disc: 40 handles with a request);
     * ADXSTM 0x6A9A98: stop / start / seek requests, reading */
    if (S8(0x0078FD98 + 1) == 1 || S8(0x0078FD98 + 1) == 2) return 0;
    for (h = 0x008B9EB0u, m = used[T_DEV]; m; m >>= 1, h += 0x10) if (m & 1) {
        const uint32_t d = W(h), f = d ? W(d) : 0;
        if (f && f != CRI_FN(006BDF60) && f != CRI_FN(006B95A8)) return 0;
    }
    for (i = 0; i < 2; i++)
        for (h = 0x007912E0u + i * 32 * 0x48, m = used[T_CDV + i]; m; m >>= 1, h += 0x48) if ((m & 1) && S8(h) == 1 && W(h + 0x1C)) return 0;
    for (i = 0; i < 2; i++)
        for (h = 0x0078D1B0u + i * 32 * 0x68, m = used[T_STM + i]; m; m >>= 1, h += 0x68)
            if ((m & 1) && S8(h) == 1 && (S8(h + 1) == 2 || (!S8(h + 2) && (S8(h + 0x49) == 1 || S8(h + 0x4A) == 1 || S8(h + 0x4B) == 1 || S8(h + 0x4C) == 1)))) return 0;
    return 1;
}

volatile uint32_t dc_cri_seen[2];     /* hang report: vblank ticks, ADXM_WaitVsync's flag as the last one found it */
uint32_t __wrap_func_006A61B8(ARGS) {
    dc_cri_seen[0]++; dc_cri_seen[1] = W(0x00784D3C);
    const uint32_t ta = W(TID_A), tb = W(TID_B);
    /* a server thread that is not asleep has a pass to finish or to start: leave everything to the original */
    if (W(0x00784DFC) || (int32_t)W(0x00784CE4) <= 0 || !ta || !tb || !cri_quiet() || dc_ps2k_ee_refer(ta, 0) != WAIT
        || dc_ps2k_ee_refer(tb, 0) != WAIT) return __real_func_006A61B8(PASS);
    W(0x00784038) += 1;
    W(0x00784DFC) = 1;
    /* thread A's pass without the servers */
    const uint32_t tm = W(TID_M);
    if (tm) {
        const uint32_t s = dc_ps2k_ee_refer(tm, 0);
        if (s != SUSP && s != WSUSP) dc_ps2k_thread_call(0x38, tm, 0);    /* iSuspendThread */
    }
    W(0x00784E08) = 0;
    if (W(0x00784D3C) == 1) {
        const uint32_t t = W(0x00784D88), s = dc_ps2k_ee_refer(t, 0);
        if (s == WAIT || s == WSUSP) {
            /* Cleared before the wake, not after it as 0x6A6398 does: there thread A holds the CPU over both. Here the INTC thread does both, and
             * KOS's 10 ms tick between them runs the main thread (thd_schedule(false) picks among the others, whatever their priority): it could
             * come round to the next ADXM_WaitVsync, set the flag and sleep before this store took the flag away, and nothing woke it again. */
            W(0x00784D3C) = 0;
            if (dc_ps2k_thread_call(0x34, t, 0) != t) W(0x00784D3C) = 1;    /* iWakeupThread */
        }
    }
    if (!++W(0x00784D70)) W(0x00784D74) += 1;
    func_006A4AF8(0, a1, a2, a3, t0, t1, t2, t3, f12, f13, f14, f15, f16, f17, f18, f19);
    W(0x00784DFC) = 0;
    const uint32_t cb = W(0x00784E00);
    if (!cb) return 0;
    return ((uint32_t (*)(ARGS))mips_resolve_w(cb, 0, 0, 0))(PASS);
}

uint32_t __wrap_func_006A6310(ARGS) {
    uint32_t o = W(0x00784D24) | W(0x00784CE8) | W(0x008B9B40) | W(0x00784DD8) | W(0x00784DDC);
    for (uint32_t s = 0; s < 6; s++) o |= W(SVM(6, s));
    const uint32_t tm = W(TID_M), s = tm ? dc_ps2k_ee_refer(tm, 0) : 0;
    if (o || s != WSUSP) return __real_func_006A6310(PASS);
    W(0x00784E08) = 1;
    return 0;
}
