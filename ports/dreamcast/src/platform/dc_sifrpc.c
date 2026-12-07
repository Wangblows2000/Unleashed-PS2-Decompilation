/* SIF RPC client entry points (see dc_sifrpc.h). Client struct (SifRpcClientData, verified from
 * sceSifCallRpc 0x65C330): +0x00 pkt_addr, +0x04 rpc_id, +0x08 sema_id, +0x0C mode, +0x10 command (bound rpc
 * number), +0x14 buff, +0x18 cbuff, +0x1C end_function, +0x20 end_param, +0x24 server (non-zero = bound). */
#include "dc_sifrpc.h"
#include "dc_ps2k.h"
#include <stdio.h>

#define MAX_SRV 32
static struct { uint32_t id; dc_rpc_fn *fn; const char *name; uint32_t calls; } srv[MAX_SRV];
static int nsrv;
static uint32_t fcount[16][32];   /* per-server call histogram by fno (low 5 bits), watchdog diagnostics */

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
/* sceSifCallRpc(cd, fno, mode, send, ssize, recv, rsize, end_func, [sp+0] end_param) */
uint32_t dc_sceSifCallRpc(uint32_t cd, uint32_t fno, uint32_t mode, uint32_t send, uint32_t ssize, uint32_t recv,
                          uint32_t rsize, uint32_t end_func) {
    { extern void dc_stack_check(const char *); dc_stack_check(__func__); }
    uint32_t h = CD(0x24);
    int k = (h & 0x80000000u) ? (int)(h & 0xFF) - 1 : -1;
    (void)mode;
    if (k < 0 || k >= nsrv) {
        printf("SIFRPC: call fno %u on unbound client %08x (rpc %08x)\n", (unsigned)fno, (unsigned)cd, (unsigned)CD(0x10));
        return (uint32_t)-1;
    }
    srv[k].calls++;
    if (k < 16) fcount[k][fno & 31]++;
    srv[k].fn(fno, (void *)(uintptr_t)send, ssize, (void *)(uintptr_t)recv, rsize);
    if (end_func) {   /* completion callback (interrupt context on PS2); arg 9 is on the caller's stack */
        uint32_t ef_arg = *(volatile uint32_t *)(uintptr_t)dc_mips_argsp;
        CD(0x1C) = end_func; CD(0x20) = ef_arg;
        void *f = mips_resolve(end_func);
        if (f) CALL1(f, ef_arg);
    }
    return 0;
}
/* sceSifCheckStatRpc(cd): 1 while the call is in flight. Calls complete synchronously -> always 0. */
uint32_t dc_sceSifCheckStatRpc(uint32_t cd) { (void)cd; return 0; }

/* Watchdog report: which native RPC servers the game is calling and how often (a polling loop shows here). */
void dc_sifrpc_stats(void) {
    for (int i = 0; i < nsrv && i < 16; i++) {
        if (!srv[i].calls) continue;
        printf("SIFRPC %08x %-8s calls %lu:", (unsigned)srv[i].id, srv[i].name ? srv[i].name : "?", (unsigned long)srv[i].calls);
        for (int f = 0; f < 32; f++) if (fcount[i][f]) printf(" f%d=%lu", f, (unsigned long)fcount[i][f]);
        printf("\n");
    }
}
