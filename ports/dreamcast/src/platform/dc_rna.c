/* Native IOP side of CRI DTX / SJX / remote SJUNI / PS2RNA on the Dreamcast AICA (protocol: docs/AUDIO_PS2RNA.md).
 *
 * The EE CRI libraries (ADXT decode on the EE, DTR PCM transfer, SJX chunk bookkeeping, PS2RNA parameter packets)
 * run unchanged. What the PS2 IOP did is done here:
 *  - DTX RPC 0x90000200 (fno 2 create, 3 destroy, 0x400+op): SJX create/destroy, SJUNI_CreateRmt, PS2RNA create.
 *  - sceSifSetDma: dest inside a remote-SJ PCM ring -> copy the s16 mono PCM into that ring's AICA RAM buffer;
 *    dest == a DTX iopwk -> run the DTX server for that packet synchronously and write the reply into eewk with
 *    trailer seq = received seq + 1 (what the EE waits for).
 *  - PS2RNA channel = AICA channel looping over its 16 KiB ring buffer (8192 s16 samples); sfreq -> AICA rate,
 *    cmd 5 linear volume /256, cmd 9 pan -15..15.
 *  - Playback progress: each SJX packet (sent by the EE every DTX exec tick) polls the AICA play cursor; ring
 *    chunks the cursor has passed are returned to the EE as free (line 0) in the SJX reply. That is the EE's only
 *    feedback, exactly as on PS2. Stop / flush returns every held chunk (the EE restarts only once all are back).
 * AICA ring placement is rotated so that the first chunk written to an idle ring lands at AICA buffer offset 0
 * (AICA channels key on at their base); IOP ring offsets stay what the EE uses.
 * AICA access: when the SE path (src/aica/aica_sd.c) is linked, PS2RNA channels are AICA channels 48..63 programmed
 * directly from the SH-4 by aica_stream_* (no KOS ARM driver: its snd_init would overwrite AICA RAM used by the SE
 * path and race the SH-4's monitor-register reads). Without it (weak references unresolved) the KOS driver is used.
 * SetDma descriptors that address neither a ring nor a DTX work area go to the SE path (dc_sndf_setdma: bank IOP
 * parts and VoiceTrans staging). */
#include <kos.h>
#include <dc/sound/sound.h>
#include <dc/sound/sfxmgr.h>
#include <dc/sound/aica_comm.h>
#include <dc/spu.h>
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include "dc_rna.h"
#include "aica/aica_sd.h"

/* SE path (src/aica/): weak, so this file links whether or not the lead has added src/aica to the build */
extern void aica_sd_init(void) __attribute__((weak));
extern int  aica_stream_alloc(void) __attribute__((weak));
extern void aica_stream_free(int ch) __attribute__((weak));
extern void aica_stream_start(int ch, uint32_t aica_addr, uint32_t nsamples, uint32_t rate, uint32_t vol256, int pan15, int mono) __attribute__((weak));
extern void aica_stream_go(uint64_t mask) __attribute__((weak));
extern void aica_xfer(uint32_t aram, const void *src, uint32_t n) __attribute__((weak));   /* G2 DMA / SQ (aica_sd.c) */
extern void aica_stream_update(int ch, uint32_t rate, uint32_t vol256, int pan15, int mono) __attribute__((weak));
extern void aica_stream_stop(int ch) __attribute__((weak));
extern uint32_t aica_chan_pos(int ch) __attribute__((weak));
extern int  dc_sndf_setdma(uint32_t src, uint32_t dst, uint32_t size) __attribute__((weak));
#define DIRECT (aica_sd_init != 0)

#define RING     0x4000u
#define MAXRMT   16                                  /* 292 bytes each; peak 9 in 82 runs up to c25 */
#define MAXSJX   32
#define MAXOBJ   16
#define MAXDTX   4
#define MAXCK    64
#define W32(p)   (*(volatile uint32_t *)(p))

