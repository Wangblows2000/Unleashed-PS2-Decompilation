/* Sega sound driver (SNDF/SFSV) and SCE libsd remote (sdr) servers for the Dreamcast.
 * SNDF 0x534E4446 and SFSV 0x53465356 are served by the ORIGINAL IOP driver SNDFI.IRX (AOT-translated by
 * src/aica/tools/irx2c.py, environment src/aica/iop_env.c); its libsd calls drive the AICA (aica_sd.c).
 * The libsd remote server (sdrdrv protocol, RPC 0x80000701) maps the EE's rSd* commands onto the same libsd
 * implementation: the EE uses it to transfer SE bank wave data (rSdVoiceTrans 0x80D0, staged in IOP memory).
 * EE sceSifSetDma transfers into IOP memory (bank tables, VoiceTrans staging) are delivered by dc_sndf_setdma. */
#include <kos.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <malloc.h>
#include "iop_rt.h"
#include "iop_env.h"
#include "aica_sd.h"

static int up;
static void *iop_or_heap(uint32_t a, uint32_t n, int create);
static void start(void) {
    if (up) return;
    up = 1;
    aica_sd_init();
    iop_sndfi_start();
    /* the module's RPC server threads register SNDF and SFSV from their own threads: wait for both */
    for (int i = 0; i < 200 && !(iop_rpc_ready(0x534E4446u) && iop_rpc_ready(0x53465356u)); i++) thd_sleep(1);
    if (!iop_rpc_ready(0x534E4446u) || !iop_rpc_ready(0x53465356u)) printf("SNDF: RPC servers did not register\n");
}

int dc_sndf_rpc(uint32_t sid, uint32_t fno, void *send, uint32_t ssize, void *recv, uint32_t rsize) {
    start();
    return iop_rpc_call(sid, fno, send, ssize, recv, rsize);
}

/* sdrdrv: send = {cmd, p1..p6} (0x40 bytes), reply word 0 = return value */
int dc_sdr_rpc(uint32_t fno, void *send, uint32_t ssize, void *recv, uint32_t rsize) {
    const uint32_t *s = send;
    uint32_t r = 0;
    (void)ssize;
    start();
    iop_lock();
    switch (fno & 0xFFF0u) {
    case 0x8000: r = 0; break;                                                       /* rSdInit */
    case 0x8010: aica_sd_set_param(s[1], s[2]); break;                               /* rSdSetParam */
    case 0x8020: r = aica_sd_get_param(s[1]); break;                                 /* rSdGetParam */
    case 0x8030: aica_sd_set_switch(s[1], s[2]); break;                              /* rSdSetSwitch */
    case 0x8040: r = aica_sd_get_switch(s[1]); break;                                /* rSdGetSwitch */
    case 0x8050: aica_sd_set_addr(s[1], s[2]); break;                                /* rSdSetAddr */
    case 0x8070: break;                                                              /* rSdSetCoreAttr */
    case 0x80D0: {                                                                   /* rSdVoiceTrans(ch, mode, iop, spu, size) */
        void *p = iop_or_heap(s[3], s[5], 0);
        if (!p) { printf("SDR: VoiceTrans source %#lx+%#lx is not IOP memory\n", (unsigned long)s[3], (unsigned long)s[5]); r = (uint32_t)-1; }
        else r = (uint32_t)aica_sd_voice_trans((int)s[1], s[2], p, s[4], s[5]);
        break;
    }
    case 0x80F0: case 0x8100: r = 1; break;                                          /* transfer status: done (synchronous) */
    case 0x8130: case 0x8150: r = 0; break;                                          /* effect attr / clear work area: no reverb */
    default: {
        static uint32_t seen[16]; static int n; int k = 0;
        for (int i = 0; i < n; i++) k |= seen[i] == (fno & 0xFFF0u);
        if (!k && n < 16) { seen[n++] = fno & 0xFFF0u; printf("SDR: rSd command %#lx not implemented\n", (unsigned long)fno); }
    }
    }
    iop_unlock();
    if (recv && rsize >= 4) { memset(recv, 0, rsize > 0x40 ? 0x40 : rsize); ((uint32_t *)recv)[0] = r; }
    return 1;
}

