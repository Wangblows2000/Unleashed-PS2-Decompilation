/* SIF RPC client entry points (see dc_sifrpc.h). Client struct (SifRpcClientData, verified from
 * sceSifCallRpc 0x65C330): +0x00 pkt_addr, +0x04 rpc_id, +0x08 sema_id, +0x0C mode, +0x10 command (bound rpc
 * number), +0x14 buff, +0x18 cbuff, +0x1C end_function, +0x20 end_param, +0x24 server (non-zero = bound). */
#include "dc_sifrpc.h"
#include "dc_ps2k.h"
#include <stdio.h>
#include <arch/irq.h>
#include <kos/thread.h>

#define MAX_SRV 32
static struct { uint32_t id; dc_rpc_fn *fn; const char *name; uint32_t calls; } srv[MAX_SRV];
static int nsrv;
#ifndef DC_NOSTATS
static uint32_t fcount[16][32];   /* per-server call histogram by fno (low 5 bits), watchdog diagnostics */
#endif

void dc_sifrpc_register(uint32_t rpc_id, dc_rpc_fn *fn, const char *name) {
    if (nsrv < MAX_SRV) { srv[nsrv].id = rpc_id; srv[nsrv].fn = fn; srv[nsrv].name = name; nsrv++; }
}
#pragma weak dc_rpc_pad_init
#pragma weak dc_rpc_sound_init
#pragma weak dc_rpc_mc_init
#pragma weak dc_rpc_cdvd_init
#pragma weak dc_rpc_cri_init
static void init(void) {
    static int done;
    if (done) return;
    done = 1;
    if (dc_rpc_pad_init) dc_rpc_pad_init();
    if (dc_rpc_sound_init) dc_rpc_sound_init();
    if (dc_rpc_mc_init) dc_rpc_mc_init();
    if (dc_rpc_cdvd_init) dc_rpc_cdvd_init();
    if (dc_rpc_cri_init) dc_rpc_cri_init();
}
static int find(uint32_t id) {
    for (int i = 0; i < nsrv; i++) if (srv[i].id == id) return i;
    return -1;
}

#define CD(o) (*(volatile uint32_t *)(uintptr_t)(cd + (o)))
/* sceSifBindRpc(cd, rpc_number, mode): bound when a native server exists. Unknown ids stay unbound exactly
 * like an IOP without that module (callers poll cd->server) -- reported once so the stall is visible. */
uint32_t dc_sceSifBindRpc(uint32_t cd, uint32_t rpc_number, uint32_t mode) {
    int k;
    (void)mode;
    init();
    k = find(rpc_number);
    CD(0x10) = rpc_number; CD(0x04) = 0; CD(0x00) = 0;
    if (k < 0) {
        static uint32_t told[16]; static int nt; int seen = 0;
        for (int i = 0; i < nt; i++) seen |= told[i] == rpc_number;
        if (!seen && nt < 16) { told[nt++] = rpc_number; printf("SIFRPC: bind %08x: no native server (client keeps polling)\n", (unsigned)rpc_number); }
        CD(0x24) = 0;
        return 0;
    }
    CD(0x24) = 0x80000000u | (uint32_t)(k + 1);   /* opaque non-zero server handle (never dereferenced by clients) */
    CD(0x14) = 0; CD(0x18) = 0;
    return 0;
}
/* Deferred calls (dc_sifrpc.h). Servers run on the calling thread, and two game threads can be inside RPCs at the same
 * time (e.g. the main thread in libmc while the sound thread calls the sound server), so the call in progress is kept
 * per thread: one slot per active dc_sceSifCallRpc, owner = the calling kthread (newest slot wins when a server itself
 * makes an RPC on the same thread). */
#define MAX_PEND 4
#define MAX_CALL 8
static struct { uint32_t cd, end_func, ef_arg; volatile uint8_t used, done, stored; } pend[MAX_PEND];
static struct { kthread_t *thd; uint32_t cd, mode, token, seq; } calls[MAX_CALL];
static uint32_t call_seq;
static int call_cur(void) {   /* slot of the innermost call on this thread, -1 if none (interrupts disabled by caller) */
    kthread_t *t = thd_get_current(); int best = -1;
    for (int i = 0; i < MAX_CALL; i++)
        if (calls[i].thd == t && (best < 0 || calls[i].seq > calls[best].seq)) best = i;
    return best;
}
uint32_t dc_sifrpc_defer(void) {
    irq_mask_t m = irq_disable();
    int c = call_cur();
    uint32_t tok = c < 0 ? 0 : calls[c].token;
    if (c >= 0 && !tok && (calls[c].mode & 1))   /* NOWAIT call: may complete later; blocking calls complete now */
        for (int i = 0; i < MAX_PEND; i++)
            if (!pend[i].used) { pend[i].used = 1; pend[i].done = pend[i].stored = 0; pend[i].cd = calls[c].cd; tok = calls[c].token = (uint32_t)i + 1; break; }
    irq_restore(m);
    return tok;   /* 0 when blocking, outside a server call, or the table is full: the server completes synchronously */
}
void dc_sifrpc_complete(uint32_t token) {
    if (!token || token > MAX_PEND || !pend[token - 1].used) return;
    irq_mask_t m = irq_disable();
    int stored = pend[token - 1].stored;
    uint32_t ef = pend[token - 1].end_func, arg = pend[token - 1].ef_arg;
    pend[token - 1].done = 1;
    if (stored) pend[token - 1].used = 0;   /* else dc_sceSifCallRpc has not returned yet: it runs the end function */
    irq_restore(m);
    if (stored && ef) dc_ps2k_post_call(ef, arg);
}

