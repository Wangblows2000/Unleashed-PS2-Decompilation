/* IOP kernel services for AOT-translated IOP modules (iop_rt.h): the original SNDFI.IRX driver runs unchanged on
 * the SH-4 against these native implementations of the IOP imports it uses.
 *
 * Execution model (replaces the IOP CPU, keeps its scheduling contract):
 *  - One "IOP lock" serialises all IOP code: IOP threads, the hard-timer handler and RPC server functions. The IOP is
 *    a uniprocessor whose interrupt handler cannot interleave with a thread inside CpuSuspendIntr, so suspending
 *    interrupts is implicit and CpuSuspendIntr/CpuResumeIntr only report state.
 *  - IOP threads (CreateThread/StartThread) are KOS threads with their own MIPS stack; SleepThread/DelayThread/
 *    sceSifRpcLoop release the lock while blocked. iWakeupThread is a counting wakeup, as on the IOP.
 *  - Hard timers (timrman): the module's handler runs at compare * prescale / 36.864 MHz, under the lock, at a KOS
 *    priority above the IOP threads; the handler's return value is the next compare (IOP semantics). It runs in the
 *    IOP thread waiting with the tick duty (below), else in the iop-timer KOS thread.
 *  - SIF RPC servers registered by the module are invoked synchronously by iop_rpc_call() (dc_rpc_sound.c): the
 *    EE send data is copied into the server's receive buffer and the returned buffer is copied back, exactly the
 *    data movement the SIF DMA performs. sceSifSetDma from the IOP copies to EE memory (PS2 data window).
 *  - AllocSysMemory = host heap (64-byte aligned); regions are registered so EE sceSifSetDma into IOP memory lands. */
#include <kos.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <malloc.h>
#include "iop_rt.h"
#include "iop_env.h"
#include "aica_sd.h"
#include "../mem/dc_vmem.h"   /* AllocSysMemory blocks as ANON regions */

u32 iop_v1;
static mutex_t iop_mtx = MUTEX_INITIALIZER;
static int cur_tid;                       /* IOP thread whose code currently runs (valid under the lock) */

void iop_lock(void) { mutex_lock(&iop_mtx); }
void iop_unlock(void) { mutex_unlock(&iop_mtx); }

void iop_trap(u32 pc, u32 code) { printf("IOP: trap %u at module pc %#lx\n", (unsigned)code, (unsigned long)(pc)); }
void iop_break(u32 pc) { printf("IOP: break at %#lx\n", (unsigned long)pc); }
void iop_syscall(u32 pc) { printf("IOP: syscall at %#lx\n", (unsigned long)pc); }
void iop_badjump(u32 pc, u32 t) { printf("IOP: FATAL bad indirect jump at %#lx -> %#lx\n", (unsigned long)pc, (unsigned long)t); }

/* ---------------- sysmem ---------------- */
#define MAXREG 16
static struct { u32 base, size; u8 anon; } reg[MAXREG];
/* AllocSysMemory blocks of 64 KiB and more (SNDFI: one of 200 KiB for its bank partitions, sized by the game's layout
 * call) are dc_vmem ANON regions at their own virtual addresses (SYSMEM_VA, 1 MiB apart): the module gets every byte it
 * asks for, and only the 64 KiB pages it or EE DMA touch take frames from the pool (zero-filled, IOP memory is
 * uninitialised anyway; DR writes the first 62 KiB). They used to come out of the KOS heap reserve, which is smaller by
 * the same 200 KiB (dc_psmem.c PSHEAP_RESERVE_ANON). IOP code and the SetDma copies run in thread context (TLB misses
 * are fine). No ANON pool (test ELFs) or no region slot: the KOS heap, as before, and said so. Smaller blocks: KOS
 * heap, filled with a pattern whose highest overwritten word bounds what the game uses. */
/* Not 0x7C000000 (integration3, b54/b55): SH-4 P0/U0 H'7C000000-H'7FFFFFFF is never translated by the MMU (the OC RAM
 * area; Flycast core/hw/sh4/modules/mmu.cpp passes it through untranslated), so no access there reached dc_vmem: no page
 * was ever backed ("ANON backed 0 KiB"), the module's tables and the EE's bank SetDma went to the 8 KiB OC RAM area, and
 * SNDFI rejected every SE bank (the game reloaded one every frame). 0x50000000: translated P0, between the .cold window
 * (DC_COLD_VMA 0x40000000) and the overlay windows (DC_OVL_VA 0x60000000), and dc_vm_add_anon refuses 0x7C000000 up. */
