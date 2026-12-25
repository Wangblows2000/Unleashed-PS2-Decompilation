/* Sega sound driver (SNDF/SFSV) and SCE libsd remote (sdr) servers for the Dreamcast.
 * SNDF 0x534E4446 and SFSV 0x53465356 are served by the ORIGINAL IOP driver SNDFI.IRX (AOT-translated by
 * src/aica/tools/irx2c.py, environment src/aica/iop_env.c); its libsd calls drive the AICA (aica_sd.c).
 * The libsd remote server (sdrdrv protocol, RPC 0x80000701) maps the EE's rSd* commands onto the same libsd
 * implementation: the EE uses it to transfer SE bank wave data (rSdVoiceTrans 0x80D0, staged in IOP memory).
 * EE sceSifSetDma transfers into IOP memory (bank tables, VoiceTrans staging) are delivered by dc_sndf_setdma.
 * SE bank wave data (the SPU part) never passes through the EE copy: it is read from SEBANK.BIN at rSdVoiceTrans time
 * (see "SE bank wave data" below). */
#include <kos.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <malloc.h>
#include "iop_rt.h"
#include "iop_env.h"
#include "aica_sd.h"
#include "sebank.h"
#include "../mem/dc_vmem.h"   /* dc_vm_anon_carve: IOP staging windows out of the ANON pool */

static int up;
static void *iop_or_heap(uint32_t a, uint32_t n, int create);
static int voice_trans_pack(const uint32_t *s, int *r);
extern int dc_ps2k_io_begin(void) __attribute__((weak));   /* src/platform/dc_ps2k_thread.c (game link only) */
extern void dc_ps2k_io_end(int me) __attribute__((weak));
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
    if ((fno & 0xFFF0u) == 0x80D0u) {                                                /* SE wave chunk staged from the pack */
        int rr;
        if (voice_trans_pack(s, &rr)) {
            if (recv && rsize >= 4) { memset(recv, 0, rsize > 0x40 ? 0x40 : rsize); ((uint32_t *)recv)[0] = (uint32_t)rr; }
            return 1;
        }
    }
    iop_lock();
    iop_event();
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
static struct { uint32_t a, n; uint8_t *p; uint8_t carved; } win[8];
/* Staging windows of 32 KiB and more (the 192 KiB SE bank buffer) come out of the ANON pool, not the KOS heap: the
 * pool owns all KOS heap but PSHEAP_RESERVE_ANON, so a 192 KiB malloc failed at 16 MiB ("Out of memory ... diff
 * 196608", "VoiceTrans source ... is not IOP memory", no SE bank and stage loads that never reach CHN.AIX). The frames
 * are charged to the pool only while the window exists (freed with the IOP heap block, after the upload). */
