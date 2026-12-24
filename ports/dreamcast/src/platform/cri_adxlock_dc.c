/* CRI ADXPS2 lock / unlock (CRI middleware, not decompiled), native: the same EE thread syscalls in the same order
 * with the same arguments, issued straight into the scheduler (dc_ps2k_ee_*: each equal to dc_ps2k_thread_call) instead
 * of the translated MIPS, its syscall stubs and ps2_syscall.
 *
 * Why: in Dragon Road the CRI server threads (EE threads 3 and 4, woken every vsync) run ~3.3k lock/unlock pairs per
 * second, 8 EE syscalls per pair (~26.6k/s, all of the game's thread syscalls; docs/SH4_PERF.md). Translated, every
 * syscall costs a universal-ABI stub call plus ps2_syscall's argument marshalling on top of the scheduler itself.
 *
 * Mapped in src/game/sdk_map.txt from the original binary (bin2asm disassembly of SLUS_218.46):
 *   0x006A4CF0 lock:   nest = *0x784D20; if 0: id = GetThreadId (0x2F stub 0x658150); old = ChangeThreadPriority(id,
 *                      *0x784CF0) (0x29 stub 0x6580F0); *0x78C610 = old; *0x78C614 = id; resume_srv(*0x784D78);
 *                      nest reloaded; *0x784D20 = nest + 1; returns nest + 1
 *   0x006A4D78 unlock: *0x784D20 -= 1; if now 0: suspend_srv(*0x784D78); id = GetThreadId; ChangeThreadPriority(id,
 *                      *0x78C610 read after GetThreadId); then v = *0x784D20; if v < 0 it is stored 0 (bltzl); returns v
 *   0x006A54E8 resume_srv(tid):  tid == 0 -> 0; ReferThreadStatus(tid, buf) (0x30 stub 0x658160); status 8 (SUSPEND)
 *                      or 0xC (WAITSUSPEND) -> ResumeThread(tid) (0x39 stub 0x6581F0) result, else 0
 *   0x006A5550 suspend_srv(tid): tid == 0 -> 0; ReferThreadStatus(tid, buf); status 8 or 0xC -> 0, else
 *                      SuspendThread(tid) (0x37 stub 0x6581D0) result
 * Globals are read where the MIPS reads them (volatile: other EE threads run inside the syscalls). One difference: the
 * MIPS reads the status word of its stack buffer even when ReferThreadStatus fails (invalid tid) and so sees stale
 * stack contents; here that status is 0 (resume_srv -> 0, suspend_srv -> SuspendThread, which fails
 * with -1 for the same invalid tid). The server tid is a live thread in every run seen. Exactness against the
 * translated MIPS: tests/asm_c/test_cri_adxlock.sh.
 * The nest-0 syscall sequences go to the scheduler as one call each (dc_ps2k_ee_cri_lock / _unlock: one interrupt
 * mask instead of four; nothing else runs between the calls when all are fast, so the globals they would re-read are
 * read once up front); where a call needs the general path the rest is made here call by call, as before. */
#include <stdint.h>

/* dc_ps2k_thread.c: each equal to dc_ps2k_thread_call(n, ...) for its syscall (tests/asm_c/test_ps2k_fastcalls.sh), the
 * common no-reschedule cases without the general path */
uint32_t dc_ps2k_ee_get_tid(void);                                /* 0x2F GetThreadId */
uint32_t dc_ps2k_ee_change_prio(uint32_t id, uint32_t prio);      /* 0x29 ChangeThreadPriority */
uint32_t dc_ps2k_ee_refer(uint32_t id, uint32_t status_ptr);      /* 0x30 ReferThreadStatus */
uint32_t dc_ps2k_ee_suspend(uint32_t id);                         /* 0x37 SuspendThread */
uint32_t dc_ps2k_ee_resume(uint32_t id);                          /* 0x39 ResumeThread */
/* The lock's / unlock's whole syscall sequence in one interrupt-masked step while every call takes its fast path:
 * returns 0 (nothing done), 1 (lock: GetThreadId, ChangeThreadPriority and the two stores; unlock: the server suspend)
 * or 2 (all); the caller makes the remaining calls itself, as below. */
int dc_ps2k_ee_cri_lock(uint32_t lprio, uint32_t srv, volatile int32_t *sv_prio, volatile int32_t *sv_tid);
int dc_ps2k_ee_cri_unlock(uint32_t srv, uint32_t sv_prio);