#define SYSMEM_VA   0x50000000u
#define SYSMEM_END  0x52000000u
#define SYSMEM_FILL 0x5AA5C33Cu
#pragma weak dc_vm_add_anon
#pragma weak dc_vm_anon_peek
#pragma weak dc_vm_anon_release
static u32 sysmem_va = SYSMEM_VA;
void iop_sysmem_report(const char *why) {
    for (int i = 0; i < MAXREG; i++) if (reg[i].base) {
        const u32 *w = (const u32 *)(uintptr_t)reg[i].base;
        u32 n = reg[i].size / 4, hi = 0, used = 0, pages = 0;
        if (reg[i].anon) {                    /* backed pages only (a read would back the others): non-zero words */
            for (u32 pg = 0; pg < (reg[i].size + 0xFFFFu) >> 16; pg++) {
                if (dc_vm_anon_peek(reg[i].base + (pg << 16), NULL) != 1) continue;
                pages++;
                for (u32 k = pg << 14; k < n && k < (pg + 1) << 14; k++) if (w[k]) { used++; hi = k + 1; }
            }
        } else {
            hi = n;
            while (hi && w[hi - 1] == SYSMEM_FILL) hi--;
            for (u32 k = 0; k < hi; k++) used += w[k] != SYSMEM_FILL;
        }
        printf("IOP: sysmem %#lx size %lu: written up to %lu (%lu B in %lu words %s), %s %lu KiB [%s]\n",
               (unsigned long)reg[i].base, (unsigned long)reg[i].size, (unsigned long)hi * 4, (unsigned long)used * 4,
               (unsigned long)used, reg[i].anon ? "non-zero" : "differ from the fill", reg[i].anon ? "ANON backed" : "KOS heap",
               (unsigned long)(reg[i].anon ? pages * 64 : reg[i].size >> 10), why);
    }
}
IMP(sysmem_4) {                           /* AllocSysMemory(type, size, addr) */
    (void)a0; (void)a2; (void)a3; (void)sp;
    u32 n = a1 ? a1 : 64, sz = (n + 0xFFFFu) & ~0xFFFFu;
    void *p = NULL;
    int anon = 0;
    if (n >= 0x10000u) {
        if (dc_vm_add_anon && sysmem_va + sz <= SYSMEM_END && dc_vm_add_anon(sysmem_va, sz) >= 0) {
            p = (void *)(uintptr_t)sysmem_va; anon = 1;
            sysmem_va += (sz + 0xFFFFFu) & ~0xFFFFFu;
        } else printf("IOP: AllocSysMemory(%lu): no ANON region, KOS heap (outside the psmem reserve budget)\n", (unsigned long)n);
    }
    if (!p) {
        if (!(p = memalign(64, n))) { printf("IOP: AllocSysMemory(%lu) failed\n", (unsigned long)n); return 0; }
        for (u32 k = 0; k < n / 4; k++) ((u32 *)p)[k] = SYSMEM_FILL;
    }
    for (int i = 0; i < MAXREG; i++) if (!reg[i].base) { reg[i].base = (u32)(uintptr_t)p; reg[i].size = n; reg[i].anon = anon; break; }
    printf("IOP: AllocSysMemory(%lu) -> %p%s\n", (unsigned long)n, p, anon ? " (ANON, demand-backed)" : "");
    return (u32)(uintptr_t)p;
}
IMP(sysmem_5) {                           /* FreeSysMemory(ptr) */
    (void)a1; (void)a2; (void)a3; (void)sp;
    for (int i = 0; i < MAXREG; i++) if (reg[i].base == a0) {
        reg[i].base = 0;
        if (reg[i].anon) { dc_vm_anon_release(a0, (reg[i].size + 0xFFFFu) & ~0xFFFFu); return 0; }   /* frames back; VA not reused */
    }
    free((void *)(uintptr_t)a0);
    return 0;
}
void *iop_mem(u32 iop_addr, u32 size) {
    for (int i = 0; i < MAXREG; i++)
        if (reg[i].base && iop_addr >= reg[i].base && iop_addr - reg[i].base + size <= reg[i].size) return (void *)(uintptr_t)iop_addr;
    u32 b = (u32)(uintptr_t)sndfi_img - sndfi_lo;   /* module base; [b, b + sndfi_lo) is not stored */
    if (iop_addr >= b + sndfi_lo && iop_addr - b + size <= sndfi_size) return (void *)(uintptr_t)iop_addr;
    return NULL;
}