static void *stage_alloc(uint32_t n, uint8_t *carved) {
    void *p = n >= 0x8000u ? dc_vm_anon_carve(n) : NULL;
    *carved = p != NULL;
    return p ? p : memalign(32, n);
}
static void stage_free(void *p, uint8_t carved) { if (carved) dc_vm_anon_uncarve(p); else free(p); }
static void *heap_ptr(uint32_t a, uint32_t n, int create) {
    if (a < HEAP_LO || a + n > HEAP_HI) return NULL;
    for (int i = 0; i < 8; i++) if (win[i].p && a >= win[i].a && a + n <= win[i].a + win[i].n) return win[i].p + (a - win[i].a);
    if (!create) return NULL;
    for (int i = 0; i < 8; i++) if (win[i].p && a >= win[i].a && a < win[i].a + win[i].n) {   /* grow */
        uint32_t nn = a + n - win[i].a;
        uint8_t *q;
        uint8_t cv = win[i].carved;
        if (cv) {   /* a carve block cannot grow: new block, copy, old one back to the pool */
            if (!(q = stage_alloc(nn, &cv))) return NULL;
            memcpy(q, win[i].p, win[i].n);
            stage_free(win[i].p, win[i].carved);
        } else if (nn >= 0x8000u) {
            if (!(q = stage_alloc(nn, &cv))) return NULL;
            memcpy(q, win[i].p, win[i].n);
            free(win[i].p);
        } else if (!(q = realloc(win[i].p, nn))) return NULL;
        win[i].carved = cv;
        printf("SNDF: IOP heap staging window %#lx grows %lu -> %lu B\n", (unsigned long)win[i].a, (unsigned long)win[i].n, (unsigned long)nn);
        win[i].p = q; win[i].n = nn;
        return q + (a - win[i].a);
    }
    for (int i = 0; i < 8; i++) if (!win[i].p) {
        uint32_t nn = (n + 0xFFFu) & ~0xFFFu;   /* 4 KiB granules (was 64 KiB minimum: 0x180000 holds 32 B) */
        if (a + nn > HEAP_HI) nn = HEAP_HI - a;
        if (!(win[i].p = stage_alloc(nn, &win[i].carved))) return NULL;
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
/* ---------------- SE bank wave data (SEBANK.BIN; docs/AICA.md "SE bank pack") ----------------
 * The game loads a bank with func_006971E8(bank, data, 0, 0x30000) (synchronous; called only from func_002C4C60): the
 * loader 0x6972D8 reads header words +0xC/+0x10/+0x18/+0x1C, SyncDCache's [data, data + total) and SetDma's the IOP part
 * [data, data + iop) to the driver; then 0x698AC0 moves the SPU part [data + off, + spu) in 0x30000-byte chunks:
 * SetDma EE -> IOP heap staging block, rSdVoiceTrans staging -> SPU RAM, until done, and frees the staging block. No
 * other EE code reads the bank (the container walkers read only their own tables). Build time
 * (src/aica/tools/afs_plugin_aica.py) the SPU part moved to SEBANK.BIN; the leaf keeps its size, header and IOP part,
 * followed by a sebank_stub_t, and the AFS reader never writes the rest (DCZ2 SKIP segment): those EE pages stay
 * unbacked. Here: the IOP-part SetDma of a bank (src = 'ps2_DTPK' header, size = header +0x10) arms the bank from its
 * stub; a SetDma whose source lies in the armed SPU part copies nothing (the EE pages are never read) and records its
 * staging range as pack bytes; rSdVoiceTrans of such a range reads the pack in <= 64 KiB pieces into one bounce
 * buffer (a 64 KiB ANON carve, held only while a bank loads) and uploads each piece. Sound RAM gets the same bytes
 * in the same order as from the EE copy (pieces split at block boundaries, like the game's own chunks), and the
 * 192 KiB staging window is never created. */
#define BOUNCE (64u << 10)
static struct {
    uint32_t ee, len, pack;        /* armed bank: SPU part at EE [ee, ee + len) = pack bytes [pack, pack + len) */
    uint32_t staged, sent;         /* bytes recorded by SetDma / uploaded by VoiceTrans */
    int armed, open;               /* SetDma mapping active / bank statistics pending */
    uint8_t key[4];
    uint32_t vt, reads;
    uint64_t t0, disc_us, aica_us, vt_max_us;
} sb;
static struct { uint32_t iop, n, pack; } vs[8];   /* IOP staging ranges whose bytes are pack bytes (nothing copied) */
static uint8_t *bounce, bounce_carved;
static void *stage_alloc(uint32_t n, uint8_t *carved);
static void stage_free(void *p, uint8_t carved);
static uint32_t rd32(const uint8_t *b) { return b[0] | b[1] << 8 | b[2] << 16 | (uint32_t)b[3] << 24; }

static void vs_drop(uint32_t a, uint32_t n) {     /* caller holds iop_lock */
    for (int i = 0; i < 8; i++) if (vs[i].n && a < vs[i].iop + vs[i].n && vs[i].iop < a + n) vs[i].n = 0;
}
static void sb_close(void) {                      /* bank done (or abandoned): one summary line, bounce back to the pool */
    if (sb.open)
        printf("SEBANK: bank %02x%02x%02x%02x wave %lu B from the pack, t=%lu..%lu ms: %lu of %lu B uploaded, %lu VoiceTrans, "
               "%lu reads, disc %lu us, sound RAM %lu us, max VoiceTrans %lu us\n", sb.key[0], sb.key[1], sb.key[2], sb.key[3],
               (unsigned long)sb.len, (unsigned long)(sb.t0 / 1000), (unsigned long)(timer_us_gettime64() / 1000),
               (unsigned long)sb.sent, (unsigned long)sb.len,
               (unsigned long)sb.vt, (unsigned long)sb.reads, (unsigned long)sb.disc_us, (unsigned long)sb.aica_us,
               (unsigned long)sb.vt_max_us);
    if (bounce) { stage_free(bounce, bounce_carved); bounce = NULL; }
    memset(&sb, 0, sizeof sb);
}
/* SetDma of a bank's IOP part (it was just copied: the header and the stub behind it are backed EE pages) */
static void bank_arm(uint32_t a, uint32_t size) {
    const uint8_t *h = (const uint8_t *)(uintptr_t)a;
    sebank_stub_t st;
    uint32_t pk;
    if (size < 0x20 || memcmp(h, "ps2_DTPK", 8) || rd32(h + 0x10) != size) return;
    sb_close();
    uint32_t spu = rd32(h + 0x18), off = rd32(h + 0x1C);
    memcpy(&st, h + size, sizeof st);
    if (off < size + sizeof st || memcmp(st.magic, "DCSB", 4) || st.spu_off != off || st.spu_len != spu) {
        printf("AICA MISS se-bank %#lx: no SEBANK.BIN stub, wave data read from EE memory\n", (unsigned long)a);
        return;
    }
    if (sebank_find(st.key, spu, &pk)) {
        printf("AICA MISS se-bank %#lx: wave part %02x%02x%02x%02x (%lu B) not in SEBANK.BIN\n", (unsigned long)a,
               st.key[0], st.key[1], st.key[2], st.key[3], (unsigned long)spu);
        return;
    }
    sb.ee = a + off; sb.len = spu; sb.pack = pk; sb.armed = sb.open = 1;
    memcpy(sb.key, st.key, 4);
    sb.t0 = timer_us_gettime64();
}
/* SetDma whose source overlaps the armed SPU part */
static int setdma_pack(uint32_t a, uint32_t dst, uint32_t size) {
    uint32_t lo = a > sb.ee ? a : sb.ee, hi = a + size < sb.ee + sb.len ? a + size : sb.ee + sb.len;
    int i = -1;
    iop_lock();
    vs_drop(dst, size);
    if (lo == a && hi == a + size) for (i = 0; i < 8 && vs[i].n; i++) {}
    if (i >= 0 && i < 8) { vs[i].iop = dst; vs[i].n = size; vs[i].pack = sb.pack + (a - sb.ee); }
    iop_unlock();
    if (i < 0 || i >= 8) {   /* straddles the part's edge (the game's chunks never do) or no free record: real window */
        uint8_t *d = iop_or_heap(dst, size, 1);
        if (!d) return 0;
        if (lo > a) memcpy(d, (const void *)(uintptr_t)a, lo - a);
        if (hi < a + size) memcpy(d + (hi - a), (const void *)(uintptr_t)hi, a + size - hi);
        if (sebank_read(sb.pack + (lo - sb.ee), hi - lo, d + (lo - a)))
            printf("SEBANK: pack read %#lx+%#lx failed\n", (unsigned long)(sb.pack + (lo - sb.ee)), (unsigned long)(hi - lo));
        iop_mark(d, size);
    }
    sb.staged += hi - lo;
    if (sb.staged >= sb.len) sb.armed = 0;        /* whole part staged: these EE addresses are no longer SE wave data */
    return 1;
}
/* rSdVoiceTrans(ch, mode, iop, spu, size) of a pack-staged range: 1 = handled (*r = result), 0 = not pack bytes */
static int voice_trans_pack(const uint32_t *s, int *r) {
    uint32_t iop = s[3], spu = s[4], size = s[5], pk = 0;
    int k = -1;
    if (s[2] & 1) return 0;                       /* read-back: not served (unused by the game) */
    iop_lock();
    for (int i = 0; i < 8; i++) if (vs[i].n && iop >= vs[i].iop && iop + size <= vs[i].iop + vs[i].n) { k = i; break; }
    if (k >= 0) pk = vs[k].pack + (iop - vs[k].iop);
    iop_unlock();
    if (k < 0) return 0;
    uint64_t t0 = timer_us_gettime64();
    *r = (int)size;
    if (!bounce && !(bounce = stage_alloc(BOUNCE, &bounce_carved))) {
        printf("SEBANK: no %u B bounce buffer: VoiceTrans to SPU %#lx dropped\n", BOUNCE, (unsigned long)spu);
        *r = -1;
    }
    /* the PS2 caller sleeps in its sceSdRemote RPC while the IOP transfers: the other EE threads run meanwhile
     * (docs/ABI_AUDIT.md section 36); no game code and no lock between io_begin and io_end except iop_lock, which
     * EE threads only take inside native RPC code (a waiter hands the token on, section 31) */
    int ee = dc_ps2k_io_begin ? dc_ps2k_io_begin() : 0;
    for (uint32_t o = 0, n; *r >= 0 && o < size; o += n) {
        n = size - o < BOUNCE ? size - o : BOUNCE;
        uint64_t t1 = timer_us_gettime64();
        if (sebank_read(pk + o, (n + 2047) & ~2047u, bounce)) {   /* parts are padded to whole sectors: no extra command for the tail */
            printf("SEBANK: pack read %#lx+%#lx failed\n", (unsigned long)(pk + o), (unsigned long)n);
            *r = -1; break;
        }
        uint64_t t2 = timer_us_gettime64();
        iop_lock();
        int q = aica_sd_voice_trans((int)s[1], s[2], bounce, spu + o, n);
        iop_unlock();
        sb.disc_us += t2 - t1; sb.aica_us += timer_us_gettime64() - t2; sb.reads++;
        if (q < 0) *r = q;
    }
    if (ee) dc_ps2k_io_end(ee);
    iop_lock();
    if (iop == vs[k].iop && size == vs[k].n) vs[k].n = 0;      /* consumed */
    iop_unlock();
    uint64_t dt = timer_us_gettime64() - t0;
    sb.vt++; sb.sent += size;
    if (dt > sb.vt_max_us) sb.vt_max_us = dt;
    if (sb.open && sb.sent >= sb.len) sb_close();
    return 1;
}

/* sceSifFreeIopHeap (dc_rpc_iop.c): the block's staging windows are freed with it. rSdVoiceTrans is synchronous here
 * (status = done), so nothing reads a window after the EE has given the block back. The game frees a bank's staging
 * block when its last chunk is done: pack records inside it go too, and an unfinished bank is closed. */
void dc_sndf_heap_free(uint32_t a, uint32_t n) {
    int pend = 0;
    iop_lock();
    for (int i = 0; i < 8; i++) if (win[i].p && win[i].a >= a && win[i].a - a < n) {
        printf("SNDF: IOP heap %#lx +%lu freed: staging window %#lx %lu B released\n", (unsigned long)a, (unsigned long)n,
               (unsigned long)win[i].a, (unsigned long)win[i].n);
        stage_free(win[i].p, win[i].carved); win[i].p = NULL; win[i].a = win[i].n = 0; win[i].carved = 0;
    }
    vs_drop(a, n);
    for (int i = 0; i < 8; i++) pend |= vs[i].n != 0;
    iop_sysmem_report("IOP heap free");
    iop_unlock();
    if (!pend && !sb.armed && (sb.open || bounce)) sb_close();
}

/* EE -> IOP DMA (bank IOP parts, VoiceTrans staging) */
int dc_sndf_setdma(uint32_t src, uint32_t dst, uint32_t size) {
    if (!up) return 0;
    uint32_t a = src & 0x0FFFFFFFu;
    if ((a & 0x0F000000u) == 0x0C000000u) a |= 0x80000000u;
    if (sb.armed && a < sb.ee + sb.len && sb.ee < a + size) return setdma_pack(a, dst, size);   /* never reads the EE copy */
    void *d = iop_or_heap(dst, size, 1);
    if (!d) return 0;
    iop_lock(); iop_event(); vs_drop(dst, size); iop_unlock();
    memcpy(d, (const void *)(uintptr_t)a, size);
    iop_mark(d, size);
    bank_arm(a, size);
    return 1;
}
/* func_00698D90 (ld --wrap, Makefile GAME_WRAPS), the EE sound library's work once an update: it takes over the driver's status block
 * when a copy has come since the last time (+1 = 0). A copy left out with an idle tick (iop_env.c) is made up first. */
void __real_func_00698D90(void);
void __wrap_func_00698D90(void) { iop_ee_poll(); __real_func_00698D90(); }