#ifndef CRI_ADXLOCK_W
#define CRI_ADXLOCK_W(a) (*(volatile int32_t *)(uintptr_t)(a))   /* PS2 data window, original addresses (dc_psmem.c) */
#endif
#define W CRI_ADXLOCK_W
#define NEST   0x00784D20u   /* lock nesting count */
#define LPRIO  0x00784CF0u   /* EE priority while locked */
#define SRVTID 0x00784D78u   /* EE thread id of the server thread suspended outside the lock */
#define SVPRIO 0x0078C610u   /* priority of the locking thread before the lock */
#define SVTID  0x0078C614u   /* id of the locking thread */

/* The status word the MIPS reads from its ee_thread_status_t buffer: ReferThreadStatus with no buffer returns the same
 * status (never -1 when it succeeds; on failure, -1, the buffer is untouched: 0 here, see above). Only that word of the
 * buffer is ever read. */
static int32_t srv_status(int32_t tid) {
    int32_t r = (int32_t)dc_ps2k_ee_refer((uint32_t)tid, 0);
    return r == -1 ? 0 : r;
}
int32_t dc_cri_adxps2_resume_srv(int32_t tid) {   /* 0x006A54E8 */
    if (!tid) return 0;
    int32_t s = srv_status(tid);
    return s == 8 || s == 0xC ? (int32_t)dc_ps2k_ee_resume((uint32_t)tid) : 0;
}
int32_t dc_cri_adxps2_suspend_srv(int32_t tid) {   /* 0x006A5550 */
    if (!tid) return 0;
    int32_t s = srv_status(tid);
    return s == 8 || s == 0xC ? 0 : (int32_t)dc_ps2k_ee_suspend((uint32_t)tid);
}
int32_t dc_cri_adxps2_lock(void) {   /* 0x006A4CF0 */
    int32_t n = W(NEST);
    if (n == 0) {
        int k = dc_ps2k_ee_cri_lock((uint32_t)W(LPRIO), (uint32_t)W(SRVTID), &W(SVPRIO), &W(SVTID));
        if (!k) {
            int32_t id = (int32_t)dc_ps2k_ee_get_tid();
            int32_t op = (int32_t)dc_ps2k_ee_change_prio((uint32_t)id, (uint32_t)W(LPRIO));
            W(SVPRIO) = op;
            W(SVTID) = id;
        }
        if (k < 2) dc_cri_adxps2_resume_srv(W(SRVTID));
        n = W(NEST);
    }
    W(NEST) = n + 1;
    return n + 1;
}
int32_t dc_cri_adxps2_unlock(void) {   /* 0x006A4D78 */
    int32_t n = W(NEST) - 1;
    W(NEST) = n;
    if (n == 0) {
        int k = dc_ps2k_ee_cri_unlock((uint32_t)W(SRVTID), (uint32_t)W(SVPRIO));
        if (!k) dc_cri_adxps2_suspend_srv(W(SRVTID));
        if (k < 2) {
            int32_t id = (int32_t)dc_ps2k_ee_get_tid();
            dc_ps2k_ee_change_prio((uint32_t)id, (uint32_t)W(SVPRIO));
        }
    }
    n = W(NEST);
    if (n < 0) W(NEST) = 0;
    return n;
}

/* CRI SJ lock / unlock wrappers (CRI middleware, bin2asm), the only callers of the two functions above: they call the
 * lock / unlock callbacks {fn, arg} that func_006A59C0 installs at 0x8BC8C0 / 0x8BC8C8 (&func_006A4CF0 / &func_006A4D78,
 * code-built pointers) and keep an owner / nest pair at 0x7A2324 / 0x7A2320. ~3.3k calls/s each in Dragon Road; the
 * translated wrappers paid a full universal-ABI frame plus mips_resolve_w + mips_resolve per call.
 *   0x006C4808 lock(a0, ...):   fn = *0x8BC8C0; fn == 0 -> returns 0x8BC8C0 (the address left in v0); else
 *                               fn(*0x8BC8C4, a1, a2, a3, t0-t3, f12-f19); if *0x7A2320 == 0: *0x7A2324 = a0 (beql delay
 *                               slot); *0x7A2320 = *0x7A2320 + 1 (re-read), returned
 *   0x006C4868 unlock(a0, ...): *0x8BC8C8 == 0 -> returns 0; *0x7A2320 -= 1; re-read == 0: if *0x7A2324 != a0 ->
 *                               func_006C4A28(0x8363A0 "owner mismatch" report, *0x7A2324 (second read, also left in a1),
 *                               a0, a3, t0-t3, f12-f19); *0x7A2324 = 0; then fn = *0x8BC8C8 (re-read), returns
 *                               fn(*0x8BC8CC, a1, a0, a3, t0-t3, f12-f19) (a2 = a0: copied at entry)
 * A callback equal to the native lock / unlock (the alias of its PS2 address) is called directly; any other value takes
 * the translated computed-call path (mips_resolve_w with the upper halves of a1 / a2, stack-argument pointer published). */