/* ---------------- intrman / loadcore / sysclib / stdio ---------------- */
IMP(intrman_17) { (void)a1; (void)a2; (void)a3; (void)sp; if (a0) MW(a0) = 0; return 0; }   /* CpuSuspendIntr(&state) */
IMP(intrman_18) { (void)a0; (void)a1; (void)a2; (void)a3; (void)sp; return 0; }             /* CpuResumeIntr(state) */
IMP(loadcore_6) { (void)a0; (void)a1; (void)a2; (void)a3; (void)sp; return 0; }             /* RegisterLibraryEntries */
IMP(loadcore_7) { (void)a0; (void)a1; (void)a2; (void)a3; (void)sp; return 0; }
/* the platform wrote IOP memory [p, p + n): log it like the driver's own stores (after the write) */
void iop_mark(const void *p, u32 n) {
    u32 a = (u32)(uintptr_t)p - ((u32)(uintptr_t)sndfi_img - sndfi_lo + sndfi_dm_lo), e = a + n;
    if (!n) return;
    if ((s32)a < 0) { if ((s32)e <= 0) return; a = 0; }
    for (u32 g = a >> 5; g < IOP_DM_N && g <= (e - 1) >> 5; g++) iop_dm[g] = 1;
}
IMP(sysclib_12) { (void)a3; (void)sp; memcpy((void *)(uintptr_t)a0, (const void *)(uintptr_t)a1, a2); iop_mark((void *)(uintptr_t)a0, a2); return a0; }
IMP(sysclib_14) { (void)a3; (void)sp; memset((void *)(uintptr_t)a0, (int)a1, a2); iop_mark((void *)(uintptr_t)a0, a2); return a0; }
IMP(stdio_4) {                            /* printf: 32-bit varargs, as on the IOP */
    printf("SNDFI: ");
    printf((const char *)(uintptr_t)a0, a1, a2, a3, SARG(sp, 0), SARG(sp, 1), SARG(sp, 2));
    return 0;
}

/* ---------------- threads ---------------- */
#define MAXTH 8
#define IOP_PRIO (PRIO_DEFAULT - 1)       /* IOP threads outrank the EE emulation (separate CPU) */
#define TM_PRIO  (PRIO_DEFAULT - 2)       /* timer ticks outrank the IOP threads (interrupt level) */
typedef struct { int used; u32 entry, stksz, prio; void *stk; semaphore_t wake; kthread_t *k; u32 arg; } th_t;
static th_t th[MAXTH + 1];
static struct { int used, run; u32 prescale, compare, handler, arg; kthread_t *k; uint32_t ticks; } tm;
/* Tick duty (integration12). SNDFI's timer handler wakes its sound thread on every tick, and with the handler only in the
 * iop-timer thread each tick took two KOS thread switches before the sound thread ran (timer in, then the sound thread)
 * plus a semaphore wakeup. Now the IOP thread that waits in SleepThread / DelayThread holds the duty: it waits at the
 * timer's priority until the next deadline (or its own wakeup), runs the due ticks itself under the lock exactly as the
 * timer thread did, and if the handler woke it, returns at once at its own priority. The iop-timer thread runs ticks
 * only while no IOP thread holds the duty (before the first such wait, after the holder parks in sceSifRpcLoop or
 * returns, or while the timer is stopped) and parks on tm_park meanwhile. Ticks run in one thread at a time, at the same
 * deadlines, under the lock, and in the same order relative to the IOP threads' code as before.
 * Behaviour: tests/aica/host_iop_tick.c. */
u32 iop_thread_stack_top(int tid);
static int duty;                          /* tid holding the tick duty; 0: the iop-timer thread (under the lock) */
static semaphore_t tm_park = SEM_INITIALIZER(0);
static uint64_t tm_next, kos_t;           /* deadline of the next tick (us); last KOS heap sample */
extern uint32_t dc_psmem_kos_sample(const char *where) __attribute__((weak));   /* KOS heap low-water (dc_psmem.c) */
static void kos_sample(void) {            /* about every 100 ms of ticks, outside the lock */
    uint64_t now = timer_us_gettime64();
    if (dc_psmem_kos_sample && now - kos_t >= 100000) { kos_t = now; dc_psmem_kos_sample("tick"); }
}
static uint64_t tm_per(void) {            /* period = compare * prescale / 36.864 MHz; 720 * 256 -> 5 ms (200 Hz) */
    static uint32_t cmp, pre; static uint64_t per;
    if (tm.compare != cmp || tm.prescale != pre) { cmp = tm.compare; pre = tm.prescale; per = (uint64_t)cmp * pre * 1000ull / 36864ull; }
    return per ? per : 5000;
}
/* lock held: every tick due now, back to back (the timer thread outranked the IOP threads, so a backlog ran before any
 * of them went on), each next deadline from the compare value the handler returned */