/* IOP heap staging. The EE stages SE bank wave data through a buffer it gets from sceSifAllocIopHeap
 * (func_00660720 -> IOPHEAP RPC 0x80000003, served by dc_rpc_iop.c with addresses in [0x100000,0x200000) and no
 * memory behind them). EE SetDma into that range and rSdVoiceTrans reading from it are backed here by on-demand
 * windows keyed by IOP address. */
#define HEAP_LO 0x00100000u
#define HEAP_HI 0x00200000u
static struct { uint32_t a, n; uint8_t *p; } win[8];
static void *heap_ptr(uint32_t a, uint32_t n, int create) {
    if (a < HEAP_LO || a + n > HEAP_HI) return NULL;
    for (int i = 0; i < 8; i++) if (win[i].p && a >= win[i].a && a + n <= win[i].a + win[i].n) return win[i].p + (a - win[i].a);
    if (!create) return NULL;
    for (int i = 0; i < 8; i++) if (win[i].p && a >= win[i].a && a < win[i].a + win[i].n) {   /* grow */
        uint32_t nn = a + n - win[i].a;
        uint8_t *q = realloc(win[i].p, nn);
        if (!q) return NULL;
        printf("SNDF: IOP heap staging window %#lx grows %lu -> %lu B\n", (unsigned long)win[i].a, (unsigned long)win[i].n, (unsigned long)nn);
        win[i].p = q; win[i].n = nn;
        return q + (a - win[i].a);
    }
    for (int i = 0; i < 8; i++) if (!win[i].p) {
        uint32_t nn = (n + 0xFFFu) & ~0xFFFu;   /* 4 KiB granules (was 64 KiB minimum: 0x180000 holds 32 B) */
        if (a + nn > HEAP_HI) nn = HEAP_HI - a;
        if (!(win[i].p = memalign(32, nn))) return NULL;
        win[i].a = a; win[i].n = nn;
        printf("SNDF: IOP heap staging window %#lx %lu B (first transfer %lu B)\n", (unsigned long)a, (unsigned long)nn, (unsigned long)n);
        return win[i].p;
    }
    printf("SNDF: IOP heap staging windows exhausted (%#lx)\n", (unsigned long)a);
    return NULL;
}
static void *iop_or_heap(uint32_t a, uint32_t n, int create) {
    void *p = iop_mem(a, n);
    return p ? p : heap_ptr(a, n, create);
}
/* sceSifFreeIopHeap (dc_rpc_iop.c): the block's staging windows are freed with it. rSdVoiceTrans is synchronous here
 * (status = done), so nothing reads a window after the EE has given the block back. */
void dc_sndf_heap_free(uint32_t a, uint32_t n) {
    iop_lock();
    for (int i = 0; i < 8; i++) if (win[i].p && win[i].a >= a && win[i].a - a < n) {
        printf("SNDF: IOP heap %#lx +%lu freed: staging window %#lx %lu B released\n", (unsigned long)a, (unsigned long)n,
               (unsigned long)win[i].a, (unsigned long)win[i].n);
        free(win[i].p); win[i].p = NULL; win[i].a = win[i].n = 0;
    }
    iop_sysmem_report("IOP heap free");
    iop_unlock();
}

/* EE -> IOP DMA (bank IOP parts, VoiceTrans staging) */
int dc_sndf_setdma(uint32_t src, uint32_t dst, uint32_t size) {
    void *d = up ? iop_or_heap(dst, size, 1) : NULL;
    if (!d) return 0;
    uint32_t a = src & 0x0FFFFFFFu;
    if ((a & 0x0F000000u) == 0x0C000000u) a |= 0x80000000u;
    memcpy(d, (const void *)(uintptr_t)a, size);
    return 1;
}