typedef struct { uint16_t off, len; } ck_t;          /* ring offset (IOP ring-relative), bytes: both at most RING, 16 KiB */
typedef struct {
    int used; uint32_t work;                          /* IOP work addr (op 0x22 word 1); ring = work+0x100 */
    uint32_t aica;                                    /* AICA RAM ring buffer (0 = not yet allocated) */
    uint32_t rot;                                     /* IOP ring offset that maps to AICA offset 0 */
    int idle;                                         /* next DMA sets rot */
    ck_t q[MAXCK]; int qh, qn;                        /* filled chunks (line 1) in arrival order */
    uint32_t held;                                    /* bytes in q */
    uint32_t sjx_ee;                                  /* EE SJX object for replies (SJX op 0 word 3) */
} rmt_t;
typedef struct { int used; int rmt; uint32_t line, ee_ptr; } sjx_t;
typedef struct {
    int used, nch, playing, flush;
    int rmt[2], chn[2];
    uint32_t sfreq, vol, pan[2];
    uint16_t lastpos[2]; uint32_t credit[2];
    uint32_t underrun;
} obj_t;
typedef struct { int used; uint32_t id, eewk, iopwk, wklen, ext; } dtx_t;   /* ext: see dma_one */

static rmt_t rmt[MAXRMT];
static sjx_t sjx[MAXSJX];
static obj_t obj[MAXOBJ];
static uint32_t obj_live;             /* bit i: obj[i] may be in use (set before, cleared after obj[i].used): dc_rna_quiet looks at 1 or 2 objects of 16 */
static dtx_t dtx[MAXDTX];
static int inited;

static void once(const char *what, uint32_t a, uint32_t b) {
    static struct { const char *w; uint32_t a; } seen[32]; static int n;
    for (int i = 0; i < n; i++) if (seen[i].w == what && seen[i].a == a) return;
    if (n < 32) { seen[n].w = what; seen[n].a = a; n++; }
    printf("RNA: %s %#x %#x\n", what, (unsigned)a, (unsigned)b);
}
static void init(void) {
    if (inited) return;
    inited = 1;
    if (DIRECT) aica_sd_init(); else snd_init();
    printf("RNA: AICA ready (%s), sound RAM free %u KiB\n", DIRECT ? "direct SH-4 channels 48..63" : "KOS driver",
           (unsigned)(snd_mem_available() >> 10));
}
/* EE DMA addresses are physical (& 0x0FFFFFFF): PS2 window/heap VAs are below 0x02000000; SH-4 RAM masks to
 * 0x0Cxxxxxx and is reachable again through P1. */
static void *ee_ptr(uint32_t a) {
    a &= 0x0FFFFFFFu;
    if ((a & 0x0F000000u) == 0x0C000000u) a |= 0x80000000u;
    return (void *)(uintptr_t)a;
}

/* ---------------- remote SJ rings ---------------- */
/* bit i = rmt[i].used, kept with it (SJUNI_CreateRmt / DestroyRmt): every SIF DMA descriptor is matched against the
 * rings, so only live ones are read (in index order, as before) instead of 32 entries 224 bytes apart */
static uint32_t rmt_live;
static int rmt_of_dest(uint32_t d, uint32_t *off) {
    int i = 0;
    for (uint32_t m = rmt_live; m; m >>= 1, i++)
        if ((m & 1) && d >= rmt[i].work + 0x100 && d < rmt[i].work + 0x100 + RING) { *off = d - rmt[i].work - 0x100; return i; }
    return -1;
}
/* A filled chunk joins the queue; 0 = no room (the caller offers it again). A chunk lost here would never go back to the EE:
 * that ring space is gone and the next stop / flush never completes. The last entry is kept for a chunk that does not
 * continue the tail; one that does extends it (they go back as one). The ring is filled in address order, so only the
 * wrap to offset 0 does not continue, once in the 16 KiB a ring can hold: 0 is not expected. */
static int rmt_push(rmt_t *R, uint32_t off, uint32_t len) {
    if (R->qn >= MAXCK - 1) {
        ck_t *t = &R->q[(R->qh + R->qn - 1) % MAXCK];
        if ((uint32_t)t->off + t->len == off) { t->len += len; R->held += len; return 1; }
        if (R->qn == MAXCK) return 0;
    }
    R->q[(R->qh + R->qn++) % MAXCK] = (ck_t){ (uint16_t)off, (uint16_t)len };
    R->held += len;
    return 1;
}