static void ticks_due(void) {
    uint64_t now = timer_us_gettime64();
    while (tm.run && now >= tm_next) {
        u32 r = sndfi_call(tm.handler, tm.arg, 0, 0, 0, iop_thread_stack_top(0) - 0x10);
        if (r) tm.compare = r;
        tm.ticks++;
        tm_next += tm_per();
        now = timer_us_gettime64();
        if (tm_next <= now && now - tm_next > 100000) tm_next = now;   /* fell far behind (debugger/stall): resync */
    }
}
/* Ticks left out. In steady play nearly every tick of the sound thread finds nothing to do (no request, key, note; voices that go on
 * sounding) and each costs two thread switches and a timer interrupt. sndfi_idle() reads that from the driver's own state after a
 * tick; when three ticks in a row ended like that (so two passes, one of them with the status copy, started from it) and nothing came
 * from outside, the next ones up to the first at which a voice can have ended are not run: the thread sleeps over them. Their only
 * effects are counters and the status copy, whose first group the EE marks as read (+1) and waits to see again: settle() adds
 * the counters for the ticks whose time has passed, and the group goes to the EE when it looks (iop_ee_poll, before func_00698D90).
 * Whatever comes from outside (iop_event) ends this: the ticks run again from the next deadline on, at the same times as ever.
 * At most IDLE_MAX in a row. */