#define SJL_FN   0x008BC8C0u   /* lock callback; +4 its argument */
#define SJU_FN   0x008BC8C8u   /* unlock callback; +4 its argument */
#define SJ_NEST  0x007A2320u
#define SJ_OWNER 0x007A2324u
#define U4 uint32_t, uint32_t, uint32_t, uint32_t
#define F8 float, float, float, float, float, float, float, float
typedef uint32_t (*cri_mips_fn)(U4, U4, F8);
void *mips_resolve_w(uint32_t addr, uint32_t h1, uint32_t h2, uint32_t h3);   /* gamelink wide_ind.c */
extern volatile uint32_t dc_mips_argsp;                                        /* dc_mips_rt.c */
uint32_t func_006C4A28(U4, U4, F8);                                            /* CRI SJ error report (translated) */
/* a callback other than the native lock / unlock: out of line, so the native path (every call in the game) saves none of
 * the 16 argument registers (integration18: the inlined path spilled fr4-fr11 on every SJ lock, 0.29 ms/f in g67 DR) */
static __attribute__((noinline)) uint32_t sj_call_mips(uint32_t fn, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3,
                        uint32_t t0, uint32_t t1, uint32_t t2, uint32_t t3, float f12, float f13, float f14, float f15,
                        float f16, float f17, float f18, float f19) {
    uint32_t args[8] = { 0 };   /* outgoing-argument area, as the translated wrapper's frame */
    dc_mips_argsp = (uint32_t)(uintptr_t)args;
    cri_mips_fn f = (cri_mips_fn)mips_resolve_w(fn, (uint32_t)((int32_t)a1 >> 31), (uint32_t)((int32_t)a2 >> 31), 0);
    return f(a0, a1, a2, a3, t0, t1, t2, t3, f12, f13, f14, f15, f16, f17, f18, f19);
}
static inline uint32_t sj_call(uint32_t fn, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t t0, uint32_t t1,
                               uint32_t t2, uint32_t t3, float f12, float f13, float f14, float f15, float f16, float f17,
                               float f18, float f19) {
    if (fn == (uint32_t)(uintptr_t)&dc_cri_adxps2_lock) return (uint32_t)dc_cri_adxps2_lock();
    if (fn == (uint32_t)(uintptr_t)&dc_cri_adxps2_unlock) return (uint32_t)dc_cri_adxps2_unlock();
    return sj_call_mips(fn, a0, a1, a2, a3, t0, t1, t2, t3, f12, f13, f14, f15, f16, f17, f18, f19);
}
uint32_t dc_cri_sj_lock(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t t0, uint32_t t1, uint32_t t2,
                        uint32_t t3, float f12, float f13, float f14, float f15, float f16, float f17, float f18,
                        float f19) {   /* 0x006C4808 */
    uint32_t fn = (uint32_t)W(SJL_FN);
    if (!fn) return SJL_FN;
    sj_call(fn, (uint32_t)W(SJL_FN + 4), a1, a2, a3, t0, t1, t2, t3, f12, f13, f14, f15, f16, f17, f18, f19);
    if (W(SJ_NEST) == 0) W(SJ_OWNER) = (int32_t)a0;
    uint32_t n = (uint32_t)W(SJ_NEST) + 1;
    W(SJ_NEST) = (int32_t)n;
    return n;
}
uint32_t dc_cri_sj_unlock(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t t0, uint32_t t1, uint32_t t2,
                          uint32_t t3, float f12, float f13, float f14, float f15, float f16, float f17, float f18,
                          float f19) {   /* 0x006C4868 */
    (void)a2;
    if (!W(SJU_FN)) return 0;
    W(SJ_NEST) = W(SJ_NEST) - 1;
    if (W(SJ_NEST) == 0) {
        if ((uint32_t)W(SJ_OWNER) != a0) {
            a1 = (uint32_t)W(SJ_OWNER);
            func_006C4A28(0x008363A0u, a1, a0, a3, t0, t1, t2, t3, f12, f13, f14, f15, f16, f17, f18, f19);
        }
        W(SJ_OWNER) = 0;
    }
    uint32_t fn = (uint32_t)W(SJU_FN);
    return sj_call(fn, (uint32_t)W(SJU_FN + 4), a1, a0, a3, t0, t1, t2, t3, f12, f13, f14, f15, f16, f17, f18, f19);
}