/* ---------------- AICA channels ---------------- */
static void chan_cmd(int chn, uint32_t cmdv, const rmt_t *R, const obj_t *O, int c) {
    if (DIRECT) {                                     /* start: KYONB only; obj_play keys the object's channels together */
        uint32_t f = O && O->sfreq ? O->sfreq : 48000, v = O ? O->vol : 256;
        int p = O ? (int)O->pan[c] : 0, mono = O && O->nch == 1;
        if (cmdv == AICA_CH_CMD_START) aica_stream_start(chn, R->aica, RING / 2, f, v, p, mono);
        else if (cmdv == AICA_CH_CMD_STOP) aica_stream_stop(chn);
        else aica_stream_update(chn, f, v, p, mono);
        return;
    }
    AICA_CMDSTR_CHANNEL(tmp, cmd, ch);
    memset(tmp, 0, sizeof tmp);
    cmd->cmd = AICA_CMD_CHAN; cmd->timestamp = 0; cmd->size = AICA_CMDSTR_CHANNEL_SIZE; cmd->cmd_id = chn;
    ch->cmd = cmdv;
    if (R) { ch->base = R->aica; ch->type = AICA_SM_16BIT; ch->length = RING / 2; ch->loop = 1; ch->loopstart = 0; ch->loopend = RING / 2; }
    if (O) {
        ch->freq = O->sfreq ? O->sfreq : 48000;
        uint32_t v = O->vol > 256 ? 256 : O->vol; ch->vol = v >= 256 ? 255 : v;
        int p = (int)O->pan[c]; if (p < -15) p = -15; if (p > 15) p = 15;
        ch->pan = O->nch == 1 && p == 0 ? 128 : (uint32_t)(128 + p * 127 / 15);
    }
    snd_sh4_to_aica(tmp, cmd->size);
}
static void return_all(obj_t *O);
static void obj_play(obj_t *O, int on) {
    if (on == O->playing) return;
    if (on) {
        uint64_t go = 0;
        if (!DIRECT) snd_sh4_to_aica_stop();   /* batch: all channels of the object key on in the same driver pass */
        for (int c = 0; c < O->nch; c++) {
            rmt_t *R = &rmt[O->rmt[c]];
            if (O->chn[c] < 0) O->chn[c] = DIRECT ? aica_stream_alloc() : snd_sfx_chn_alloc();
            if (O->chn[c] < 0 || !R->aica) { once("no AICA channel/ring", (uint32_t)c, (uint32_t)O->chn[c]); continue; }
            chan_cmd(O->chn[c], AICA_CH_CMD_START, R, O, c);
            go |= 1ull << O->chn[c];
            O->lastpos[c] = 0; O->credit[c] = 0;
        }
        if (DIRECT) { if (go) aica_stream_go(go); }   /* one KYONEX: stereo pair starts on the same sample */
        else snd_sh4_to_aica_start();
    } else {
        for (int c = 0; c < O->nch; c++) if (O->chn[c] >= 0) chan_cmd(O->chn[c], AICA_CH_CMD_STOP, NULL, NULL, c);
    }
    O->playing = on;
}
static void obj_update(obj_t *O, uint32_t what) {
    if (!O->playing) return;
    for (int c = 0; c < O->nch; c++) if (O->chn[c] >= 0) chan_cmd(O->chn[c], AICA_CH_CMD_UPDATE | what, NULL, O, c);
}