#define IDLE_MAX 20u
static struct { u32 *img; u32 dst, src, n; int ok; } shw;   /* last 12416 B status block sent to the EE (sif_copy) */
static u32 skip;                          /* ticks from tm_next on that are left out (the duty holder sleeps over them) */
static int calm, owe, kick;               /* ticks in a row that ended idle; a status copy was left out; the sleeper must look again */
static void settle(void) {                /* lock held: the left-out ticks whose time has come */
    if (!skip) return;
    const uint64_t now = timer_us_gettime64();
    if (now < tm_next) return;
    const uint32_t per = (uint32_t)tm_per(), late = (uint32_t)(now - tm_next);
    u32 k = late / per + 1u;
    if (k > skip) k = skip;
    skip -= k; tm.ticks += k; tm_next += (uint64_t)k * per;
    if (sndfi_skip(k)) owe = 1;
}
static void owed(void) {                  /* lock held: group 0 of the status block, as the copy stores it */
    if (!owe) return;
    owe = 0;
    if (shw.ok) { memcpy((void *)(uintptr_t)shw.dst, (const void *)(uintptr_t)shw.src, 32); memcpy(shw.img, (const void *)(uintptr_t)shw.src, 32); }
}
static void idle_look(void) {             /* lock held, the sound thread has ended a tick: how many of the next to leave out */
    u32 ask[2];
    if (duty && duty != cur_tid) return;  /* the ticks are not this thread's */
    skip = 0;
    if (!shw.ok || !sndfi_idle(ask)) { calm = 0; return; }
    if (calm < 3 && ++calm < 3) return;
    const uint64_t now = timer_us_gettime64();
    if (now >= tm_next) return;
    const uint32_t per = (uint32_t)tm_per(), gap = (uint32_t)(tm_next - now);
    uint32_t left = gap + IDLE_MAX * per;
    for (int c = 0; c < 2; c++) for (uint32_t m = ask[c], v = (uint32_t)c * 24u; m; m >>= 1, v++) if (m & 1) {
        const uint32_t l = aica_sd_left(v);
        if (l < left) left = l;
        if (left <= gap) return;
    }
    skip = (left - gap) / per;
}
void iop_event(void) {                    /* before the change */
    settle();
    owed();
    calm = 0;
    if (skip) { skip = 0; kick = 1; sem_signal(&th[duty].wake); }
}
void iop_ee_poll(void) {
    if (!skip && !owe) return;            /* a tick that runs sends the block itself */
    iop_lock();
    settle();
    owed();
    iop_unlock();
}
static void duty_drop(int me) { if (me && duty == me) { settle(); skip = 0; duty = 0; sem_signal(&tm_park); } }   /* lock held */
/* lock held, in IOP code of thread me about to wait: whether it runs the ticks meanwhile (taking a free duty) */
static int duty_mine(int me) {
    if (!tm.run || me < 1 || me > MAXTH || th[me].k != thd_get_current()) { duty_drop(me); return 0; }
    if (!duty) duty = me;
    return duty == me;
}
IMP(thbase_4) {                           /* CreateThread(param {attr, option, entry, stacksize, priority}) */
    (void)a1; (void)a2; (void)a3; (void)sp;
    for (int i = 1; i <= MAXTH; i++) if (!th[i].used) {
        th[i].used = 1; th[i].entry = MW(a0 + 8); th[i].stksz = MW(a0 + 12); th[i].prio = MW(a0 + 16);
        th[i].stk = memalign(64, th[i].stksz + 0x100);
        sem_init(&th[i].wake, 0);
        return (u32)i;
    }
    return (u32)-1;
}
u32 iop_thread_stack_top(int tid) { return (u32)(uintptr_t)th[tid].stk + th[tid].stksz; }
static void *th_main(void *p) {
    int tid = (int)(uintptr_t)p;
    iop_lock();
    cur_tid = tid;
    sndfi_call(th[tid].entry, th[tid].arg, 0, 0, 0, iop_thread_stack_top(tid) - 0x10);
    duty_drop(tid);
    iop_unlock();
    return NULL;
}
IMP(thbase_6) {                           /* StartThread(tid, arg) */
    (void)a2; (void)a3; (void)sp;
    if (a0 < 1 || a0 > MAXTH || !th[a0].used) return (u32)-1;
    th[a0].arg = a1;
    /* g57 stk: hw 776 B over the three driver threads: 8 KiB (docs/MEMORY_FIT.md 21, i23) */
    kthread_attr_t at = { .create_detached = true, .stack_size = 8192, .prio = IOP_PRIO, .label = "iop" };
    th[a0].k = thd_create_ex(&at, th_main, (void *)(uintptr_t)a0);
    return th[a0].k ? 0 : (u32)-1;
}
IMP(thbase_5) { (void)a1; (void)a2; (void)a3; (void)sp; return 0; }    /* DeleteThread: thread already parked */
IMP(thbase_10) { (void)a1; (void)a2; (void)a3; (void)sp; return 0; }   /* TerminateThread: driver shutdown only */
IMP(thbase_20) { (void)a0; (void)a1; (void)a2; (void)a3; (void)sp; return (u32)cur_tid; }   /* GetThreadId */
IMP(thbase_24) {                          /* SleepThread */
    (void)a0; (void)a1; (void)a2; (void)a3; (void)sp;
    int me = cur_tid, up = 0;
    idle_look();
    for (;;) {                            /* lock held */
        if (!duty_mine(me)) {
            if (up) { thd_set_prio(thd_get_current(), IOP_PRIO); up = 0; }
            iop_unlock();
            sem_wait(&th[me].wake);
            iop_lock();
            break;
        }
        if (!up) { thd_set_prio(thd_get_current(), TM_PRIO); up = 1; }   /* wakes for a tick as the timer would */
        uint64_t dl = tm_next + (skip ? (uint64_t)skip * tm_per() : 0);
        iop_unlock();
        uint64_t now = timer_us_gettime64();
        int woke = dl > now ? sem_wait_timed(&th[me].wake, ((uint32_t)(dl - now) + 999u) / 1000u) == 0
                            : sem_trywait(&th[me].wake) == 0;
        if (!woke) kos_sample();
        iop_lock();
        if (kick) {                       /* iop_event: wait for the next tick again */
            kick = 0;
            if (!woke) sem_trywait(&th[me].wake);
            continue;
        }
        settle();
        if (woke) { skip = 0; calm = 0; break; }   /* another IOP thread woke it: it runs, so do the ticks */
        if (skip) continue;               /* the sleep ended early */
        cur_tid = me;
        ticks_due();
        if (sem_trywait(&th[me].wake) == 0) break;   /* the handler woke this thread */
    }
    if (up) thd_set_prio(thd_get_current(), IOP_PRIO);
    cur_tid = me;
    return 0;
}
IMP(thbase_26) {                          /* iWakeupThread(tid) */
    (void)a1; (void)a2; (void)a3; (void)sp;
    if (a0 >= 1 && a0 <= MAXTH && th[a0].used) sem_signal(&th[a0].wake);
    return 0;
}
IMP(thbase_33) {                          /* DelayThread(usec) */
    (void)a1; (void)a2; (void)a3; (void)sp;
    int me = cur_tid;
    unsigned ms = a0 < 1000 ? 1 : a0 / 1000;
    if (!duty_mine(me)) {
        iop_unlock();
        thd_sleep(ms);
        iop_lock();
        cur_tid = me;
        return 0;
    }
    /* the duty holder: the same sleep, in steps that end at tick deadlines, running those ticks */
    thd_set_prio(thd_get_current(), TM_PRIO);
    uint64_t end = timer_ms_gettime64() + ms;
    for (int tick = 1;;) {                /* lock held */
        uint64_t dl = tm_next;
        iop_unlock();
        uint64_t nms = timer_ms_gettime64(), now = timer_us_gettime64();
        unsigned w = end > nms ? (unsigned)(end - nms) : 0;
        if (tick) { uint64_t t = dl > now ? (dl - now + 999) / 1000 : 0; if (t < w) w = (unsigned)t; }
        if (w) thd_sleep(w);
        if (tick && timer_us_gettime64() >= dl) kos_sample();
        iop_lock();
        cur_tid = me;
        if ((tick = duty_mine(me))) ticks_due();
        if (timer_ms_gettime64() >= end) break;
    }
    thd_set_prio(thd_get_current(), IOP_PRIO);
    return 0;
}
/* IOP system clock = 36.864 MHz. The driver asks for the time and converts it twice a tick: both keep the last value with its remainder
 * and add the difference with 32-bit divisions by constants (the 64-bit ones are library loops); exact. Under the IOP lock. */
