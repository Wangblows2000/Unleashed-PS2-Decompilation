/* Host test (test_ps2k_fastcalls.sh): the interrupt thread applies the lazy CRI lock record between a thread's test of lz.on and its
 * interrupt mask (0x4E hang, 28 Dec 2026: applied twice, the second time as a held lock). kos.h's PS2KT_IRQ_HOOK calls ps2kt_irq from
 * asm inside irq_disable, so the compiler is as blind to it as to a real interrupt. 0 = every entry leaves the holder's priority
 * and the server's suspension alone. */
#define main ps2kt_main
#include "test_ps2k_thread.c"
#undef main
static int armed, fired;
__attribute__((used, target("general-regs-only"))) void ps2kt_irq(void) {
    if (!armed) return;
    armed = 0;
    if (lz.on) { fired++; lz_apply(); }
}
int main(void) {
    uint8_t *lo = mmap(NULL, 4096, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_32BIT, -1, 0);
    if (lo == MAP_FAILED) return 2;
    ps2_thread_param *tp = (ps2_thread_param *)lo;
    int bad = 0;
    sg_cur_k = &main_k;
    dc_ps2k_thread_call(0x29, 0, 1);
    memset(tp, 0, sizeof *tp); tp->func = 0x100000; tp->stack = 0x200000; tp->stack_size = 0x1000; tp->init_prio = 8;
    const uint32_t srv = dc_ps2k_thread_call(0x20, (uint32_t)(uintptr_t)tp, 0);
    dc_ps2k_thread_call(0x22, srv, 0); dc_ps2k_thread_call(0x37, srv, 0); dc_ps2k_thread_call(0x29, 0, 24);
    for (int e = 0; e < 3; e++) {
        int32_t p, t;
        for (int i = 0; i < 20; i++) { dc_ps2k_ee_cri_lock(1, srv, &p, &t); dc_ps2k_ee_cri_unlock(srv, (uint32_t)p); }
        const int on = lz.on; const int64_t want = back_seq + 60;
        armed = 1;
        if (e == 0) dc_ps2k_ee_refer(srv, 0); else if (e == 1) dc_ps2k_thread_call(0x30, srv, 0); else dc_ps2k_ee_resume(0x7F);
        armed = 0;
        const int ok = on == 2 && fired == e + 1 && thr[1].prio == 24 && thr[srv].status == TH_SUSPEND && back_seq == want && !lz.on;
        fprintf(stderr, "lzirq entry %d: %s (record %d, applied by the interrupt %d, holder priority %d, server status %d, numbers %+ld)\n", e, ok ? "right" : "WRONG",
                on, fired, thr[1].prio, thr[srv].status, (long)(back_seq - want));
        if (!ok) { bad = 1; thr[1].prio = 24; thr[srv].status = TH_SUSPEND; sel_upd((int)srv); lz.on = 0; fired = e + 1; }
    }
    return bad;
}