/* sceSifCallRpc(cd, fno, mode, send, ssize, recv, rsize, end_func, [sp+0] end_param) */
uint32_t dc_sceSifCallRpc(uint32_t cd, uint32_t fno, uint32_t mode, uint32_t send, uint32_t ssize, uint32_t recv,
                          uint32_t rsize, uint32_t end_func) {
#ifndef DC_RELEASE
    { extern void dc_stack_check(const char *); dc_stack_check(__func__); }
#endif
    uint32_t h = CD(0x24);
    int k = (h & 0x80000000u) ? (int)(h & 0xFF) - 1 : -1;
    if (k < 0 || k >= nsrv) {
        printf("SIFRPC: call fno %u on unbound client %08x (rpc %08x)\n", (unsigned)fno, (unsigned)cd, (unsigned)CD(0x10));
        return (uint32_t)-1;
    }
    srv[k].calls++;
#ifndef DC_NOSTATS
    if (k < 16) fcount[k][fno & 31]++;
#endif
    uint32_t ef_arg = end_func ? *(volatile uint32_t *)(uintptr_t)dc_mips_argsp : 0;   /* arg 9: caller's stack */
    if (end_func) { CD(0x1C) = end_func; CD(0x20) = ef_arg; }
    int c = -1;
    {
        irq_mask_t m = irq_disable();
        for (int i = 0; i < MAX_CALL; i++)
            if (!calls[i].thd) { c = i; calls[i].thd = thd_get_current(); calls[i].cd = cd; calls[i].mode = mode; calls[i].token = 0; calls[i].seq = ++call_seq; break; }
        irq_restore(m);
        if (c < 0) printf("SIFRPC: %d nested/concurrent calls, fno %u completes synchronously\n", MAX_CALL, (unsigned)fno);
    }
    srv[k].fn(fno, (void *)(uintptr_t)send, ssize, (void *)(uintptr_t)recv, rsize);
    uint32_t token = 0;
    if (c >= 0) { irq_mask_t m = irq_disable(); token = calls[c].token; calls[c].thd = NULL; irq_restore(m); }
    if (token) {   /* deferred: the end function runs at dc_sifrpc_complete (or now, if that already happened) */
        uint32_t t = token - 1;
        irq_mask_t m = irq_disable();
        int done = pend[t].done;
        if (done) pend[t].used = 0; else { pend[t].end_func = end_func; pend[t].ef_arg = ef_arg; pend[t].stored = 1; }
        irq_restore(m);
        if (!done) return 0;
    }
    if (end_func) {   /* completion callback (interrupt context on PS2) */
        void *f = mips_resolve(end_func);
        if (f) CALL1(f, ef_arg);
    }
    return 0;
}
/* sceSifCheckStatRpc(cd): 1 while a deferred call of this client is in flight (other calls complete synchronously). */
uint32_t dc_sceSifCheckStatRpc(uint32_t cd) {
    for (int i = 0; i < MAX_PEND; i++) if (pend[i].used && !pend[i].done && pend[i].cd == cd) return 1;
    return 0;
}

/* Watchdog report: which native RPC servers the game is calling and how often (a polling loop shows here). */
void dc_sifrpc_stats(void) {
    for (int i = 0; i < nsrv && i < 16; i++) {
        if (!srv[i].calls) continue;
        printf("SIFRPC %08x %-8s calls %lu:", (unsigned)srv[i].id, srv[i].name ? srv[i].name : "?", (unsigned long)srv[i].calls);
#ifndef DC_NOSTATS
        for (int f = 0; f < 32; f++) if (fcount[i][f]) printf(" f%d=%lu", f, (unsigned long)fcount[i][f]);
#endif
        printf("\n");
    }
}