static uint64_t us_to_clock(uint64_t us) {                /* us * 36864 / 1000 = us * 36 + us * 108 / 125 */
    static uint64_t us0, c0; static uint32_t r0;
    const uint64_t d = us - us0;
    if (d < 1u << 25) { const uint32_t t = (uint32_t)d * 108u + r0, q = t / 125u; c0 += (uint32_t)d * 36u + q; r0 = t - q * 125u; }
    else { c0 = us * 4608ull / 125ull; r0 = (uint32_t)(us * 4608ull - c0 * 125ull); }
    us0 = us;
    return c0;
}
static void clock_to_us(uint64_t c, uint32_t *sec, uint32_t *usec) {   /* c * 1000 / 36864 = c * 125 / 4608 */
    static uint64_t c0; static uint32_t s0, u0, r0;
    const uint64_t d = c - c0;
    if (d < 1u << 25) { const uint32_t t = (uint32_t)d * 125u + r0, q = t / 4608u; r0 = t - q * 4608u; u0 += q; while (u0 >= 1000000u) { u0 -= 1000000u; s0++; } }
    else { const uint64_t us = c * 125ull / 4608ull; r0 = (uint32_t)(c * 125ull - us * 4608ull); s0 = (uint32_t)(us / 1000000ull); u0 = (uint32_t)(us % 1000000ull); }
    c0 = c; *sec = s0; *usec = u0;
}
IMP(thbase_34) {                          /* GetSystemTime(iop_sys_clock_t *) */
    (void)a1; (void)a2; (void)a3; (void)sp;
    uint64_t c = us_to_clock(timer_us_gettime64());
    MW(a0) = (u32)c; MW(a0 + 4) = (u32)(c >> 32);
    return 0;
}
IMP(thbase_40) {                          /* SysClock2USec(clock *, u32 *sec, u32 *usec) */
    (void)a3; (void)sp;
    uint32_t s, u;
    clock_to_us((uint64_t)MW(a0) | (uint64_t)MW(a0 + 4) << 32, &s, &u);
    MW(a1) = s; MW(a2) = u;
    return 0;
}

/* ---------------- hard timer (state and tick duty: threads section) ---------------- */
IMP(timrman_4) { (void)a0; (void)a1; (void)a3; (void)sp; tm.used = 1; tm.prescale = a2 ? a2 : 1; return 1; }   /* AllocHardTimer */
IMP(timrman_6) { (void)a0; (void)a1; (void)a2; (void)a3; (void)sp; tm.run = 0; tm.used = 0; sem_signal(&tm_park); return 0; }   /* FreeHardTimer */
IMP(timrman_22) { (void)a0; (void)a1; (void)a2; (void)sp; if (a3) tm.prescale = a3; return 0; }              /* SetupHardTimer */
IMP(timrman_20) { (void)a0; (void)sp; tm.compare = a1; tm.handler = a2; tm.arg = a3; return 0; }             /* SetTimerHandler */
static void *timer_main(void *p) {      /* the ticks while no IOP thread has the duty */
    (void)p;
    iop_lock();
    while (tm.run) {
        if (duty) { iop_unlock(); sem_wait(&tm_park); iop_lock(); continue; }
        uint64_t dl = tm_next, now = timer_us_gettime64();
        if (dl > now) { iop_unlock(); thd_sleep((unsigned)((dl - now + 999) / 1000)); kos_sample(); iop_lock(); continue; }
        ticks_due();
    }
    iop_unlock();
    return NULL;
}
IMP(timrman_23) {                         /* StartHardTimer */
    (void)a0; (void)a1; (void)a2; (void)a3; (void)sp;
    tm.run = 1;
    tm_next = timer_us_gettime64() + tm_per();
    kthread_attr_t at = { .create_detached = true, .stack_size = 8192, .prio = TM_PRIO, .label = "iop-timer" };
    tm.k = thd_create_ex(&at, timer_main, NULL);
    return 0;
}
uint32_t iop_timer_ticks(void) { return tm.ticks; }