/* ---------------- SJX reply building ---------------- */
static uint8_t *rp; static uint32_t rcount, rmax;
static void reply_chunk(const rmt_t *R, uint8_t line, uint32_t off, uint32_t len) {   /* line 0 = free, 1 = filled */
    if (rcount >= rmax) return;
    uint8_t *e = rp + 0x10 + rcount * 16;
    e[0] = 0; e[1] = line; e[2] = e[3] = 0;                         /* skip 0 */
    W32(e + 4) = R->sjx_ee; W32(e + 8) = R->work + 0x100 + off; W32(e + 12) = len;
    rcount++;
}
static void rmt_return_all(rmt_t *R) {
    while (R->qn && rcount < rmax) { ck_t k = R->q[R->qh]; R->qh = (R->qh + 1) % MAXCK; R->qn--; R->held -= k.len; reply_chunk(R, 0, k.off, k.len); }
    if (!R->qn) R->idle = 1;
}
static void return_all(obj_t *O) { for (int c = 0; c < O->nch; c++) rmt_return_all(&rmt[O->rmt[c]]); }
/* consumed = AICA cursor movement since the last tick; return whole chunks it has passed */
static void obj_tick(obj_t *O) {
    if (O->flush) { return_all(O); return; }
    if (!O->playing) return;
    for (int c = 0; c < O->nch; c++) {
        rmt_t *R = &rmt[O->rmt[c]];
        if (O->chn[c] < 0) continue;
        uint16_t pos = DIRECT ? (uint16_t)aica_chan_pos(O->chn[c]) : snd_get_pos((unsigned)O->chn[c]);
        uint32_t d = (uint32_t)((pos - O->lastpos[c]) & (RING / 2 - 1)) * 2;
        O->lastpos[c] = pos;
        O->credit[c] += d;
        if (O->credit[c] > R->held) { O->underrun++; O->credit[c] = R->held; }   /* cursor ran past filled data */
        while (R->qn && R->q[R->qh].len <= O->credit[c] && rcount < rmax) {
            ck_t k = R->q[R->qh]; R->qh = (R->qh + 1) % MAXCK; R->qn--; R->held -= k.len; O->credit[c] -= k.len;
            reply_chunk(R, 0, k.off, k.len);
        }
    }
}

/* ---------------- DTX packet servers ---------------- */
static void sjx_packet(const uint8_t *pk, uint32_t datalen) {
    uint32_t n = W32(pk);
    if (n > (datalen - 0x10) / 16) n = (datalen - 0x10) / 16;
    for (uint32_t i = 0; i < n; i++) {
        const uint8_t *e = pk + 0x10 + i * 16;
        uint32_t h = W32(e + 4), data = W32(e + 8), len = W32(e + 12), line = e[1];
        if (h == 0 || h > MAXSJX || !sjx[h - 1].used) { once("SJX entry: bad handle", h, data); continue; }
        rmt_t *R = &rmt[sjx[h - 1].rmt];
        uint32_t off = 0;
        if (line != 1 || rmt_of_dest(data, &off) != sjx[h - 1].rmt) { once("SJX entry: unexpected line/addr", line, data); continue; }
        /* no room: back to the EE's filled line (it puts a reply entry on the line named there), which sends it again with
         * the next packet. There is always a reply entry left: at most one per packet entry, and the ticks run after. */
        if (!rmt_push(R, off, len)) { once("ring chunk queue full: chunk sent back", (uint32_t)sjx[h - 1].rmt, len); reply_chunk(R, 1, off, len); }
    }
    for (int i = 0; i < MAXOBJ; i++) if (obj[i].used) obj_tick(&obj[i]);
    /* rings not owned by a PS2RNA object (or flushed objects' late arrivals) are handled in obj_tick only */
}
static void rna_packet(const uint8_t *pk, uint32_t datalen) {
    uint32_t n = W32(pk);
    if (n > (datalen - 0x10) / 16) n = (datalen - 0x10) / 16;
    for (uint32_t i = 0; i < n; i++) {
        const uint8_t *e = pk + 0x10 + i * 16;
        uint32_t cmd = e[0] | e[1] << 8, h = W32(e + 4), v = W32(e + 8), v2 = W32(e + 12);
        if (h == 0 || h > MAXOBJ || !obj[h - 1].used) { once("PS2RNA cmd: bad handle", cmd, h); continue; }
        obj_t *O = &obj[h - 1];
        switch (cmd) {
        case 2: obj_play(O, v != 0); break;
        case 3: if (v >= 1 && v <= 2) O->nch = (int)v; break;
        case 4: O->sfreq = v; obj_update(O, AICA_CH_UPDATE_SET_FREQ); break;
        case 5: O->vol = v2; obj_update(O, AICA_CH_UPDATE_SET_VOL); break;
        case 8: O->flush = v != 0; if (O->flush) { obj_play(O, 0); } break;
        case 9: if (v < 2) { O->pan[v] = v2; obj_update(O, AICA_CH_UPDATE_SET_PAN); } break;
        default: once("PS2RNA cmd ignored (unknown meaning)", cmd, v); break;
        }
    }
}

