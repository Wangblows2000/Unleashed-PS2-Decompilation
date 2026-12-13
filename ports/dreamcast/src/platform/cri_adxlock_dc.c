/* CRI ADXPS2 lock / unlock (CRI middleware, not decompiled), native: the same EE thread syscalls in the same order
 * with the same arguments, issued through dc_ps2k_thread_call instead of the translated MIPS and its syscall stubs.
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
 * stack contents; here the buffer starts zeroed (status 0: resume_srv -> 0, suspend_srv -> SuspendThread, which fails
 * with -1 for the same invalid tid). The server tid is a live thread in every run seen. Exactness against the
 * translated MIPS: tests/asm_c/test_cri_adxlock.sh. */
#include <stdint.h>

uint32_t dc_ps2k_thread_call(int n, uint32_t a0, uint32_t a1);   /* dc_ps2k_thread.c */

#ifndef CRI_ADXLOCK_W
#define CRI_ADXLOCK_W(a) (*(volatile int32_t *)(uintptr_t)(a))   /* PS2 data window, original addresses (dc_psmem.c) */
#endif
#define W CRI_ADXLOCK_W
#define NEST   0x00784D20u   /* lock nesting count */
#define LPRIO  0x00784CF0u   /* EE priority while locked */
#define SRVTID 0x00784D78u   /* EE thread id of the server thread suspended outside the lock */
#define SVPRIO 0x0078C610u   /* priority of the locking thread before the lock */
#define SVTID  0x0078C614u   /* id of the locking thread */

static int32_t sys(int n, int32_t a0, uint32_t a1) { return (int32_t)dc_ps2k_thread_call(n, (uint32_t)a0, a1); }
static int32_t srv_status(int32_t tid) {
    uint32_t st[12] = { 0 };   /* ee_thread_status_t, 0x30 bytes; status is word 0 */
    sys(0x30, tid, (uint32_t)(uintptr_t)st);
    return (int32_t)st[0];
}
int32_t dc_cri_adxps2_resume_srv(int32_t tid) {   /* 0x006A54E8 */
    if (!tid) return 0;
    int32_t s = srv_status(tid);
    return s == 8 || s == 0xC ? sys(0x39, tid, 0) : 0;
}
int32_t dc_cri_adxps2_suspend_srv(int32_t tid) {   /* 0x006A5550 */
    if (!tid) return 0;
    int32_t s = srv_status(tid);
    return s == 8 || s == 0xC ? 0 : sys(0x37, tid, 0);
}
int32_t dc_cri_adxps2_lock(void) {   /* 0x006A4CF0 */
    int32_t n = W(NEST);
    if (n == 0) {
        int32_t id = sys(0x2F, 0, 0);
        int32_t op = sys(0x29, id, (uint32_t)W(LPRIO));
        W(SVPRIO) = op;
        W(SVTID) = id;
        dc_cri_adxps2_resume_srv(W(SRVTID));
        n = W(NEST);
    }
    W(NEST) = n + 1;
    return n + 1;
}
int32_t dc_cri_adxps2_unlock(void) {   /* 0x006A4D78 */
    int32_t n = W(NEST) - 1;
    W(NEST) = n;
    if (n == 0) {
        dc_cri_adxps2_suspend_srv(W(SRVTID));
        int32_t id = sys(0x2F, 0, 0);
        sys(0x29, id, (uint32_t)W(SVPRIO));
    }
    n = W(NEST);
    if (n < 0) W(NEST) = 0;
    return n;
}