/* ---------------- SIF ---------------- */
#define MAXSRV 4
static struct { u32 sid, func, buf; int tid; } srv[MAXSRV];
IMP(sifcmd_14) { (void)a0; (void)a1; (void)a2; (void)a3; (void)sp; return 0; }   /* sceSifInitRpc */
IMP(sifcmd_19) { (void)a0; (void)a1; (void)a2; (void)a3; (void)sp; return 0; }   /* sceSifSetRpcQueue */
IMP(sifcmd_17) {                          /* sceSifRegisterRpc(sd, sid, func, buf, cfunc, cbuf, qd) */
    (void)a0; (void)a3;
    for (int i = 0; i < MAXSRV; i++) if (!srv[i].sid) {
        srv[i].sid = a1; srv[i].func = a2; srv[i].buf = a3; srv[i].tid = cur_tid;
        (void)sp;
        return 0;
    }
    return (u32)-1;
}
IMP(sifcmd_22) {                          /* sceSifRpcLoop: requests are delivered by iop_rpc_call; park forever */
    (void)a0; (void)a1; (void)a2; (void)a3; (void)sp;
    semaphore_t never; sem_init(&never, 0);
    duty_drop(cur_tid);
    iop_unlock();
    for (;;) sem_wait(&never);
    return 0;
}
IMP(sifcmd_24) { (void)a0; (void)a1; (void)a2; (void)a3; (void)sp; return 0; }
IMP(sifcmd_25) { (void)a0; (void)a1; (void)a2; (void)a3; (void)sp; return 0; }
#ifdef IOP_DM_CHECK                      /* with an irx2c.py --check driver only (tests/aica): a group changed without a mark */
void iop_dm_check(u32 off);
#endif
int iop_rpc_ready(u32 sid) { for (int i = 0; i < MAXSRV; i++) if (srv[i].sid == sid) return 1; return 0; }
int iop_rpc_call(u32 sid, u32 fno, const void *send, u32 ssize, void *recv, u32 rsize) {
    for (int i = 0; i < MAXSRV; i++) if (srv[i].sid == sid) {
        iop_lock();
        const void *b0;
        if (sid == 0x53465356u && send && recv && ssize == 0xA40 && (b0 = sndfi_batch0(send))) {   /* the batch of most updates */
            memcpy(recv, b0, rsize);
            iop_unlock();
            return 1;
        }
        iop_event();
        if (sid == 0x534E4446u) shw.ok = 0;       /* SNDF init/registration: the EE may have cleared its mirror */
        int me = cur_tid;
        cur_tid = srv[i].tid;
        if (send && ssize) { memcpy((void *)(uintptr_t)srv[i].buf, send, ssize); iop_mark((void *)(uintptr_t)srv[i].buf, ssize); }
        /* below the frames of the server thread parked in sceSifRpcLoop, like the IOP's own dispatch from that loop */
        u32 r = sndfi_call(srv[i].func, fno, srv[i].buf, ssize, 0, iop_thread_stack_top(srv[i].tid) - 0x100);
        if (recv && rsize && r) memcpy(recv, (const void *)(uintptr_t)r, rsize);
        cur_tid = me;
        iop_unlock();
        return 1;
    }
    return 0;
}
/* EE addresses in SIF DMA descriptors are physical; PS2 data-window VAs are below 0x02000000 and SH-4 RAM is
 * reachable through P1 (same rule as dc_rna.c). */
static void *ee_ptr(u32 a) {
    a &= 0x0FFFFFFFu;
    if ((a & 0x0F000000u) == 0x0C000000u) a |= 0x80000000u;
    return (void *)(uintptr_t)a;
}
/* The SNDFI sound thread copies its 12416 B status block to the EE mirror (0x8B4F00) 100 times a second, and between two
 * copies only a few words change (DR measurement: about one per copy, the status word at +0, which the EE also writes;
 * the EE clears the whole block at init). Only the 32-byte groups the driver stored to since the last copy (iop_dm[],
 * iop_rt.h) are compared with a shadow of the last block sent, and only changed ones are stored to the EE. Group 0 is
 * always stored (the EE's own writes land there); every SNDF RPC (init, buffer registration) drops the shadow, so an
 * EE-side clear is followed by a full copy. The EE sees the same bytes at the same moments as with a plain copy.
 * Comparing the whole block read 24 KiB through the 16 KiB operand cache on every copy. Identity: tests/aica/host_eq.sh */