/* ---------------- entry points ---------------- */
int dc_rna_rpc(uint32_t fno, const uint32_t *s, uint32_t ssize, uint32_t *r, uint32_t rsize) {
    uint32_t ns = ssize / 4;
    init();
    if (rsize >= 4) r[0] = 0;
    if (fno == 2 && ns >= 4) {                        /* DTX_Create {id, eewk, iopwk, wklen} */
        for (int i = 0; i < MAXDTX; i++) if (!dtx[i].used) {
            dtx[i] = (dtx_t){ 1, s[0], s[1], s[2], s[3], ~0u };
            if (rsize >= 4) r[0] = (uint32_t)i + 1;
            printf("RNA: DTX %u eewk %#x iopwk %#x len %#x -> %d\n", (unsigned)s[0], (unsigned)s[1], (unsigned)s[2], (unsigned)s[3], i + 1);
            return 1;
        }
        once("DTX table full", s[0], 0); return 1;
    }
    if (fno == 3) { if (ns >= 1 && s[0] && s[0] <= MAXDTX) dtx[s[0] - 1].used = 0; return 1; }
    if (fno < 0x400) return 0;
    switch (fno - 0x400) {
    case 0x00:                                         /* SJX_Create {ee_sj, rmt_sj, line, ee_sjx_ptr} */
        if (ns >= 4 && s[1] && s[1] <= MAXRMT && rmt[s[1] - 1].used)
            for (int i = 0; i < MAXSJX; i++) if (!sjx[i].used) {
                sjx[i] = (sjx_t){ 1, (int)s[1] - 1, s[2], s[3] };
                rmt[s[1] - 1].sjx_ee = s[3];
                if (rsize >= 4) r[0] = (uint32_t)i + 1;
                return 1;
            }
        once("SJX_Create failed", ns >= 2 ? s[1] : 0, 0); return 1;
    case 0x01: if (ns >= 1 && s[0] && s[0] <= MAXSJX) sjx[s[0] - 1].used = 0; return 1;
    case 0x03: return 1;                               /* SJX server init */
    case 0x08: {                                       /* PS2RNA_Create {nch, mode, rmt0, rmt1} */
        for (int i = 0; i < MAXOBJ; i++) if (!obj[i].used) {
            obj_t *O = &obj[i];
            memset(O, 0, sizeof *O);
            obj_live |= 1u << i; O->used = 1; O->nch = ns >= 1 && s[0] == 2 ? 2 : 1; O->sfreq = 48000; O->vol = 256; O->chn[0] = O->chn[1] = -1;
            for (int c = 0; c < 2; c++) {
                uint32_t h = ns >= 3u + c ? s[2 + c] : 0;
                O->rmt[c] = h && h <= MAXRMT && rmt[h - 1].used ? (int)h - 1 : -1;
            }
            if (O->rmt[0] < 0 || (O->nch == 2 && O->rmt[1] < 0)) { once("PS2RNA_Create: bad rings", ns >= 3 ? s[2] : 0, ns >= 4 ? s[3] : 0); O->used = 0; obj_live &= ~(1u << i); return 1; }
            if (O->nch == 1) O->rmt[1] = O->rmt[0];
            if (rsize >= 4) r[0] = (uint32_t)i + 1;
            return 1;
        }
        once("PS2RNA table full", 0, 0); return 1;
    }
    case 0x09:                                         /* PS2RNA_Destroy {h} */
        if (ns >= 1 && s[0] && s[0] <= MAXOBJ && obj[s[0] - 1].used) {
            obj_t *O = &obj[s[0] - 1];
            obj_play(O, 0);
            for (int c = 0; c < 2; c++) if (O->chn[c] >= 0) {
                if (DIRECT) aica_stream_free(O->chn[c]); else snd_sfx_chn_free(O->chn[c]);
                if (O->chn[1] == O->chn[0]) break;
            }
            O->used = 0; obj_live &= ~(1u << (s[0] - 1));
        }
        return 1;
    case 0x0A: case 0x0B: return 1;                    /* IOP work area registration (purpose unknown; no state) */
    case 0x0C: if (rsize >= 12) { r[0] = 0; r[1] = 0; r[2] = 0; } return 1;   /* init: mode 0 */
    case 0x0D: case 0x0E: case 0x0F: case 0x12: return 1;
    case 0x10: if (rsize >= 4) r[0] = 1; return 1;
    case 0x11: if (rsize >= 4) r[0] = 0; return 1;
    case 0x22:                                         /* SJUNI_CreateRmt {mode, iop_work, worksize} */
        for (int i = 0; i < MAXRMT; i++) if (!rmt[i].used) {
            rmt_t *R = &rmt[i];
            memset(R, 0, sizeof *R);
            R->used = 1; R->work = ns >= 2 ? s[1] : 0; R->idle = 1; rmt_live |= 1u << i;
            if (!(R->aica = snd_mem_malloc(RING))) once("no AICA RAM for ring", (uint32_t)i, 0);
            if (rsize >= 4) r[0] = (uint32_t)i + 1;
            {   static int peak;   /* lowest free slot first: highest slot = most remotes at once (sizes rmt[]) */
                if (i + 1 > peak) { peak = i + 1; printf("RNA: remote peak %d of %d\n", peak, MAXRMT); } }
            return 1;
        }
        once("SJUNI_CreateRmt: table full", 0, 0); return 1;
    case 0x23: if (ns >= 1 && s[0] && s[0] <= MAXRMT) { rmt_t *R = &rmt[s[0] - 1]; if (R->aica) snd_mem_free(R->aica); R->used = 0; rmt_live &= ~(1u << (s[0] - 1)); } return 1;
    case 0x25: if (ns >= 1 && s[0] && s[0] <= MAXRMT) { rmt_t *R = &rmt[s[0] - 1]; R->qn = 0; R->held = 0; R->idle = 1; } return 1;
    default:
        once("DTX op not implemented", fno, ns);
        return 0;
    }
}