/* The six owner thunks of the SJ wrappers (bin2asm, 24 bytes each: a0 = owner constant, every other argument register
 * and the stack pointer unchanged, tail jump): 0x006C48F8 / 0x006C4928 / 0x006C4958 = lock with owner 1 / 2 / 4,
 * 0x006C4910 / 0x006C49A0 / 0x006C49D0 = unlock with owner 1 / 2 / 4. Translated, each paid a universal-ABI frame
 * (b52 Dragon Road run window: 76 samples for the owner-1 pair, 0.9 % of busy CPU); here one tail call. */
#define SJ_THUNK(name, base, own)                                                                                    \
    uint32_t name(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t t0, uint32_t t1, uint32_t t2,          \
                  uint32_t t3, float f12, float f13, float f14, float f15, float f16, float f17, float f18, float f19) { \
        (void)a0;                                                                                                    \
        return base(own, a1, a2, a3, t0, t1, t2, t3, f12, f13, f14, f15, f16, f17, f18, f19);                        \
    }
SJ_THUNK(dc_cri_sj_lock_o1, dc_cri_sj_lock, 1u)     /* 0x006C48F8 */
SJ_THUNK(dc_cri_sj_lock_o2, dc_cri_sj_lock, 2u)     /* 0x006C4928 */
SJ_THUNK(dc_cri_sj_lock_o4, dc_cri_sj_lock, 4u)     /* 0x006C4958 */
SJ_THUNK(dc_cri_sj_unlock_o1, dc_cri_sj_unlock, 1u) /* 0x006C4910 */
SJ_THUNK(dc_cri_sj_unlock_o2, dc_cri_sj_unlock, 2u) /* 0x006C49A0 */
SJ_THUNK(dc_cri_sj_unlock_o4, dc_cri_sj_unlock, 4u) /* 0x006C49D0 */

/* CRI server handle step (CRI middleware, bin2asm 0x006B47A0, 44 bytes; mips2c build/game/mips2c/func_006B47A0.cpp):
 *   SJ lock with owner 1 (jal 0x6B07E8 -> j 0x6C48F8, every argument register passed on), v0 = func_006B47D0(handle)
 *   (the translation passes a0 only: argmask), SJ unlock with owner 1 (j 0x6B0800 -> j 0x6C4910, a0 = the handle again,
 *   a1.. as at entry); returns the unlock's result.
 * Its caller 0x6B4888 runs it 8 times over each of 4 handles (0x78F0A8 + k * 0x32C) every server tick: 32 of the ~54 SJ
 * lock / unlock pairs per vsync in Dragon Road (g84 DR: the pairs cost ~7 us each, ~22 ms/s for all), and the handles
 * there are quiet (0x6B47D0 only reads them, adx_quiet below; 0x6B4070 / 4258 / 46A0 took no sample in g84
 * windows 9-12). With both SJ callbacks native, both nests 0, a quiet handle and the scheduler's repeated pure pair
 * pending (dc_ps2k_ee_cri_idle), the pair is made in one step and only its net stores are written: SVPRIO / SVTID (the
 * lock's), SJ owner 0 (set 1 by the lock, cleared by the unlock); both nests end where they were (0). Then, as the
 * unlock: a pending interrupt is polled after those stores and the ADX nest is read (clamped at 0) after the poll for
 * the result. Nothing runs between the original's lock and unlock either (no syscall, no poll: the scheduler's
 * re-arm entry does not poll). Otherwise the original sequence through the native lock / unlock above.
 * Exactness against the translation: tests/asm_c/test_cri_adxlock.sh (op 6). */
extern volatile int dc_ps2k_pending;   /* dc_ps2k.h */
void dc_ps2k_thread_poll(void);
int dc_ps2k_ee_cri_idle(uint32_t lprio, uint32_t srv, uint32_t n, volatile int32_t *sv_prio, volatile int32_t *sv_tid);
uint32_t func_006B47D0(uint32_t a0);   /* translated (Makefile GAME_ROOTS) */
/* the original sequence (out of line: the whole-pair path saves none of the argument registers) */
static __attribute__((noinline)) uint32_t adx_step_rest(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t t0,
                        uint32_t t1, uint32_t t2, uint32_t t3, float f12, float f13, float f14, float f15, float f16,
                        float f17, float f18, float f19) {
    uint32_t in = dc_mips_argsp;
    dc_cri_sj_lock(1u, a1, a2, a3, t0, t1, t2, t3, f12, f13, f14, f15, f16, f17, f18, f19);
    func_006B47D0(a0);
    dc_mips_argsp = in;   /* as the translation leaves it before its tail call */
    return dc_cri_sj_unlock(1u, a1, a2, a3, t0, t1, t2, t3, f12, f13, f14, f15, f16, f17, f18, f19);
}
/* func_006B47D0(h) would only read h: byte 0 != 1 (not in use), or byte 1 neither 1 (-> 0x6B4070) nor 2, or byte 3 set, or
 * word 0x320 neither 0 (-> 0x6B4258) nor 1 (-> 0x6B46A0). b-hw-top: no handle of any of the four scenes called one. */