#define SH_MIN 4096u
#ifndef DM_OF       /* the store log of the block at s (tests/aica/host_sifcopy_eq.c has its own) */
#define DM_OF(s, n) ((u32)(uintptr_t)(s) == (u32)(uintptr_t)sndfi_img - sndfi_lo + sndfi_dm_lo && (n) == IOP_DM_S ? iop_dm : NULL)
#endif
static void sif_copy(void *dst, const void *src, u32 n) {
    u32 *d = dst; const u32 *s = src;
    u8 *dm = n < SH_MIN || (n & 31) || ((uintptr_t)d & 3) || ((uintptr_t)s & 3) ? NULL : DM_OF(s, n);
    if (!dm) { memcpy(dst, src, n); return; }
    owe = 0;
    if (!shw.img || shw.n != n) { free(shw.img); shw.img = memalign(32, n); shw.n = n; shw.ok = 0; if (!shw.img) { shw.n = 0; memcpy(dst, src, n); return; } }
    if (!shw.ok || shw.dst != (u32)(uintptr_t)d || shw.src != (u32)(uintptr_t)s) {
        memset(dm, 0, n >> 5);
        memcpy(dst, src, n); memcpy(shw.img, src, n);
        shw.dst = (u32)(uintptr_t)d; shw.src = (u32)(uintptr_t)s; shw.ok = 1;
        return;
    }
    u32 *h = shw.img;
    dm[0] = 0;
    memcpy(d, s, 32); memcpy(h, s, 32);               /* group 0 always: the EE's own writes land there */
    for (u32 g = 0; g < n >> 5; g += 32) {            /* a line of marks at a time (iop_dm is 32-byte aligned, IOP_DM_N a multiple) */
        const u32 __attribute__((may_alias)) *m = (const void *)(dm + g);
        if (!(m[0] | m[1] | m[2] | m[3] | m[4] | m[5] | m[6] | m[7])) continue;
        for (u32 j = g; j < g + 32 && j < n >> 5; j++) {
            if (!dm[j]) continue;
            dm[j] = 0;                                /* before the group is read */
            const u32 *p = s + j * 8; u32 *q = h + j * 8;
            if (((p[0] ^ q[0]) | (p[1] ^ q[1]) | (p[2] ^ q[2]) | (p[3] ^ q[3]) |
                 (p[4] ^ q[4]) | (p[5] ^ q[5]) | (p[6] ^ q[6]) | (p[7] ^ q[7])) != 0) { memcpy(d + j * 8, p, 32); memcpy(q, p, 32); }
        }
    }
#ifdef IOP_DM_CHECK
    for (u32 k = 0; k < n / 4; k++) if (h[k] != s[k]) { iop_dm_check(k * 4); break; }
#endif
}
IMP(sifman_7) {                           /* sceSifSetDma(desc {src, dest, size, attr} x n, n): IOP -> EE */
    (void)a2; (void)a3; (void)sp;
    for (u32 i = 0; i < a1; i++) {
        u32 d = a0 + i * 16;
        sif_copy(ee_ptr(MW(d + 4)), (const void *)(uintptr_t)MW(d), MW(d + 8));
    }
    return 1;
}
IMP(sifman_8) { (void)a0; (void)a1; (void)a2; (void)a3; (void)sp; return (u32)-1; }   /* sceSifDmaStat: done */

/* ---------------- module start ---------------- */
static int started;
int iop_sndfi_start(void) {
    if (started) return 0;
    started = 1;
    sndfi_relocate();
    /* thread 0 = loader context (module entry, timer handler) */
    th[0].used = 1; th[0].stksz = 0x2000; th[0].stk = memalign(64, th[0].stksz + 0x100);
    iop_lock();
    cur_tid = 0;
    u32 r = sndfi_call(sndfi_entry(), 0, 0, 0, 0, iop_thread_stack_top(0) - 0x10);   /* argc 0 = load */
    iop_unlock();
    printf("IOP: SNDFI.IRX start -> %lu (image %p, %#lx bytes)\n", (unsigned long)r, (void *)sndfi_img, (unsigned long)sndfi_size);
    thd_pass();
    return (int)r;
}