/* memset(p, 0, n) for a 32-byte aligned p and n a multiple of 32: movca.l allocates each operand-cache line without
 * first reading it from memory (memset's write misses fetch every line of the 0x840-byte DTX reply area). Same bytes. */
static void zero32(void *p, uint32_t n) {
    uint32_t *d = (uint32_t *)p;
    for (; n; n -= 32, d += 8) {
        register uint32_t z __asm__("r0") = 0;
        __asm__ __volatile__("movca.l r0,@%1" : : "z"(z), "r"(d) : "memory");
        d[1] = 0; d[2] = 0; d[3] = 0; d[4] = 0; d[5] = 0; d[6] = 0; d[7] = 0;
    }
}

/* one SIF DMA descriptor; returns 1 if it addressed the sound IOP side */
static int dma_one(uint32_t src, uint32_t dst, uint32_t size) {
    uint32_t off;
    int k = 0, r = -1;
    /* a DTX packet (its IOP buffer's own address: most transfers) first: the ring scan reads a line per remote. The IOP
     * buffers are separate allocations, so no address is both. */
    while (k < MAXDTX && !(dtx[k].used && dst == dtx[k].iopwk)) k++;
    if (k == MAXDTX) r = rmt_of_dest(dst, &off);
    if (r >= 0) {                                      /* DTR: PCM into a ring */
        rmt_t *R = &rmt[r];
        if (!R->aica) return 1;
        if (R->idle) { R->rot = off; R->idle = 0; }
        const uint8_t *p = ee_ptr(src);
        while (size) {                                 /* rotated placement; split at the AICA buffer end */
            uint32_t a = (off - R->rot) & (RING - 1), n = RING - a < size ? RING - a : size;
            if (aica_xfer && !((R->aica + a) & 3) && !((uintptr_t)p & 3) && !(n & 3)) aica_xfer(R->aica + a, p, n);
            else spu_memload(R->aica + a, (void *)p, n);
            p += n; off = (off + n) & (RING - 1); size -= n;
        }
        return 1;
    }
    if (k < MAXDTX) {
        dtx_t *D = &dtx[k];
        static uint8_t pk[0x880] __attribute__((aligned(32)));
        uint32_t wl = D->wklen > sizeof pk ? sizeof pk : D->wklen, dl = wl - 0x40;
        uint8_t *ee = ee_ptr(D->eewk);
        /* The EE sends from eewk itself (docs/AUDIO_PS2RNA.md section 3), so the packet is copied out before the reply
         * overwrites it -- but only the bytes the parsers read: the count word and its n 16-byte entries (sjx_packet /
         * rna_packet clamp n the same way), not the whole wklen (0x880 per packet: the top memcpy caller in a Dragon
         * Road profile). The trailer seq is read from the source before the reply is built. */
        const uint8_t *sp = ee_ptr(src);
        uint32_t n = W32(sp), nmax = (dl - 0x10) / 16;
        memcpy(pk, sp, 0x10 + (n > nmax ? nmax : n) * 16);
        uint32_t seq = W32(sp + dl + 0x3C);
        /* The reply area [0, dl) is all zero except its count and entries. Before the reply it holds the last reply
         * (non-zero only below D->ext: its count word and entries; unknown after a DTX_Create) with the EE's packet
         * written over it: the EE's send callbacks (SJX 0x6C4380, PS2RNA 0x6BF8B8) store the count word and the n
         * entries they count, nothing else. So only up to the larger of the two is cleared, not all dl bytes (0x840 per
         * packet, two to four packets a frame); the bytes left are the same. Exactness: tests/aica/host_dtx_eq.c. */
        uint32_t z = n > nmax ? dl : 0x10 + n * 16;
        if (z < D->ext) z = D->ext;
        z = z >= dl ? dl : (z + 31) & ~31u;
        if (z > dl) z = dl;
        if (!((uintptr_t)ee & 31) && !(dl & 31)) zero32(ee, z);   /* reply: count 0 unless entries are added */
        else memset(ee, 0, z);
        rp = ee; rcount = 0; rmax = (dl - 0x10) / 16;
        if (D->id == 0) sjx_packet(pk, dl);
        else if (D->id == 1) rna_packet(pk, dl);
        else once("DTX packet for unknown id", D->id, 0);
        W32(ee) = rcount;
        D->ext = 0x10 + rcount * 16;
        W32(ee + dl + 0x3C) = seq + 1;
        return 1;
    }
    return 0;
}
/* 1: a DTX exchange without entries would neither change anything here nor get a reply entry (obj_tick has nothing to do) */
int dc_rna_quiet(void) {
    uint32_t m = obj_live;
    for (int i = 0; m; m >>= 1, i++) if ((m & 1) && obj[i].used) {
        const obj_t *O = &obj[i];
        if (O->playing) return 0;
        if (O->flush) for (int c = 0; c < O->nch; c++) if (rmt[O->rmt[c]].qn || !rmt[O->rmt[c]].idle) return 0;
    }
    return 1;
}
int dc_rna_setdma(const uint32_t *d, uint32_t count) {
    int any = 0;
    for (uint32_t i = 0; i < count; i++, d += 4) {
        int r = inited && dma_one(d[0], d[1], d[2]);
        if (!r && dc_sndf_setdma) r = dc_sndf_setdma(d[0], d[1], d[2]);   /* SE banks / VoiceTrans staging */
        any |= r;
    }
    return any;
}
/* watchdog dump (dc_mips_rt.c): every audio path in one place -- PS2RNA PCM objects, ADXT/AIXP streams (AST1 shim),
 * SNDF SE voices. Weak: test ELFs link this file without src/aica. */
extern void adxt_dc_stats_print(const char *tag) __attribute__((weak));
#pragma weak aica_sd_stats
void dc_rna_stats(void) {
    for (int i = 0; i < MAXOBJ; i++) if (obj[i].used)
        printf("RNA obj %d: nch %d %s sfreq %u vol %u underruns %u held %u/%u\n", i + 1, obj[i].nch, obj[i].playing ? "PLAYING" : "idle",
               (unsigned)obj[i].sfreq, (unsigned)obj[i].vol, (unsigned)obj[i].underrun, (unsigned)rmt[obj[i].rmt[0]].held,
               (unsigned)rmt[obj[i].rmt[1]].held);
    if (adxt_dc_stats_print) adxt_dc_stats_print("wd");
    if (&aica_sd_stats)
        printf("AICA-SE wd: keyon %lu keyoff %lu waves %lu voice-trans %lu B miss-blocks %lu\n",
               (unsigned long)aica_sd_stats.keyon, (unsigned long)aica_sd_stats.keyoff, (unsigned long)aica_sd_stats.waves,
               (unsigned long)aica_sd_stats.trans_bytes, (unsigned long)aica_sd_stats.miss_blocks);
}