static inline __attribute__((always_inline)) int adx_quiet(uint32_t h) {
    const volatile int8_t *p = (const volatile int8_t *)(uintptr_t)h;
    if (p[0] != 1) return 1;
    const int8_t st = p[1];
    if (st == 1) return 0;
    return st != 2 || p[3] || (uint32_t)W(h + 0x320) > 1;
}
/* n quiet steps in one: their SJ lock / unlock pairs as one masked step; 0: nothing done */
static inline __attribute__((always_inline)) int adx_idle(uint32_t n) {
    if (!((uint32_t)W(SJL_FN) == (uint32_t)(uintptr_t)&dc_cri_adxps2_lock
        && (uint32_t)W(SJU_FN) == (uint32_t)(uintptr_t)&dc_cri_adxps2_unlock && !W(SJ_NEST) && !W(NEST)
        && dc_ps2k_ee_cri_idle((uint32_t)W(LPRIO), (uint32_t)W(SRVTID), n, &W(SVPRIO), &W(SVTID)))) return 0;
    W(SJ_OWNER) = 0;   /* set 1 by the lock, cleared by the unlock */
    if (dc_ps2k_pending) dc_ps2k_thread_poll();
    return 1;
}
uint32_t dc_cri_adx_step(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t t0, uint32_t t1, uint32_t t2,
                         uint32_t t3, float f12, float f13, float f14, float f15, float f16, float f17, float f18,
                         float f19) {   /* 0x006B47A0 */
    if (adx_quiet(a0) && adx_idle(1)) {
        int32_t n = W(NEST);
        if (n < 0) W(NEST) = 0;
        return (uint32_t)n;
    }
    return adx_step_rest(a0, a1, a2, a3, t0, t1, t2, t3, f12, f13, f14, f15, f16, f17, f18, f19);
}

/* CRI ADXT server tick (bin2asm 0x006B4888): callback {*0x78F094, *0x78F098} if set, the step above 8 times over each of
 * the 4 handles, callback {*0x78F09C, *0x78F0A0} if set (its result returned, else 0x790000, the address left in v0).
 * With all four handles quiet the steps left are lock / unlock pairs around reads: made as one (dc_ps2k_ee_cri_idle).
 * The first step of a tick usually makes its pair itself (it leaves the pure pair the others repeat). An interrupt that
 * comes meanwhile is polled after the group instead of after the pair it fell into (the group is shorter than one
 * translated pair was). Exactness: tests/asm_c/test_cri_adxlock.sh (op 7). */
#define ADX_H0 0x0078F0A8u
uint32_t dc_cri_adx_server(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t t0, uint32_t t1, uint32_t t2,
                           uint32_t t3, float f12, float f13, float f14, float f15, float f16, float f17, float f18,
                           float f19) {   /* 0x006B4888 */
    uint32_t fn = (uint32_t)W(0x0078F094u);
    (void)a0;
    if (fn) sj_call_mips(fn, (uint32_t)W(0x0078F098u), a1, a2, a3, t0, t1, t2, t3, f12, f13, f14, f15, f16, f17, f18, f19);
    for (uint32_t i = 0; i < 32; i++) {
        if (adx_quiet(ADX_H0) && adx_quiet(ADX_H0 + 0x32Cu) && adx_quiet(ADX_H0 + 2 * 0x32Cu)
            && adx_quiet(ADX_H0 + 3 * 0x32Cu) && adx_idle(32 - i)) {
            if (W(NEST) < 0) W(NEST) = 0;
            break;
        }
        dc_cri_adx_step(ADX_H0 + (i & 3) * 0x32Cu, a1, a2, a3, t0, t1, t2, t3, f12, f13, f14, f15, f16, f17, f18, f19);
    }
    fn = (uint32_t)W(0x0078F09Cu);
    if (!fn) return 0x00790000u;
    return sj_call_mips(fn, (uint32_t)W(0x0078F0A0u), a1, a2, a3, t0, t1, t2, t3, f12, f13, f14, f15, f16, f17, f18, f19);
}
