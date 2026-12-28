/* See cri_adxf_dc.h. Portable C: KOS (GD-ROM, asynchronous) and host stdio (synchronous, tests).
 *
 * CRI contract kept (from the original library code in SLUS_218.46, adxf_ReadNw 0x6A2168 / read start
 * 0x6A1EB8 / adxf_Stop 0x6A2440 / GetStat 0x6A2D38 / GetNumReadSct 0x6A2CD0):
 *  - ReadNw: NULL handle / nsct < 0 / nsct > 0xFFFFF / NULL buf -> -3; stat READING -> 0 (no new request);
 *    open not finished -> stat ERROR, -1; n = min(nsct, fsize - pos); n == 0 -> stat READEND, 0;
 *    else stat READING, nread 0, returns n and the transfer runs in the background.
 *  - GetStat returns the status only (no side effects); GetNumReadSct = sectors transferred so far.
 *  - completion: data in buf, pos += n, nread = n, stat READEND (stat written last).
 *  - Stop: STOP -> pos; READEND -> STOP; READING/ERROR -> transfer stopped, nread = sectors done, STOP; pos is
 *    not advanced by a stopped read.
 * Dreamcast engine (docs/GDROM.md): GD-ROM reads are G1 DMA requests served by the dc_disc reader thread.
 *  - Stored entries / named files: the request is split into RAW_CHUNK-sector transfers chained on the reader
 *    thread (progress per chunk, Stop/Close between chunks).
 *  - 'DCZ1' (ONEPS2.AFS entries <= 64 KiB) and 'DCZ2' entries (larger: 64 KiB streams): the worker thread inflates while the reader fills a
 *    ring of NZSLOT x ZSLOT_SCT-sector slots ahead of it (decompression overlapped with DMA). The worker runs one
 *    KOS priority below the EE threads, so it uses idle time; when a caller busy-waits on the result (two GetStat
 *    polls < BUSY_MS apart) it is raised above them until the job ends.
 *  - OpenAfs: the entry's first sector (DCZ1 header: inflated size) is read asynchronously, queued ahead of bulk
 *    transfers; IsOpenDone is 1 at once (CRI: AFS entry opens need no disc access). The inflated size is resident as in
 *    CRI (size list behind the AFS table, build_dc_afs.py), so size queries answer at once and a ReadNw of the game
 *    returns at once: its job waits for the header on the worker. Close, platform reads and entries without a listed
 *    size wait for the header. The read
 *    covers the first PF_SCT sectors when the shared prefetch buffer exists (carved while a load runs) and is free
 *    (see open prefetch); what it read is used as the start of the stream (no sector is read twice).
 * Differences vs CRI: buffers need not be 64-byte aligned (CRI returns -3; DMA needs 32, others bounce);
 * partial reads: a 'DCZ1' entry (<= 64 KiB) read from offset 0 is decoded only up to the requested end, straight into
 * the caller's buffer; a read from a later offset decodes the entry once into a cache (zcache); a 'DCZ2' entry decodes
 * only the segment streams that overlap the request (one straddling segment is kept per handle for the next read).
 * 'DCZ2' SKIP segments (src 0xFFFFFFFF, zlen 0; build_dc_afs.py SPLIT, today the SE bank wave data that src/aica/sndf.c
 * serves from SEBANK.BIN): bytes the game never reads, not stored on the DC disc. Every read returns them as zero (the
 * PS2 wave bytes do not exist here; zero is the one defined value, the same for whole and partial reads, run to run).
 * A whole read gives the 64 KiB ANON pages wholly inside back to the pool (they read as zero without a frame) and
 * clears the rest. */
#define ADXF_DC_ASYNC_API
#include "cri_adxf_dc.h"
#include "dc_inflate.h"
#include "dc_lzs.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define RAW_CHUNK  64        /* sectors per chained raw transfer (128 KiB) */
#define ZSLOT_SCT  32        /* compressed read-ahead slot: 64 KiB = one ANON frame = one drive command */
#define NZSLOT     2         /* ring: 128 KiB of compressed data ahead of the decoder. 2 x 64 KiB, not 4 x 32 KiB: same
                              * RAM, half the drive commands where 64 KiB is contiguous (tests/gdrom/host_loadcount.c,
                              * LZ AFS, 1148 DCZ4 whole reads: 7158 -> 4032 commands, 2 per span at most more than
                              * one-span-one-command). The decoder outruns the drive, so one slot in flight while
                              * the other is decoded keeps the drive busy (the next read is queued at the reader). */
#define BUSY_MS    4         /* GetStat polls closer than this = caller busy-waits */

/* ---- I/O backend: KOS raw GD-ROM sectors, or host stdio ---- */
#ifdef _arch_dreamcast
#include "dc_disc.h"
#include <kos/thread.h>
#include "dc_stackguard.h"   /* dc_thd_create: guarded worker stack */
#include "dc_hwwatch.h"
#include "../mem/dc_vmem.h"   /* dc_vm_note_file: finished reads make covered ANON pages CLEAN (docs/MEMORY_FIT.md section 17) */
#include <kos/mutex.h>
#include <kos/cond.h>
#include <kos/sem.h>
#include <malloc.h>
#define TABLE_ALLOC(n) memalign(32, (n))   /* 32-byte aligned: the table read DMAs in place (no bounce) */
#include <kos/timer.h>
typedef struct { int open; dc_disc_file f; } IOH;
static int io_open(IOH *h, const char *path) { h->open = dc_disc_open(path, &h->f) == 0; return h->open ? 0 : -1; }
static uint32_t io_size(IOH *h) { return h->f.size; }
static void io_close(IOH *h) { h->open = 0; }
static int io_read_sct(IOH *h, uint32_t sct, uint32_t n, void *buf) { return dc_disc_read(&h->f, sct, n, buf); }
static uint64_t now_us(void) { return timer_us_gettime64(); }
#else
#include <time.h>
typedef struct { int open; FILE *fp; } IOH;
static int io_open(IOH *h, const char *path) { h->fp = fopen(path, "rb"); h->open = h->fp != 0; return h->open ? 0 : -1; }
static uint32_t io_size(IOH *h) { long n; fseek(h->fp, 0, SEEK_END); n = ftell(h->fp); return (uint32_t)n; }
static void io_close(IOH *h) { if (h->fp) fclose(h->fp); h->fp = 0; h->open = 0; }
static int io_read_sct(IOH *h, uint32_t sct, uint32_t n, void *buf) {
    size_t got;
    if (fseek(h->fp, (long)sct * 2048, SEEK_SET)) return -1;
    got = fread(buf, 1, (size_t)n * 2048, h->fp);
    if (got < (size_t)n * 2048) memset((char *)buf + got, 0, (size_t)n * 2048 - got);  /* EOF padding */
    return 0;
}
static uint64_t now_us(void) { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return (uint64_t)t.tv_sec * 1000000u + t.tv_nsec / 1000; }
#define TABLE_ALLOC(n) malloc(n)
#endif

typedef struct {
    int      used, stat;
    IOH      io;
    uint32_t nfiles;
    uint32_t (*ent)[2];        /* packed (nfiles, KOS heap: sized by the real table): { start sector : 20, inflated bytes / 32 low : 12 },
                                * { stored bytes : 24, inflated bytes / 32 high : 8 }; inflated 0 = not known */
} PART;
#define ENT_SCT(p, i)   ((p)->ent[i][0] & 0xFFFFFu)
#define ENT_BYTES(p, i) ((p)->ent[i][1] & 0xFFFFFFu)
#define ENT_FULL(p, i)  (((p)->ent[i][0] >> 20 | (p)->ent[i][1] >> 24 << 12) << 5)

struct ADXF_OBJ {
    int      used, own_io;
    volatile int stat;
    uint32_t zsize;            /* compressed entry ('DCZ1'): stream bytes; 0 = stored; 'DCZ2': 1 (marker) */
    int      seg;              /* 'DCZ2' segment-list entry (build_dc_afs.py --leaf-share) */
    int      lz;               /* 'DCZ3' / 'DCZ4': layout of DCZ1 / DCZ2, streams are LZ4 sequences (dc_lzs.h), not DEFLATE */
    uint8_t *zcache;           /* 'DCZ1': inflated copy, only for reads at a non-zero offset (<= 64 KiB) */
    uint8_t *sc_buf;           /* 'DCZ2' partial reads: whole output of the last segment that straddled a read end */
    uint32_t sc_cap, sc_src, sc_zl, sc_len;   /* buffer bytes; that segment's stream (src, zlen) and output length */
    IOH      own;
    IOH     *io;
    uint32_t base_sct, size_byte;
    uint32_t full;             /* inflated bytes from the size list, 0 = not known: the answer while the header is on its way */
    volatile uint32_t pos_sct, nread_sct;
    /* current request */
    uint8_t *jbuf;
    uint32_t jsct, jdone, jpos;
    volatile int cancel, busy, open_pend, open_err;
    int      ra_wait;          /* open completes through the boot read-ahead (wait_open waits on g_acv) */
    int      no_ra;            /* platform caller (ADXF_DcReadSync): its reads do not drive the read-ahead */
    int      soft;             /* music (ADXF_DcReadTry): 1 + try number of the current read; a failure is the caller's, never the end */
    int      skipped;          /* current read had DCZ2 SKIP bytes (zero, not in the file): its pages are not file-backed */
    int32_t  ptid, flid;       /* AFS entry (ptid -1: ADXF_Open by name) */
    uint32_t pf_sct;           /* > 0: sectors [0, pf_sct) of the entry are in g_pf (open prefetch) */
    uint8_t *hdr;              /* entry sector 0 (OpenAfs header read; DCZ1 stream start, DCZ2 segment table): one sector,
                                * 32-byte aligned, allocated by the slot's first OpenAfs and kept with the slot */
    int      hdr_ok;           /* hdr holds sector 0. An open prefetch parses g_pf in place (no copy); a partial read
                                * copies it when the prefetch goes back (pf_done); a read after a whole read loads it
                                * from disc (hdr_load) */
    uint64_t t_start, last_poll;
#ifdef _arch_dreamcast
    dc_disc_req hreq, rreq;
    ADXF     qnext;
#endif
};

static PART  g_part[ADXF_PART_MAX];
static struct ADXF_OBJ g_file[ADXF_FILE_MAX];
static char  g_root[128];
static dc_inflate_ctx g_zctx;  /* worker (DC) / caller (host) only */

ADXF_DcStats adxf_stats;
#define HDR(f) ((f)->hdr)

void ADXF_DcSetRoot(const char *root) {
    strncpy(g_root, root ? root : "", sizeof g_root - 1);
}

static int open_path(IOH *h, const char *fname) {
    char p[256];
    size_t i, n;
    snprintf(p, sizeof p, "%s%s%s", g_root, (g_root[0] && fname[0] != '/' && fname[0] != '\\') ? "/" : "", fname);
    for (i = 0, n = strlen(p); i < n; i++) if (p[i] == '\\') p[i] = '/';
    return io_open(h, p);
}

static uint32_t rd32(const unsigned char *b) {
    return b[0] | (b[1] << 8) | (b[2] << 16) | ((uint32_t)b[3] << 24);
}

#ifdef DC_ADXF_TRACE
#define TRACE(...) printf(__VA_ARGS__)
#else
#define TRACE(...) ((void)0)
#endif

/* ---------------- re-read of one dropped file page (src/mem/dc_vmem.c, docs/MEMORY_FIT.md 19.2) ----------------
 * sa = absolute LBA of the entry's sector 0, sb = kind << 30 | absolute LBA of the AFS (DCZ2 stream offsets are AFS
 * bytes), eoff = offset of the page in the entry's content. The page holds exactly what the read wrote:
 *  - RAW: the disc bytes of the entry from eoff (whole-sector reads, so bytes past the entry are the disc's).
 *  - DCZ1 (entries <= 64 KiB): inflated bytes [eoff, eoff + 64 KiB) of the entry, zero past its raw size (run_z
 *    zero-fills there).
 *  - DCZ2 (entries without SKIP segments): the same, from the segments that overlap the page. build_dc_afs.py cuts every
 *    stream to <= 64 KiB of output (inline runs at entry offsets g + k * 64 KiB, g from assets/afs_grid.txt), so the segment table is a chunk index.
 * A GD-ROM command costs ~14 ms whatever its length (emulator, b46 DR) and a seek far more on a real drive, so commands,
 * not sectors, are minimised: a page costs ONE read covering the compressed span of every stream it overlaps (up to
 * RF_ISCT sectors, the common case; else one read per cluster of streams within RF_ISCT sectors; the stream holding
 * the page end is decoded only up to it, so it joins a read that holds its start and the rest is read only if the
 * decoder gets that far). The segment index
 * comes from a small cache (RF_TCN entries, a window of up to RF_TCR rows around the page: the whole table of most
 * entries); a miss reads the header first (one more command, RF_HSCT sectors, which also serve the stream bytes they
 * hold) and fills the cache. Each stream is decoded up to the page end only; a stream that starts before the page is
 * decoded from its start (DEFLATE has no entry point) straight into the page and shifted down, so the output is at
 * most 64 KiB + the part of that one stream before the page.
 * tmp1 = input sectors (64 KiB: RF_ISCT); tmp2 = inflate context, overlap list. Disc reads run in the caller. */
#define RF_RAW  0u
#define RF_DCZ1 1u
#define RF_DCZ2 2u
#ifdef _arch_dreamcast
#define RF_PAGE 65536u
#define RF_ISCT 32u                                      /* input sectors per command: tmp1 */
#define RF_HSCT 4u                                       /* header read: DCZ2 table up to 8 KiB, small DCZ1 streams whole */
#define RF_CTX  49152u
#define RF_OV   57344u
#define RF_NOV  ((RF_PAGE - RF_OV) / 16u)
#define RF_TCN  8u                                       /* segment-index cache: entries */
#define RF_TCR  64u                                      /* rows per entry (16 B each; 8 KiB in all; i24: 32 rows left
                                                          * 18 of g62 DR's 32 re-reads as index misses) */
typedef char rf_ctx_fits[sizeof(dc_inflate_ctx) <= RF_OV - RF_CTX ? 1 : -1];
typedef struct { uint8_t *buf; const uint8_t *mem; uint32_t mem_n, mem_o, lba, skip, left; int err; } RFIN;   /* stream: mem_n
                                              * bytes in memory, then (or only) at absolute LBA + first-sector skip */
static struct { uint32_t n, sct, cmds, una, segs, tmiss; uint64_t disc_us, inf_us, out; } rfs;
/* rows {out_off, raw_len, src (AFS byte offset), zlen} of entry (sa, sb) in table order, covering entry bytes [lo, hi);
 * DCZ1: one row, its stream after the 16-byte header */
static struct { uint32_t sa, sb, raw, lo, hi, n, use, lz; } rtc[RF_TCN];
static uint32_t rtr[RF_TCN][RF_TCR][4];
static uint32_t rtc_clock;
/* What the commands of the running re-read left in memory: sectors [lba, lba + n) at buf. The next page's streams start in the
 * last sector of this one's, so a read-on (below) takes that sector from here: asked for again it would cost a seek. */
static struct { uint32_t lba, n; uint8_t *buf; } rf_last;
static int rf_on;                                        /* a read-on runs (g_rtc_mtx held); 2: it may seek (a page of the stage's list) */
extern volatile uint32_t dc_vm_ahead_asked, dc_vm_ahead_stop;   /* src/mem/dc_vmem.c: the game waits for the page being read ahead; the run ends now */
extern int dc_vm_ahead_pause(void);                      /* until nobody else wants the CPU; 1 = the run ends */
#define RF_ON_DEC 2048u                                  /* input decoded between two looks at the other threads: ~0.3 ms */
#define RF_ON_SCT 8u                                     /* sectors per command of a read-on: 10-16 ms, what anybody else may wait */
static int rf_read_on(uint32_t lba, uint32_t n, uint8_t *buf) {
    const uint32_t end = rf_last.lba + rf_last.n;
    uint32_t k = 0, m;
    if (lba < rf_last.lba || lba > end) {                /* a seek */
        if (rf_on < 2) return -1;
        rf_last.lba = lba; rf_last.n = 0; rf_last.buf = buf;
    } else if (lba < end) {
        uint8_t *const at = rf_last.buf + (lba - rf_last.lba) * ADXF_SCT_SIZE;
        k = end - lba;
        if (at != buf) { memmove(buf, at, k * ADXF_SCT_SIZE); rf_last.lba = lba; rf_last.n = k; rf_last.buf = buf; }
    } else { rf_last.lba = lba; rf_last.n = 0; rf_last.buf = buf; }
    for (; k < n; k += m) {
        m = n - k < RF_ON_SCT ? n - k : RF_ON_SCT;
        int r;
        while ((r = dc_vm_ahead_stop ? -1 : dc_disc_read_on(lba + k, m, buf + k * ADXF_SCT_SIZE, rf_on > 1)) == 1 && rf_on > 1 && !dc_vm_ahead_asked)
            thd_sleep(4);                                /* the others first (music); a game read of a file ends the run (dc_vm_ahead_stop) */
        if (r) {
            if (dc_vm_ahead_stop || !dc_vm_ahead_asked) return -1;
            m = n - k;                                   /* the game waits for this page: as an ordinary re-read */
            if (dc_disc_read_lba(lba + k, m, buf + k * ADXF_SCT_SIZE)) return -1;
        }
        rf_last.n += m;
    }
    return 0;
}
static int rf_read(uint32_t lba, uint32_t n, void *buf) {
    uint64_t t0;
    int r;
    if (rf_on) return rf_read_on(lba, n, buf);
    t0 = now_us();
    r = dc_disc_read_lba(lba, n, buf);
    rfs.disc_us += now_us() - t0; rfs.cmds++; rfs.sct += n;
    if (rf_last.n && lba == rf_last.lba + rf_last.n && (uint8_t *)buf == rf_last.buf + rf_last.n * ADXF_SCT_SIZE) rf_last.n += n;
    else { rf_last.lba = lba; rf_last.n = n; rf_last.buf = buf; }
    return r;
}
static int rf_refill(void *user, const uint8_t **p, size_t *n) {
    RFIN *z = user;
    uint32_t want, nsct, len;
    if (z->err || !z->left) return 1;
    if (z->mem) {
        len = z->mem_n - z->mem_o < z->left ? z->mem_n - z->mem_o : z->left;
        if (rf_on) {                                     /* in pieces: the decode takes only time nobody else wants */
            if (dc_vm_ahead_pause()) { z->err = 1; return 1; }
            if (len > RF_ON_DEC) len = RF_ON_DEC;
        }
        *p = z->mem + z->mem_o; *n = len; z->left -= len;
        if ((z->mem_o += len) >= z->mem_n) z->mem = 0;
        return 0;
    }
    want = z->skip + z->left; nsct = (want + ADXF_SCT_SIZE - 1) / ADXF_SCT_SIZE;
    if (nsct > RF_ISCT) nsct = RF_ISCT;
    if (rf_read(z->lba, nsct, z->buf)) { z->err = 1; return 1; }
    len = nsct * ADXF_SCT_SIZE - z->skip;
    if (len > z->left) len = z->left;
    *p = z->buf + z->skip; *n = len;
    z->lba += nsct; z->skip = 0; z->left -= len;
    return 0;
}
/* Output bytes [lo, hi) of stream z (hi <= 64 KiB) to dst[0, hi - lo). lo > 0: bytes [0, hi) land in dst and are shifted
 * down, so dst must have hi bytes of room (the page, decoded before the streams after it). */
static int rf_seg(uint8_t *t2, RFIN *z, uint32_t lo, uint32_t hi, uint8_t *dst, int lz) {
    dc_inflate_ctx *c = (dc_inflate_ctx *)(t2 + RF_CTX);
    uint64_t t0 = now_us(), d0 = rfs.disc_us;
    long r;
    if (hi > RF_PAGE) return -1;                         /* never on a build_dc_afs.py disc (CHUNK) */
    c->yield = 0; c->yield_bytes = 0;
    r = lz ? dc_lzs_decode(dst, hi, 0, 0, rf_refill, z) : dc_inflate_head(c, dst, hi, rf_refill, z);
    if (lo && r == (long)hi) memmove(dst, dst + lo, hi - lo);
    rfs.inf_us += (now_us() - t0) - (rfs.disc_us - d0); rfs.out += hi; rfs.segs++;
    return r == (long)hi && !z->err ? 0 : -1;
}
/* Cache slot of entry (sa, sb): its own, else the least recently used */
static uint32_t rf_tc_slot(uint32_t sa, uint32_t sb) {
    uint32_t k, m = 0;
    for (k = 0; k < RF_TCN; k++) {
        if (rtc[k].sa == sa && rtc[k].sb == sb && rtc[k].n) return k;
        if (rtc[k].use < rtc[m].use) m = k;
    }
    return m;
}
/* Rows of DCZ2 table tab (ns rows) around page [eoff, pe) into slot s: the widest window (from +-2 MiB, one page less
 * per step; moved inside [0, raw) at the entry's ends) whose overlapping rows fit RF_TCR. Rows tile the entry, so the
 * rows overlapping a window cover one interval [lo, hi). Halving from +-2 MiB left an own-chunk-only table (one row
 * per 64 KiB) at +-1 MiB, 33 of the 64 rows. */
static void rf_tc_fill(uint32_t s, uint32_t sa, uint32_t sb, uint32_t raw, const uint8_t *tab, uint32_t ns, uint32_t eoff, uint32_t pe, uint32_t lz) {
    uint32_t x = RF_TCR / 2 * RF_PAGE, k, n, wlo, whi, w;
    for (;;) {
        w = pe - eoff + 2 * x;
        wlo = eoff > x ? eoff - x : 0;
        if (wlo + w > raw) wlo = raw > w ? raw - w : 0;
        whi = wlo + w;
        for (n = k = 0; k < ns; k++) {
            uint32_t oo = rd32(tab + 16 * k), rl = rd32(tab + 16 * k + 4);
            n += rl && oo < whi && oo + rl > wlo;
        }
        if (n <= RF_TCR) break;
        if (!x) { rtc[s].n = 0; return; }                /* more rows overlap the page than a slot holds: not cached */
        x = x > RF_PAGE ? x - RF_PAGE : 0;
    }
    rtc[s].sa = sa; rtc[s].sb = sb; rtc[s].raw = raw; rtc[s].lo = raw; rtc[s].hi = 0; rtc[s].n = 0; rtc[s].use = ++rtc_clock; rtc[s].lz = lz;
    for (k = 0; k < ns; k++) {
        const uint8_t *e = tab + 16 * k;
        uint32_t oo = rd32(e), rl = rd32(e + 4), *r = rtr[s][rtc[s].n];
        if (!rl || oo >= whi || oo + rl <= wlo) continue;
        r[0] = oo; r[1] = rl; r[2] = rd32(e + 8); r[3] = rd32(e + 12); rtc[s].n++;
        if (oo < rtc[s].lo) rtc[s].lo = oo;
        if (oo + rl > rtc[s].hi) rtc[s].hi = oo + rl;
    }
}
/* Whole read of a DCZ2 entry (inflate_segments, worker): its table is in memory, so when every row fits one slot the
 * index goes into the cache then (least recently used slot, as a re-read's miss would) and the first re-read of the
 * entry's pages needs no header read: after a stage load the cache holds the index of the last RF_TCN such entries. */
static void rf_tc_prefill(uint32_t sa, uint32_t sb, uint32_t raw, const uint8_t *tab, uint32_t ns, uint32_t lz) {
    uint32_t k, n = 0;
    for (k = 0; k < ns; k++) n += rd32(tab + 16 * k + 4) != 0;
    if (n && n <= RF_TCR) rf_tc_fill(rf_tc_slot(sa, sb), sa, sb, raw, tab, ns, 0, raw, lz);
}
/* Re-read attribution, printed after the "page re-reads" line (every 32 re-reads): the entries whose pages come back
 * most (AFS id, kind, re-reads, how many of them hit a page re-read before = dropped again, time in disc + inflate).
 * Says which entries a stored-raw build or the ANON keep rule would help. */
#define RF_NE 24
#define RF_NR 64
static struct { uint32_t sa, kind, n, again, us; } rfe[RF_NE];
static struct { uint32_t sa, eoff; } rfr[RF_NR];
static uint32_t rfr_i;
static void rf_note(uint32_t sa, uint32_t kind, uint32_t eoff, uint32_t us) {
    uint32_t again = 0, k, m = 0;
    for (k = 0; k < RF_NR; k++) again |= rfr[k].sa == sa && rfr[k].eoff == eoff && sa;
    rfr[rfr_i % RF_NR].sa = sa; rfr[rfr_i % RF_NR].eoff = eoff; rfr_i++;
    for (k = 0; k < RF_NE && rfe[k].n && rfe[k].sa != sa; k++) if (rfe[k].us < rfe[m].us) m = k;
    if (k == RF_NE) { k = m; rfe[k].n = rfe[k].again = rfe[k].us = 0; }   /* full: replace the cheapest */
    if (!rfe[k].n) { rfe[k].sa = sa; rfe[k].kind = kind; }
    rfe[k].n++; rfe[k].again += again; rfe[k].us += us;
}
static void rf_top(void) {
    static const char *const kn[4] = { "raw", "dcz1", "dcz2", "?" };
    char b[200];
    int o = snprintf(b, sizeof b, "adxf: re-read entries by time:");
    uint8_t done[RF_NE] = { 0 };
    for (int r = 0; r < 6; r++) {
        int best = -1;
        for (int k = 0; k < RF_NE; k++) if (rfe[k].n && !done[k] && (best < 0 || rfe[k].us > rfe[best].us)) best = k;
        if (best < 0) break;
        done[best] = 1;
        int32_t id = -1;
        PART *pt = &g_part[0];
        if (pt->stat == ADXF_STAT_READEND)
            for (uint32_t i = 0; i < pt->nfiles; i++) if (pt->io.f.lba + ENT_SCT(pt, i) == rfe[best].sa) { id = (int32_t)i; break; }
        o += snprintf(b + o, o < (int)sizeof b ? sizeof b - o : 0, " %s %ld %s n %lu again %lu %lu ms;", id >= 0 ? "id" : "lba",
                      id >= 0 ? (long)id : (long)rfe[best].sa, kn[rfe[best].kind & 3], (unsigned long)rfe[best].n,
                      (unsigned long)rfe[best].again, (unsigned long)(rfe[best].us / 1000));
    }
    printf("%s\n", b);
}
/* first sector of an archive entry (src/mem/dc_fileorder.c), 0 = none */
uint32_t dc_adxf_entry_lba(uint32_t part, uint32_t idx) {
    const PART *pt = &g_part[part < ADXF_PART_MAX ? part : 0];
    return part < ADXF_PART_MAX && pt->used && pt->stat == ADXF_STAT_READEND && idx < pt->nfiles ? pt->io.f.lba + ENT_SCT(pt, idx) : 0;
}
static int refill_page(uint8_t *dst, uint32_t sa, uint32_t sb, uint32_t eoff, uint8_t *t1, uint8_t *t2);
static mutex_t g_rtc_mtx;                      /* index cache: re-reads (caller thread) vs prefills (worker, trylock) */
/* the page after the one just re-read, with the same t1 (its sectors are still there) and t2: only what follows under the head, and
 * only while nobody else wants the drive. seek: 1 = any page, with a seek if it must; 2 = and t1 is a new frame. 0 = dst is filled, -1 = given up,
 * 1 = the game re-reads a page itself now: nothing tried */
int adxf_dc_refill_on(void *dstv, uint32_t sa, uint32_t sb, uint32_t eoff, void *t1v, void *t2v, int seek) {
    int rc = -1;
    if (mutex_trylock(&g_rtc_mtx)) return 1;
    if (seek > 1) { rf_last.lba = 0; rf_last.n = 0; }
    if ((uint8_t *)t1v != rf_last.buf) { rf_last.lba += rf_last.n; rf_last.n = 0; }   /* read into the page itself: the game's now */
    rf_on = seek ? 2 : 1;
    rc = refill_page(dstv, sa, sb, eoff, t1v, t2v);
    rf_on = 0;
    mutex_unlock(&g_rtc_mtx);
    return rc;
}
static int adxf_refill(void *dstv, uint32_t sa, uint32_t sb, uint32_t eoff, void *t1v, void *t2v) {
    uint64_t t0 = now_us();
    rfs.n++; rfs.una += (eoff & (RF_PAGE - 1)) != 0;
    if ((rfs.n & 31) == 0) {
        printf("adxf: page re-reads %lu (%lu unaligned, %lu index misses): disc %lu cmds %lu sct %lu ms, inflate %lu segs %lu KiB %lu ms\n",
               (unsigned long)rfs.n, (unsigned long)rfs.una, (unsigned long)rfs.tmiss, (unsigned long)rfs.cmds, (unsigned long)rfs.sct,
               (unsigned long)(rfs.disc_us / 1000), (unsigned long)rfs.segs, (unsigned long)(rfs.out >> 10),
               (unsigned long)(rfs.inf_us / 1000));
        rf_top();
    }
    dc_vm_ahead_stop = 1;                                /* a read-on that holds the mutex ends */
    mutex_lock(&g_rtc_mtx);
    rf_last.n = 0;
    dc_disc_hold(1);                                     /* (with the mutex: a read-on that has it must be able to end) */
    int rc = refill_page(dstv, sa, sb, eoff, t1v, t2v);
    dc_disc_hold(0);
    mutex_unlock(&g_rtc_mtx);
    rf_note(sa, sb >> 30, eoff, (uint32_t)(now_us() - t0));
    return rc;
}
static int refill_page(uint8_t *dst, uint32_t sa, uint32_t sb, uint32_t eoff, uint8_t *t1, uint8_t *t2) {
    uint32_t kind = sb >> 30, afs = sb & 0x3FFFFFFFu, raw, k, j, s, nov = 0, ia = RF_NOV, h0 = 0, hn = 0, pe, cov = 0, pass;
    uint32_t (*ov)[4] = (uint32_t (*)[4])(t2 + RF_OV);   /* segments overlapping the page, table (= disc) order */
    const uint32_t (*rows)[4] = 0;
    const uint8_t *tab = 0;
    int rc = 0, lz = 0;
    RFIN z;
    if (kind == RF_RAW) {                                /* 32 sectors straight into the page, then shift by the sector phase */
        uint32_t s0 = eoff / ADXF_SCT_SIZE, d = eoff % ADXF_SCT_SIZE;
        if (rf_read(sa + s0, RF_PAGE / ADXF_SCT_SIZE, dst)) return -1;
        if (d) {
            if (rf_read(sa + s0 + RF_PAGE / ADXF_SCT_SIZE, 1, t1)) return -1;
            memmove(dst, dst + d, RF_PAGE - d);
            memcpy(dst + RF_PAGE - d, t1, d);
        }
        return 0;
    }
    /* segment index: cached rows that cover the page, else the header (t1 then holds entry sectors [sa, sa + hn)) */
    s = rf_tc_slot(sa, sb);
    if (rtc[s].sa == sa && rtc[s].sb == sb && rtc[s].n &&
        (eoff >= rtc[s].raw || (rtc[s].lo <= eoff && (eoff + RF_PAGE < rtc[s].raw ? eoff + RF_PAGE : rtc[s].raw) <= rtc[s].hi))) {
        raw = rtc[s].raw; rows = (const uint32_t (*)[4])rtr[s]; j = rtc[s].n; rtc[s].use = ++rtc_clock; lz = (int)rtc[s].lz;
    } else {
        uint32_t hs = RF_HSCT;
        rfs.tmiss++;
        if (rf_read(sa, hs, t1)) { hs = 1; if (rf_read(sa, 1, t1)) return -1; }   /* 1 sector if RF_HSCT ran past the disc */
        h0 = sa; hn = hs;
        raw = rd32(t1 + 4);
        if (kind == RF_DCZ1) {
            if (memcmp(t1, "DCZ1", 4) && memcmp(t1, "DCZ3", 4)) return -1;
            lz = t1[3] == '3'; rtc[s].lz = (uint32_t)lz;
            rtc[s].sa = sa; rtc[s].sb = sb; rtc[s].raw = raw; rtc[s].lo = 0; rtc[s].hi = raw; rtc[s].n = 1; rtc[s].use = ++rtc_clock;
            rtr[s][0][0] = 0; rtr[s][0][1] = raw; rtr[s][0][2] = (sa - afs) * ADXF_SCT_SIZE + 16; rtr[s][0][3] = rd32(t1 + 8);
            rows = (const uint32_t (*)[4])rtr[s]; j = 1;
        } else {
            uint32_t ns = rd32(t1 + 8), hb = rd32(t1 + 12);
            if ((memcmp(t1, "DCZ2", 4) && memcmp(t1, "DCZ4", 4)) || hb != 16 + 16 * ns || hb > RF_PAGE) return -1;
            lz = t1[3] == '4';
            if (hb > hs * ADXF_SCT_SIZE) {               /* table longer than the header read (none on the current disc) */
                hn = (hb + ADXF_SCT_SIZE - 1) / ADXF_SCT_SIZE;
                if (rf_read(sa, hn, t1)) return -1;
            }
            tab = t1 + 16; j = ns;
            rf_tc_fill(s, sa, sb, raw, tab, ns, eoff, eoff + RF_PAGE < raw ? eoff + RF_PAGE : raw, (uint32_t)lz);
        }
    }
    if (eoff >= raw) { memset(dst, 0, RF_PAGE); return 0; }   /* past the raw size: zero */
    pe = eoff + RF_PAGE < raw ? eoff + RF_PAGE : raw;
    for (k = 0; k < j; k++) {                            /* overlap list (before t1 takes input: tab may be in t1) */
        uint32_t oo, rl, src, zl;
        if (rows) { oo = rows[k][0]; rl = rows[k][1]; src = rows[k][2]; zl = rows[k][3]; }
        else { const uint8_t *e = tab + 16 * k; oo = rd32(e); rl = rd32(e + 4); src = rd32(e + 8); zl = rd32(e + 12); }
        if (oo >= pe || oo + rl <= eoff || !rl) continue;
        if (nov == RF_NOV || src == 0xFFFFFFFFu) return -1;   /* SKIP: such entries are never noted */
        if (oo < eoff) ia = nov;                         /* the one stream that starts before the page */
        ov[nov][0] = oo; ov[nov][1] = rl; ov[nov][2] = src; ov[nov][3] = zl; nov++;
        cov += (oo + rl < pe ? oo + rl : pe) - (oo > eoff ? oo : eoff);
    }
    if (cov != pe - eoff) return -1;                     /* rows do not tile the page */
    /* clusters of streams within RF_ISCT sectors (table order = disc order), one read each; the cluster of the stream
     * that starts before the page first (its head is decoded in place), and within it that stream first */
    for (pass = 0; pass < 2 && !rc; pass++) {
        for (k = 0; k < nov && !rc; k = j) {
            uint32_t l0 = ov[k][2] / ADXF_SCT_SIZE, end = ov[k][2] + ov[k][3], n, a0, i;
            const uint8_t *base = 0;
            uint32_t part = nov;                         /* a stream the read holds only the head of (see below) */
            for (j = k + 1; j < nov && ov[j][2] >= l0 * ADXF_SCT_SIZE; j++) {
                uint32_t e = ov[j][2] + ov[j][3] > end ? ov[j][2] + ov[j][3] : end;
                if ((e + ADXF_SCT_SIZE - 1) / ADXF_SCT_SIZE - l0 > RF_ISCT) {
                    /* The stream holding the page end is decoded only up to it: when it starts inside this read's
                     * RF_ISCT sectors it joins the read as its last member; the decoder takes the bytes the read holds
                     * and reads the rest only if it needs them (an unaligned page: tail of chunk k + head of k + 1) */
                    if ((end + ADXF_SCT_SIZE - 1) / ADXF_SCT_SIZE - l0 <= RF_ISCT && ov[j][2] < (l0 + RF_ISCT) * ADXF_SCT_SIZE
                        && ov[j][0] + ov[j][1] > pe && j != ia) {
                        part = j++; end = (l0 + RF_ISCT) * ADXF_SCT_SIZE;
                    }
                    break;
                }
                end = e;
            }
            if ((ia >= k && ia < j) != !pass) continue;
            n = (end + ADXF_SCT_SIZE - 1) / ADXF_SCT_SIZE - l0; a0 = afs + l0;
            if (n <= RF_ISCT) {
                if (hn && a0 >= h0 && a0 + n <= h0 + RF_ISCT) {   /* within reach of what t1 holds: read only the rest */
                    if (a0 + n > h0 + hn && rf_read(h0 + hn, a0 + n - h0 - hn, t1 + hn * ADXF_SCT_SIZE)) return -1;
                    if (a0 + n > h0 + hn) hn = a0 + n - h0;
                } else {
                    if (rf_read(a0, n, t1)) return -1;
                    h0 = a0; hn = n;
                }
                base = t1 + (a0 - h0) * ADXF_SCT_SIZE;
            } else hn = 0;                               /* one stream longer than RF_ISCT: streamed through t1 */
            for (i = 0; i < j - k && !rc; i++) {        /* the stream before the page (ia) first, then table order */
                uint32_t q = !pass ? (!i ? ia : k + i - 1 + (k + i - 1 >= ia)) : k + i, oo, a, b;
                oo = ov[q][0]; a = oo > eoff ? oo : eoff; b = oo + ov[q][1] < pe ? oo + ov[q][1] : pe;
                memset(&z, 0, sizeof z); z.buf = t1; z.left = ov[q][3];
                if (base) { z.mem = base + (ov[q][2] - l0 * ADXF_SCT_SIZE); z.mem_n = z.left; }
                else { z.lba = afs + ov[q][2] / ADXF_SCT_SIZE; z.skip = ov[q][2] % ADXF_SCT_SIZE; }
                if (q == part) {                         /* last member (table order = decode order here) */
                    uint32_t at = ov[q][2] + (z.mem_n = (l0 + RF_ISCT) * ADXF_SCT_SIZE - ov[q][2]);
                    z.lba = afs + at / ADXF_SCT_SIZE; z.skip = at % ADXF_SCT_SIZE;
                }
                rc = rf_seg(t2, &z, a - oo, b - oo, dst + (a - eoff), lz);
                if (q == part && z.mem_n < ov[q][3] && z.left < ov[q][3] - z.mem_n) hn = 0;   /* t1 took the rest */
            }
        }
    }
    if (!rc && pe < eoff + RF_PAGE) memset(dst + (pe - eoff), 0, eoff + RF_PAGE - pe);   /* past the raw size */
    return rc;
}
#endif

/* ---------------- job completion ---------------- */
#ifdef _arch_dreamcast
static mutex_t   g_am;                         /* job hand-off between game threads, reader and worker */
static condvar_t g_acv;
static kthread_t *g_worker;
static semaphore_t g_wsem;
static int g_sync_ok;                          /* .bss: cleared by a soft restart, unlike initialised .data */
static void sync_init(void) {                  /* first ADXF call of a run (boot is single-threaded here) */
    if (g_sync_ok) return;
    mutex_init(&g_am, MUTEX_TYPE_NORMAL); cond_init(&g_acv); sem_init(&g_wsem, 0); mutex_init(&g_rtc_mtx, MUTEX_TYPE_NORMAL);
    dc_vm_set_refill(adxf_refill);
    DC_HW_NAME(&g_am, "adxf mtx"); DC_HW_NAME(&g_acv, "adxf cv"); DC_HW_NAME(&g_wsem, "adxf wk");
    g_sync_ok = 1;
}
#else
static void sync_init(void) {}
#endif

static void finish(ADXF f, int st) {
    uint64_t dt = now_us() - f->t_start;
    if (st == ADXF_STAT_READEND) { f->nread_sct = f->jsct; f->pos_sct = f->jpos + f->jsct; }
    else if (st == ADXF_STAT_STOP) f->nread_sct = f->jdone;
    adxf_stats.jobs++;
    adxf_stats.job_us += dt;
    if (dt > adxf_stats.job_max_us) adxf_stats.job_max_us = dt;
    if (st == ADXF_STAT_ERROR) adxf_stats.errors++;
    TRACE("ADXF T %u done %p st %d sct %u %u us\n", (unsigned)(now_us() / 1000), (void *)f, st, (unsigned)f->jsct, (unsigned)dt);
#ifdef _arch_dreamcast
    /* file-backed pages: source = entry LBA + {kind, AFS LBA} (cri refill below), content offset of jbuf */
    if (st == ADXF_STAT_READEND && f->jbuf)
        dc_vm_note_file((uint32_t)(uintptr_t)f->jbuf, f->jsct * ADXF_SCT_SIZE, f->skipped ? 0 : f->io->f.lba + f->base_sct,
                        ((uint32_t)(!f->zsize ? RF_RAW : f->seg ? RF_DCZ2 : RF_DCZ1) << 30) | (f->io->f.lba & 0x3FFFFFFFu), f->jpos * ADXF_SCT_SIZE);
#endif
    __asm__ volatile("" ::: "memory");             /* data and counters before the status (single CPU: compiler order) */
    f->stat = st;
#ifdef _arch_dreamcast
    mutex_lock(&g_am);
    f->busy = 0;
    cond_broadcast(&g_acv);
    mutex_unlock(&g_am);
    if (g_worker && thd_get_current() == g_worker) thd_set_prio(g_worker, PRIO_DEFAULT + 1);
#else
    f->busy = 0;
#endif
}

/* ---------------- open prefetch ----------------
 * OpenAfs reads the first PF_SCT sectors of the entry (not just the header sector) into one shared buffer when
 * it is free: the median DCZ1 entry is 16 KiB, so most files need no further disc request, and for larger ones
 * the first 64 KiB (one ring slot's worth: one command) is fetched during the game's open -> ReadNw gap. The buffer belongs to one handle from OpenAfs
 * until its first span has been inflated (or Close); a concurrent open falls back to a 1-sector header read.
 * The boot read-ahead (below) fills up to PF_SCT sectors of the same buffer before the open. */
#define PF_SCT ZSLOT_SCT      /* 64 KiB: whole entry for 6 of the 10 boot files (7..23 sectors), head of the rest */
#ifdef _arch_dreamcast
static uint8_t *g_pf;                  /* PF_SCT sectors (one 64 KiB frame), carved on demand: pf_get / adxf_bufs_idle */
static dc_disc_req g_ra_req;           /* boot read-ahead: sectors [0, PF_SCT) of the next entry */
#else
static uint8_t g_pf[PF_SCT * ADXF_SCT_SIZE] __attribute__((aligned(32)));
#endif
static void ra_kick(int32_t ptid, int32_t after);
static ADXF g_pf_owner;
int adxf_dc_prefetch = 1;                             /* test hook: 0 = header-only open read */
static void pf_release(ADXF f) {
#ifdef _arch_dreamcast
    mutex_lock(&g_am);
#endif
    if (g_pf_owner == f) g_pf_owner = 0;
    f->pf_sct = 0;
#ifdef _arch_dreamcast
    mutex_unlock(&g_am);
#endif
}

/* ---------------- compressed entries: ring of read-ahead slots + streaming inflate ---------------- */
typedef struct {
    ADXF f;
    uint32_t total, nchunks, cons, next;   /* stream bytes incl. 16-byte header; ring chunks */
    uint32_t s0;                           /* first entry sector read through the ring (1, or open-prefetch length) */
    const uint8_t *head;                   /* sectors [0, s0) of the entry */
    int first, err, pf, keep;              /* keep: partial read, sector 0 goes to HDR(f) with the prefetch */
} ZSRC;
/* The prefetch goes back after the first read job. A whole read (the game: open, size, ReadNw, Close) leaves HDR(f)
 * unfilled; a partial read copies sector 0 there first, since more reads of the handle follow. */
static void pf_done(ADXF f, int keep) {
    if (keep && f->pf_sct && !f->hdr_ok) { memcpy(HDR(f), g_pf, ADXF_SCT_SIZE); f->hdr_ok = 1; }
    pf_release(f);
}
#ifdef _arch_dreamcast
/* The ring (NZSLOT x 64 KiB frames, one slot each) and g_pf are not .bss: an inflate job carves both from
 * the ANON pool (ring_get), the boot read-ahead carves g_pf (ra_kick), and both go back after ADXF_IDLE_MS without a job
 * (worker, adxf_bufs_idle). An open uses the prefetch only while g_pf exists (a load is running); otherwise it reads
 * the header sector alone. DR gameplay runs no inflate job (b53: adxf thread 0 ms per PROF window), so it holds none
 * of their 192 KiB (3 frames; .bss before i13, docs/MEMORY_FIT.md section 21). Stored-entry reads (ADX / movie
 * streaming by DMA into the caller's buffer) and file-page re-reads (dc_vmem buffers) never used them. */
typedef char ring_slot_is_one_frame[ZSLOT_SCT * ADXF_SCT_SIZE == 65536u ? 1 : -1];   /* physically contiguous */
static uint8_t *g_rf[NZSLOT];
#define RING(s) g_rf[s]
static dc_disc_req g_sreq[NZSLOT];
#else
static uint8_t g_ring[NZSLOT][ZSLOT_SCT * ADXF_SCT_SIZE] __attribute__((aligned(32)));
#define RING(s) g_ring[s]
#endif

static uint32_t chunk_sct(const ZSRC *z, uint32_t c) {   /* sectors of chunk c (chunk 0 starts at entry sector s0) */
    uint32_t nsct = (z->total + ADXF_SCT_SIZE - 1) / ADXF_SCT_SIZE - z->s0, s = c * ZSLOT_SCT;
    return nsct - s < ZSLOT_SCT ? nsct - s : ZSLOT_SCT;
}
static void slot_fetch(ZSRC *z) {                       /* issue the next chunk into its ring slot */
    uint32_t c = z->next++, s = c % NZSLOT;
#ifdef _arch_dreamcast
    dc_disc_req *r = &g_sreq[s];
    memset(r, 0, sizeof *r);
    r->lba = z->f->io->f.lba + z->f->base_sct + z->s0 + c * ZSLOT_SCT;
    r->nsct = chunk_sct(z, c);
    r->buf = RING(s);
    if (dc_disc_submit(r, 0)) z->err = 1;
#else
    if (io_read_sct(z->f->io, z->f->base_sct + z->s0 + c * ZSLOT_SCT, chunk_sct(z, c), RING(s))) z->err = 1;
#endif
}
static void slot_drain(ZSRC *z) {                       /* wait for every issued slot (ring reuse / cancel) */
#ifdef _arch_dreamcast
    int s;
    for (s = 0; s < NZSLOT; s++) dc_disc_wait(&g_sreq[s]);
#else
    (void)z;
#endif
}

static int zrefill(void *user, const uint8_t **p, size_t *n) {
    ZSRC *z = user;
    uint32_t c, off, len;
    if (z->first) {                                     /* sectors [0, s0) = header + start of the stream */
        z->first = 0;
        len = z->total < z->s0 * ADXF_SCT_SIZE ? z->total : z->s0 * ADXF_SCT_SIZE;
        *p = z->head + 16; *n = len - 16;
        return len <= 16;
    }
    if (z->pf) { z->pf = 0; pf_done(z->f, z->keep); }   /* prefetch span consumed */
    if (z->cons > 0 && z->next < z->nchunks) slot_fetch(z);     /* previous slot consumed: refill it */
    if (z->err || z->f->cancel || z->cons >= z->nchunks) return 1;
    c = z->cons++;
#ifdef _arch_dreamcast
    {
        uint64_t t0 = now_us();
        int e = dc_disc_wait(&g_sreq[c % NZSLOT]);
        adxf_stats.zwait_us += now_us() - t0;
        if (e) { z->err = 1; return 1; }
    }
#endif
    off = (z->s0 + c * ZSLOT_SCT) * ADXF_SCT_SIZE;
    len = z->total - off < ZSLOT_SCT * ADXF_SCT_SIZE ? z->total - off : ZSLOT_SCT * ADXF_SCT_SIZE;
    z->f->jdone = (uint32_t)((uint64_t)z->f->jsct * c / z->nchunks);   /* progress estimate (GetNumReadSct) */
    z->f->nread_sct = z->f->jdone;
    *p = RING(c % NZSLOT); *n = len;
    return 0;
}

/* Platform buffers of a partial read: 32 KiB and more from the ANON pool (not the KOS heap reserve). */
static void *pbuf_alloc(uint32_t n) {
#ifdef _arch_dreamcast
    void *p = n >= 0x8000u ? dc_vm_anon_carve(n) : NULL;
    if (p) return p;
#endif
    return malloc(n);
}
static void pbuf_free(void *p) {
#ifdef _arch_dreamcast
    if (p && dc_vm_anon_uncarve(p)) return;
#endif
    free(p);
}
#ifdef _arch_dreamcast
static struct { uint32_t ring, pf, idle; } g_bufs;     /* carves of the ring / g_pf, idle hand-backs */
static void *dma_buf(uint32_t n) {                     /* ANON carve (64 KiB aligned), else KOS heap, 32-byte aligned (no bounce) */
    void *p = dc_vm_anon_carve(n);
    return p ? p : memalign(32, n);
}
static int pf_get(void) {                              /* under g_am; 1 = g_pf is there */
    if (!g_pf && (g_pf = (uint8_t *)dma_buf(PF_SCT * ADXF_SCT_SIZE))) g_bufs.pf++;
    return g_pf != 0;
}
static int ring_get(void) {                            /* inflate job (worker: the ring's only user); 0 ok */
    for (unsigned k = 0; k < NZSLOT; k++)
        if (!g_rf[k]) {
            if (!(g_rf[k] = (uint8_t *)dma_buf(ZSLOT_SCT * ADXF_SCT_SIZE))) { printf("ADXF: no memory for the read ring\n"); return -1; }
            g_bufs.ring++;
        }
    mutex_lock(&g_am); pf_get(); mutex_unlock(&g_am);  /* a load runs: the next opens of it prefetch (optional) */
    return 0;
}
#else
#define ring_get() 0
#endif

/* Inflates entry bytes [0, cap) into dst (cap = size_byte: the whole entry; less: a 'DCZ1' head, the decoder stops
 * there). 0 ok. */
static int inflate_segments(ADXF f, uint8_t *dst, uint32_t lo, uint32_t hi, int zero_skips);
static int hdr_load(ADXF f) {                           /* sector 0 in HDR(f) when the open prefetch is gone; 0 ok */
    if (f->pf_sct || f->hdr_ok) return 0;
    if (io_read_sct(f->io, f->base_sct, 1, HDR(f))) return -1;
    f->hdr_ok = 1;
    return 0;
}
static int inflate_entry(ADXF f, uint8_t *dst, int zero_skips, uint32_t cap) {
    ZSRC z;
    long r;
    uint64_t t0 = now_us();
    uint32_t nsct;
    if (hdr_load(f)) return -1;
    if (f->seg) return inflate_segments(f, dst, 0, cap, zero_skips);
    memset(&z, 0, sizeof z);
    z.f = f; z.total = 16 + f->zsize; z.first = 1; z.keep = cap < f->size_byte;
    z.s0 = 1; z.head = HDR(f);
    if (f->pf_sct) { z.s0 = f->pf_sct; z.head = g_pf; z.pf = 1; adxf_stats.pf_hits++; }   /* open prefetch */
    nsct = (z.total + ADXF_SCT_SIZE - 1) / ADXF_SCT_SIZE;
    z.nchunks = nsct > z.s0 ? (nsct - z.s0 + ZSLOT_SCT - 1) / ZSLOT_SCT : 0;
    if (z.nchunks && ring_get()) { if (z.pf) pf_release(f); return -1; }
    while (z.next < z.nchunks && z.next < NZSLOT) slot_fetch(&z);
    r = f->lz ? dc_lzs_decode(dst, cap, 0, 0, zrefill, &z)
      : cap < f->size_byte ? dc_inflate_head(&g_zctx, dst, cap, zrefill, &z) : dc_inflate_ex(&g_zctx, dst, f->size_byte, 0, 0, zrefill, &z);
    slot_drain(&z);
    if (z.pf) pf_done(f, z.keep);
    adxf_stats.zin_bytes += z.total;
    adxf_stats.zout_bytes += cap;
    adxf_stats.inflate_us += now_us() - t0;
    return (r == (long)cap && (!z.err || cap < f->size_byte)) ? 0 : -1;
}

/* ---------------- 'DCZ2' entries: segment list (build_dc_afs.py --leaf-share) ----------------
 * {'DCZ2', u32 raw size, u32 nseg, u32 hdr bytes = 16 + 16 * nseg}, then nseg x {u32 out_off, u32 raw_len,
 * u32 src, u32 zlen} sorted by src (absolute byte offset in the AFS of a raw-DEFLATE stream that inflates to raw_len
 * bytes at out_off). Segments tile the entry. Streams closer than SEG_GAP bytes on disc are read as one span through
 * the same ring as DCZ1 (the gap is read and skipped: cheaper than a seek), so a group of shared leaves costs one
 * extra span per entry. The entry's first sectors already read by the open (header sector or open prefetch / boot
 * read-ahead in g_pf) serve the start of the first span, so no sector is read twice and the first span continues
 * sequentially. The next span is read ahead into the ring slots the current one frees (its chunks continue the slot
 * sequence: base), so its seek and first chunks overlap the inflate of this span's last chunks; it is used when the
 * span the loop reaches has the same sectors (else read again). Pure copy semantics: the inflated bytes are exactly
 * the original container. */
#define SEG_GAP (64 * 1024)
#define SEG_SKIP 0xFFFFFFFFu                   /* src of a SKIP segment: nothing stored, reads as zero */
static uint64_t g_skip_bytes;                  /* SKIP bytes read (ADXF_DcStatsPrint) */
/* SKIP bytes of a whole read: zero. 64 KiB ANON pages wholly inside go back to the pool (demand-zero: no frame, the
 * stale content of a reused buffer is gone); any page still backed or not ANON, and the edges, are cleared. */
static void skip_zero(uint8_t *p, uint32_t n) {
#ifdef _arch_dreamcast
    uint32_t va = (uint32_t)(uintptr_t)p, lo = (va + 0xFFFFu) & ~0xFFFFu, hi = (va + n) & ~0xFFFFu, pa;
    if (lo >= va && lo < hi) {                          /* at least one whole page */
        dc_vm_anon_release(lo, hi - lo);
        memset(p, 0, lo - va);
        for (uint32_t v = lo; v < hi; v += DC_VM_FRAME)
            if (dc_vm_anon_peek(v, &pa) != 0) memset((uint8_t *)(uintptr_t)v, 0, DC_VM_FRAME);
        memset((uint8_t *)(uintptr_t)hi, 0, va + n - hi);
        return;
    }
#endif
    memset(p, 0, n);
}
typedef struct RSRC {
    ADXF f;
    uint32_t sct0, nsct, nchunks, cur, next;   /* span: absolute AFS sectors [sct0, sct0 + nsct), ring chunks */
    uint32_t base;                             /* ring slot of chunk 0 */
    struct RSRC *nx;                           /* next span, read ahead into the slots this one frees */
    uint32_t pos, seg_end;                     /* absolute byte position / end of the current segment */
    const uint8_t *head;                       /* bytes [hlo, hhi) of the AFS already in memory (entry start) */
    uint32_t hlo, hhi;
    int ready, err;
} RSRC;
static void r_fetch(RSRC *z) {
    uint32_t c = z->next++, s = (z->base + c) % NZSLOT, n = z->nsct - c * ZSLOT_SCT;
    if (n > ZSLOT_SCT) n = ZSLOT_SCT;
#ifdef _arch_dreamcast
    {
        dc_disc_req *r = &g_sreq[s];
        dc_disc_wait(r);                                /* a chunk of an earlier span read but never consumed */
        memset(r, 0, sizeof *r);
        r->lba = z->f->io->f.lba + z->sct0 + c * ZSLOT_SCT; r->nsct = n; r->buf = RING(s);
        if (dc_disc_submit(r, 0)) z->err = 1;
    }
#else
    if (io_read_sct(z->f->io, z->sct0 + c * ZSLOT_SCT, n, RING(s))) z->err = 1;
#endif
}
static int r_wait(RSRC *z) {                            /* chunk cur is in its slot (DMA finished) */
    if (z->ready) return 0;
#ifdef _arch_dreamcast
    {
        uint64_t t0 = now_us();
        int e = dc_disc_wait(&g_sreq[(z->base + z->cur) % NZSLOT]);
        adxf_stats.zwait_us += now_us() - t0;
        if (e) { z->err = 1; return -1; }
    }
#endif
    z->ready = 1;
    return 0;
}
/* Next span's chunks into the slots this span no longer needs: next-span chunk c takes the slot of this span's chunk
 * nchunks + c - NZSLOT, free once that chunk is consumed (index < cur) or when it does not exist (index < 0). */
static void r_ahead(RSRC *z) {
    RSRC *x = z->nx;
    if (!x) return;
    while (x->next < x->nchunks && x->next + z->nchunks < z->cur + NZSLOT) r_fetch(x);
}
static int rrefill(void *user, const uint8_t **p, size_t *n) {
    RSRC *z = user;
    uint32_t cb, ce;
    if (z->err || z->f->cancel || z->pos >= z->seg_end) return 1;
    if (z->head && z->pos >= z->hlo && z->pos < z->hhi) {           /* served by the open read */
        ce = z->hhi < z->seg_end ? z->hhi : z->seg_end;
        *p = z->head + (z->pos - z->hlo); *n = ce - z->pos; z->pos = ce;
        return 0;
    }
    if (z->pos < z->sct0 * ADXF_SCT_SIZE) { z->err = 1; return 1; }
    for (;;) {
        cb = (z->sct0 + z->cur * ZSLOT_SCT) * ADXF_SCT_SIZE; ce = cb + ZSLOT_SCT * ADXF_SCT_SIZE;
        if (z->pos < ce) break;
        if (r_wait(z)) return 1;                        /* never reuse a slot whose DMA is still running */
        z->cur++; z->ready = 0;                         /* chunk consumed or skipped: its slot takes the next chunk */
        if (z->next < z->nchunks) r_fetch(z);
        r_ahead(z);
        if (z->err || z->cur >= z->nchunks) { z->err = 1; return 1; }
    }
    if (z->cur >= z->nchunks || r_wait(z)) { z->err = 1; return 1; }
    *p = RING((z->base + z->cur) % NZSLOT) + (z->pos - cb);
    ce = ce < z->seg_end ? ce : z->seg_end;
    *n = ce - z->pos; z->pos = ce;
    return 0;
}
/* Segment cache of a handle ('DCZ2' partial reads): rl bytes of buffer. NULL: no memory. */
static uint8_t *sc_get(ADXF f, uint32_t rl) {
    if (f->sc_buf && f->sc_cap >= rl) return f->sc_buf;
    pbuf_free(f->sc_buf);
    f->sc_buf = (uint8_t *)pbuf_alloc(rl); f->sc_cap = f->sc_buf ? rl : 0; f->sc_len = 0; f->sc_src = SEG_SKIP;
    return f->sc_buf;
}
static void sc_free(ADXF f) { pbuf_free(f->sc_buf); f->sc_buf = 0; f->sc_cap = f->sc_len = 0; f->sc_src = SEG_SKIP; }
static int sc_hit(ADXF f, uint32_t src, uint32_t zl, uint32_t rl) {
    return f->sc_buf && f->sc_src == src && f->sc_zl == zl && f->sc_len == rl;
}
#define SEG(i, w) rd32(h + 16 + 16 * (i) + 4 * (w))   /* w: 0 out_off, 1 raw_len, 2 src, 3 zlen */
#define SEG_IN(i) (SEG(i, 0) < hi && SEG(i, 0) + SEG(i, 1) > lo)
/* Ring source of the span that starts at segment k (needed segments within SEG_GAP of each other on disc; the entry's
 * sectors [0, hn) in memory serve its start). Returns the span's last needed segment. */
static uint32_t span_at(ADXF f, const uint8_t *h, uint32_t ns, uint32_t k, uint32_t lo, uint32_t hi, uint32_t hn, RSRC *z) {
    uint32_t j = k, end = SEG(k, 2) + SEG(k, 3);
    for (uint32_t m = k + 1; m < ns && SEG(m, 2) != SEG_SKIP && SEG(m, 2) <= end + SEG_GAP; m++) {
        if (!SEG_IN(m)) continue;                       /* read through, not decoded */
        j = m; if (SEG(m, 2) + SEG(m, 3) > end) end = SEG(m, 2) + SEG(m, 3);
    }
    memset(z, 0, sizeof *z);
    z->f = f; z->sct0 = SEG(k, 2) / ADXF_SCT_SIZE;
    z->head = f->pf_sct ? g_pf : HDR(f); z->hlo = f->base_sct * ADXF_SCT_SIZE; z->hhi = z->hlo + hn * ADXF_SCT_SIZE;
    if (z->sct0 >= f->base_sct && z->sct0 < f->base_sct + hn) z->sct0 = f->base_sct + hn;   /* ring after the head */
    z->nsct = (end + ADXF_SCT_SIZE - 1) / ADXF_SCT_SIZE;
    z->nsct = z->nsct > z->sct0 ? z->nsct - z->sct0 : 0;
    z->nchunks = (z->nsct + ZSLOT_SCT - 1) / ZSLOT_SCT;
    return j;
}
/* The span the segment loop reaches from segment k with the segment cache as it is now (prediction for read-ahead).
 * 0: none (SKIP segments sort last). */
static int span_next(ADXF f, const uint8_t *h, uint32_t ns, uint32_t k, uint32_t lo, uint32_t hi, uint32_t hn, RSRC *z) {
    while (k < ns && SEG(k, 2) != SEG_SKIP && (!SEG_IN(k) || sc_hit(f, SEG(k, 2), SEG(k, 3), SEG(k, 1)))) k++;
    if (k >= ns || SEG(k, 2) == SEG_SKIP) return 0;
    span_at(f, h, ns, k, lo, hi, hn, z);
    return 1;
}
/* Writes entry bytes [lo, hi) to dst (dst[0] = byte lo); the whole entry is lo 0, hi size_byte. Only the segments that
 * overlap [lo, hi) are read and decoded. A segment that straddles lo or hi is decoded whole into the handle's segment
 * cache and its part copied: a sequential partial read that continues inside it copies again instead of decoding it
 * a second time. */
static int inflate_segments(ADXF f, uint8_t *dst, uint32_t lo, uint32_t hi, int zero_skips) {
    const uint8_t *h;
    uint32_t hn, ns, hb, k = 0, done = 0, lsrc = 0, lzl = 0, lvalid = 0;   /* entry sectors [0, hn) in memory */
    uint8_t *hb_buf = 0;
    const uint8_t *lout = 0;                            /* output of the last decoded stream (repeated leaves) */
    uint64_t t0 = now_us();
    int rc = 0;
    RSRC nx;                                            /* next span, read ahead (nx.f 0: none) */
    nx.f = 0;
    if (hdr_load(f)) return -1;                         /* partial reads come here directly */
    h = f->pf_sct ? g_pf : HDR(f); hn = f->pf_sct ? f->pf_sct : 1;
    ns = rd32(h + 8); hb = rd32(h + 12);
    if (hb != 16 + 16 * ns || lo > hi || hi > f->size_byte) return -1;
    if (f->pf_sct) adxf_stats.pf_hits++;
    if (hb > hn * ADXF_SCT_SIZE) {                      /* long segment list beyond what the open read */
        uint32_t n = (hb + ADXF_SCT_SIZE - 1) / ADXF_SCT_SIZE;
        if (!(hb_buf = (uint8_t *)malloc(n * ADXF_SCT_SIZE)) || io_read_sct(f->io, f->base_sct, n, hb_buf)) { free(hb_buf); return -1; }
        h = hb_buf;
    }
    while (k < ns && !rc) {                             /* one span: needed segments within SEG_GAP of each other */
        RSRC z;
        uint32_t j;
        uint32_t oo = SEG(k, 0), rl = SEG(k, 1);
        if (oo + rl > f->size_byte || oo + rl < oo) { rc = -1; break; }
        if (SEG(k, 2) == SEG_SKIP) {                    /* SKIP (sorted last): no disc read, no store */
            uint32_t a = oo > lo ? oo : lo, e = oo + rl < hi ? oo + rl : hi;
            if (SEG(k, 3)) { rc = -1; break; }
            if (a < e) {
                if (zero_skips) memset(dst + (a - lo), 0, e - a); else { skip_zero(dst + (a - lo), e - a); f->skipped = 1; }
                done += e - a; g_skip_bytes += e - a;
            }
            k++;
            continue;
        }
        if (!SEG_IN(k) || sc_hit(f, SEG(k, 2), SEG(k, 3), rl)) {   /* not needed, or in the segment cache */
            if (SEG_IN(k)) {
                uint32_t a = oo > lo ? oo : lo, e = oo + rl < hi ? oo + rl : hi;
                memcpy(dst + (a - lo), f->sc_buf + (a - oo), e - a); done += e - a;
                lout = f->sc_buf; lvalid = rl; lsrc = SEG(k, 2); lzl = SEG(k, 3);
            }
            k++;
            continue;
        }
        j = span_at(f, h, ns, k, lo, hi, hn, &z);
        if (nx.f && !nx.err && nx.sct0 == z.sct0 && nx.nsct == z.nsct) z = nx;   /* read ahead during the last span */
        nx.f = 0; z.nx = 0;
        if (span_next(f, h, ns, j + 1, lo, hi, hn, &nx)) { nx.base = (z.base + z.nchunks) % NZSLOT; z.nx = &nx; }
        if ((z.nchunks || z.nx) && ring_get()) { rc = -1; break; }
        while (z.next < z.nchunks && z.next < NZSLOT) r_fetch(&z);
        r_ahead(&z);
        for (; k <= j; k++) {
            uint32_t src = SEG(k, 2), zl = SEG(k, 3), a, e;
            uint8_t *o;
            oo = SEG(k, 0); rl = SEG(k, 1);
            if (oo + rl > f->size_byte) { rc = -1; break; }
            if (!SEG_IN(k)) continue;
            a = oo > lo ? oo : lo; e = oo + rl < hi ? oo + rl : hi;
            if (lout && src == lsrc && zl == lzl && lvalid >= e - oo) {   /* same stream again (repeated leaf) */
                memcpy(dst + (a - lo), lout + (a - oo), e - a); done += e - a; continue;
            }
            if (sc_hit(f, src, zl, rl)) { memcpy(dst + (a - lo), f->sc_buf + (a - oo), e - a); done += e - a; continue; }
            if (src < z.pos) { rc = -1; break; }
            if (a == oo && e == oo + rl) o = dst + (oo - lo);   /* whole segment inside the request */
            else if (!(o = sc_get(f, rl))) { printf("ADXF: no memory for a %u-byte segment cache\n", (unsigned)rl); rc = -1; break; }
            else f->sc_src = SEG_SKIP;                  /* cache invalid until the decode below succeeds */
            z.pos = src; z.seg_end = src + zl;
            if ((f->lz ? dc_lzs_decode(o, rl, 0, 0, rrefill, &z) : dc_inflate_ex(&g_zctx, o, rl, 0, 0, rrefill, &z)) != (long)rl || z.err) { rc = -1; break; }
            if (o == f->sc_buf) { f->sc_src = src; f->sc_zl = zl; f->sc_len = rl; memcpy(dst + (a - lo), o + (a - oo), e - a); }
            lout = o; lvalid = rl; lsrc = src; lzl = zl;
            done += e - a;
            adxf_stats.zin_bytes += zl;
            f->jdone = (uint32_t)((uint64_t)f->jsct * done / (hi - lo ? hi - lo : 1)); f->nread_sct = f->jdone;
        }
    }
    slot_drain((ZSRC *)0);                              /* read-ahead of a span never reached, unconsumed chunks */
#ifdef _arch_dreamcast
    if (!rc && !lo && hi == f->size_byte && done == hi && !f->skipped && !mutex_trylock(&g_rtc_mtx)) {   /* page index */
        rf_tc_prefill(f->io->f.lba + f->base_sct, (RF_DCZ2 << 30) | (f->io->f.lba & 0x3FFFFFFFu), f->size_byte, h + 16, ns,
                      (uint32_t)f->lz);
        mutex_unlock(&g_rtc_mtx);
    }
#endif
#undef SEG_IN
#undef SEG
    free(hb_buf);
    if (f->pf_sct) pf_done(f, lo || hi < f->size_byte); /* head consumed (the ring never touches g_pf) */
    if (!rc && done != hi - lo) rc = -1;                /* segments must tile the entry */
    adxf_stats.zout_bytes += hi - lo;
    adxf_stats.inflate_us += now_us() - t0;
    return rc;
}

static void run_z(ADXF f) {                            /* worker (DC) / caller (host) */
    uint32_t off = f->jpos * ADXF_SCT_SIZE, want = f->jsct * ADXF_SCT_SIZE;
    if (!f->zcache && off == 0 && want >= f->size_byte) {
        /* common case: whole-file read straight into the caller's buffer */
        int32_t pt = f->no_ra ? -1 : f->ptid, fl = f->flid;   /* f may be closed and reused after finish() */
        if (inflate_entry(f, f->jbuf, 0, f->size_byte)) { finish(f, f->cancel ? ADXF_STAT_STOP : ADXF_STAT_ERROR); return; }
        memset(f->jbuf + f->size_byte, 0, want - f->size_byte);
        finish(f, f->cancel ? ADXF_STAT_STOP : ADXF_STAT_READEND);
        if (pt >= 0) ra_kick(pt, fl);                   /* drive idle now: next file's head during the game's gap */
        return;
    } else {
        uint32_t n = off < f->size_byte ? f->size_byte - off : 0;
        if (n > want) n = want;
        if (f->seg) {                                   /* 'DCZ2': only the segments that overlap [off, off + n) */
            if (n && inflate_segments(f, f->jbuf, off, off + n, 1)) { finish(f, f->cancel ? ADXF_STAT_STOP : ADXF_STAT_ERROR); return; }
        } else if (!f->zcache && off == 0) {            /* 'DCZ1' head: decoded up to n, no cache */
            if (n && inflate_entry(f, f->jbuf, 1, n)) { finish(f, f->cancel ? ADXF_STAT_STOP : ADXF_STAT_ERROR); return; }
        } else {                                        /* 'DCZ1' (<= 64 KiB) at an offset: decoded once */
            if (!f->zcache) {
                if (!(f->zcache = (uint8_t *)pbuf_alloc(f->size_byte)) || inflate_entry(f, f->zcache, 1, f->size_byte)) {
                    if (!f->zcache) printf("ADXF: no memory for %u-byte partial-read cache\n", (unsigned)f->size_byte);
                    pbuf_free(f->zcache); f->zcache = 0; finish(f, f->cancel ? ADXF_STAT_STOP : ADXF_STAT_ERROR); return;
                }
            }
            memcpy(f->jbuf, f->zcache + off, n);
        }
        memset(f->jbuf + n, 0, want - n);
    }
    finish(f, f->cancel ? ADXF_STAT_STOP : ADXF_STAT_READEND);
}

static void hdr_parse(ADXF f, int ok) {               /* ok: entry sector 0 is in g_pf (f->pf_sct) or HDR(f) */
    if (!ok) { f->open_err = 1; if (f->pf_sct) pf_release(f); }
    else {
        const uint8_t *h = f->pf_sct ? g_pf : HDR(f);  /* in place: the read job uses g_pf as the head */
        f->hdr_ok = !f->pf_sct;
        if (!memcmp(h, "DCZ1", 4) || !memcmp(h, "DCZ3", 4)) { f->lz = h[3] == '3'; f->zsize = rd32(h + 8); f->size_byte = rd32(h + 4); }
        else {
            if (!memcmp(h, "DCZ2", 4) || !memcmp(h, "DCZ4", 4)) { f->lz = h[3] == '4'; f->seg = 1; f->zsize = 1; f->size_byte = rd32(h + 4); }
            else if (f->pf_sct) pf_release(f);          /* stored entry: prefetch unused (DCZ2 streams from it) */
        }
    }
    if (ok && f->full && f->full != f->size_byte) {        /* a list of another disc: the file's own header counts */
        static unsigned told;
        if (told++ < 4) printf("ADXF: entry %ld: %u bytes listed, %u in the file\n", (long)f->flid, (unsigned)f->full, (unsigned)f->size_byte);
    }
    TRACE("ADXF T %u open done %p bytes %u z %u\n", (unsigned)(now_us() / 1000), (void *)f, (unsigned)f->size_byte, (unsigned)f->zsize);
}

/* ---------------- DC: raw chained transfers (reader thread) and the inflate worker ---------------- */
#ifdef _arch_dreamcast
static void raw_next(dc_disc_req *r, ADXF f) {
    uint32_t k = f->jsct - f->jdone;
    if (k > RAW_CHUNK) k = RAW_CHUNK;
    r->lba = f->io->f.lba + f->base_sct + f->jpos + f->jdone;
    r->nsct = k;
    r->buf = f->jbuf + f->jdone * ADXF_SCT_SIZE;
}
static void raw_done(dc_disc_req *r) {
    ADXF f = r->user;
    if ((r->state & 0xFF) != DC_DISC_REQ_OK) { finish(f, ADXF_STAT_ERROR); return; }
    f->jdone += r->nsct;
    f->nread_sct = f->jdone;
    if (f->cancel) finish(f, ADXF_STAT_STOP);
    else if (f->jdone < f->jsct) { raw_next(r, f); dc_disc_submit(r, f->no_ra); }
    else finish(f, ADXF_STAT_READEND);
}

static void start_raw(ADXF f) {                        /* stored data: chained DMA on the reader thread */
    memset(&f->rreq, 0, sizeof f->rreq);
    f->rreq.done = raw_done; f->rreq.user = f; f->rreq.opt = f->soft ? (uint8_t)(DC_DISC_TRY + f->soft - 1) : 0;
    raw_next(&f->rreq, f);
    /* platform reads (ADXF_DcReadSync: the AICA stream worker's ring refills) go ahead of queued game loads, as
     * dc_disc.h intends for audio streaming: behind a load burst a refill waited for every queued command (on a
     * GD-ROM about 0.1-0.3 s of seek each) and the 1.5 s sound RAM ring ran dry */
    if (dc_disc_submit(&f->rreq, f->no_ra)) finish(f, ADXF_STAT_ERROR);
}
static void wait_hdr(ADXF f) {                          /* the entry's first sector is here, or has failed */
    if (f->ra_wait) { mutex_lock(&g_am); while (f->open_pend) cond_wait(&g_acv, &g_am); mutex_unlock(&g_am); }
    else dc_disc_wait(&f->hreq);
}

static ADXF g_wq_head, g_wq_tail;
static void yield_cpu(void) { thd_pass(); }
/* Inflater yield (thd_pass every N output bytes), default off. KOS thd_pass hands the CPU to ANY other ready
 * thread, lower priorities included (thd_schedule scans the run queue before re-enqueueing the caller), so the
 * yield gave each tick to a lower-priority thread: tests/gdrom matrix, 32 files with an 8 ms/frame game loop and a
 * PRIO_MAX CPU meter: 13.5 s with the yield vs 3.2 s without (EMULATOR). It also buys no wakeup latency: an IRQ-woken
 * thread (vblank -> intc/EE thread) waits for the next tick whether the worker or the KOS idle task (arch_sleep)
 * holds the CPU, so the worker only uses time that would be idle. Kept as a test hook. */
int adxf_dc_yield_bytes = 0;
#define ADXF_IDLE_MS 3000      /* no job this long (loads have 0.3-3 s CPU gaps between files): carved buffers go back */
static void adxf_bufs_idle(void);
static void *worker(void *arg) {
    (void)arg;
    for (;;) {
        ADXF f;
        while (sem_wait_timed(&g_wsem, ADXF_IDLE_MS) < 0) adxf_bufs_idle();
        g_zctx.yield = adxf_dc_yield_bytes ? yield_cpu : 0; g_zctx.yield_bytes = (uint32_t)adxf_dc_yield_bytes;
        mutex_lock(&g_am);
        f = g_wq_head;
        if (f) { g_wq_head = f->qnext; if (!g_wq_head) g_wq_tail = 0; }
        mutex_unlock(&g_am);
        if (!f) continue;
        if (f->open_pend) wait_hdr(f);                     /* the read was asked for before the entry's header was there */
        if (f->open_err) finish(f, ADXF_STAT_ERROR);
        else if (f->cancel) finish(f, ADXF_STAT_STOP);
        else if (f->zsize) run_z(f);
        else start_raw(f);
    }
    return 0;
}
static void start_job(ADXF f) {
    f->busy = 1;
    if (!f->open_pend && (f->open_err || !f->zsize)) {
        if (f->open_err) finish(f, ADXF_STAT_ERROR); else start_raw(f);     /* (the header failed since ReadNw looked) */
        return;
    }
    if (!g_worker) {
        /* g57 stk: hw 1332 B (inflate + disc submit): 8 KiB, canary-guarded (docs/MEMORY_FIT.md 21, i23) */
        static const kthread_attr_t at = { .create_detached = true, .stack_size = 8192, .prio = PRIO_DEFAULT + 1, .label = "adxf" };
        g_worker = dc_thd_create(&at, worker, 0);
        if (!g_worker) { run_z(f); return; }
    }
    mutex_lock(&g_am);
    f->qnext = 0;
    if (g_wq_tail) g_wq_tail->qnext = f; else g_wq_head = f;
    g_wq_tail = f;
    mutex_unlock(&g_am);
    sem_signal(&g_wsem);
}
static void wait_job(ADXF f) {                         /* blocks until the handle's transfer has ended */
    uint64_t t0;
    if (!f->busy) return;
    t0 = now_us();
    if (g_worker && f->zsize) thd_set_prio(g_worker, PRIO_DEFAULT - 1);   /* the caller blocks: inflater first */
    mutex_lock(&g_am);
    while (f->busy) cond_wait(&g_acv, &g_am);
    mutex_unlock(&g_am);
    adxf_stats.blocked_us += now_us() - t0;
    TRACE("ADXF T %u wait job %p %u us\n", (unsigned)(now_us() / 1000), (void *)f, (unsigned)(now_us() - t0));
}
static void hdr_done(dc_disc_req *r) {
    ADXF f = r->user;
    hdr_parse(f, (r->state & 0xFF) == DC_DISC_REQ_OK);
    f->open_pend = 0;
}

/* ---------------- boot read-ahead ----------------
 * The game loads its files one at a time, with long CPU gaps between them (0.3-3 s at boot, emulator), and each
 * file's open -> size query -> ReadNw then waits on the drive (header read, seek, stream). When a file's read ends
 * (READEND of the inflate job, else Close) and after a partition load, the head of the file that the measured
 * access order says comes next is read into g_pf, queued behind any pending work, in one request of up to PF_SCT
 * sectors (as much as the open prefetch reads). A matching OpenAfs takes it over like its own open prefetch: no
 * open wait, and all of a small entry is in RAM when ReadNw starts. A claim while it is in flight waits for it
 * (never longer than the open's own prefetch would). Matching is by absolute LBA (read-only disc: same sectors, same data), so a reloaded
 * partition or a wrong guess only costs one background read; game-visible results (sizes, status sequence,
 * data) are those of the normal path.
 * Table: boot order measured in game runs (tests/gdrom/parse_trace.py ids: 3 4198 1 4199 1842 4723 4217 4229 12
 * 4218, emulator, lead GDI 2026-12-07); -1 = after a partition load. ADXF_DcSetReadAhead replaces it.
 * Then the title (2265 1842 / 1922 1869 / 4766 4709). Left out: conflicts (after 1842: 4723 boot / 1870 title; after 4723:
 * 4217 boot / 4766 title; the first pair wins, the boot ones are kept) and gaps over 3 s (ADXF_IDLE_MS hands g_pf back).
 * Stage loads: every stage opens the same sequence (ADXFTRACE runs of days and nights, 2026-12-22):
 *   HUD (4658 night / 4659 day), space.bin, player (4654 / 4655), stage_model, stgNNN, start timetable (4666 / 4676),
 *   stage_model_00, stage_model_01, havok_A, havok_B.
 * The stage's own files lie on the disc in that order (assets/afs_order.txt), so the one that follows is the next entry of
 * the AFS after the last stage file opened, whatever the stage: stage_next(). The fixed pairs of two stages that stood here
 * before 2026-12-22 read the wrong stage's files in every other load (MYK day: 3 x 64 KiB and two long seeks each). */
static const int32_t g_ra_def[] = { -1, 3,  3, 4198,  4198, 1,  1, 4199,  4199, 1842,  1842, 4723,  4723, 4217,
                                    4217, 4229,  4229, 12,  12, 4218,  4218, 4781,  4781, 4712,
                                    2265, 1842,  1922, 1869,  4766, 4709 };
#define RA_IN(id, lo, hi) ((id) >= (lo) && (id) <= (hi))
static int32_t g_ra_stage = -1;        /* last file of the stage's own opened */
static int g_ra_left, g_ra_night;      /* files of the stage's own the running stage load still opens (7 of them); 0 = no stage load */
static const int32_t *g_ra_tab = g_ra_def;
static int g_ra_npairs = (int)(sizeof g_ra_def / sizeof g_ra_def[0] / 2);
#ifndef ADXF_DC_RA_DEFAULT
#define ADXF_DC_RA_DEFAULT 1
#endif
int adxf_dc_readahead = ADXF_DC_RA_DEFAULT;
static uint32_t g_ra_lba, g_ra_n;      /* g_pf holds / is receiving sectors [g_ra_lba, +g_ra_n) (g_ra_n 0: nothing) */
static int g_ra_busy;                  /* read-ahead in flight */
static ADXF g_ra_waiter;               /* handle that claimed the read while it was in flight */
static void ra_done(dc_disc_req *r) {  /* reader thread */
    int ok = (r->state & 0xFF) == DC_DISC_REQ_OK;
    ADXF f;
    mutex_lock(&g_am);
    g_ra_busy = 0;
    if (!ok) g_ra_n = 0;               /* unclaimed: nothing valid */
    f = g_ra_waiter; g_ra_waiter = 0;
    mutex_unlock(&g_am);
    TRACE("ADXF T %u ra done lba %u x%u %s%s\n", (unsigned)(now_us() / 1000), (unsigned)r->lba,
          (unsigned)r->nsct, ok ? "ok" : "ERR", f ? " (claimed)" : "");
    if (!f) return;
    if (!ok && !f->soft) ok = !dc_disc_read_lba(r->lba, r->nsct, r->buf);   /* it is the open's own read now: again, no longer optional */
    hdr_parse(f, ok);                  /* f owns g_pf: nothing else touches it or g_ra_req until f releases */
    mutex_lock(&g_am);
    f->open_pend = 0;
    cond_broadcast(&g_acv);
    mutex_unlock(&g_am);
}
static int ra_own(int32_t id) { return RA_IN(id, 2904, 3678) || RA_IN(id, 4683, 4708); }   /* a stage's own; the latter: its stgNNN.one */
static void ra_note(int32_t id) {                       /* game thread: entry id is being opened */
    if (id == 4658 || id == 4659) { g_ra_left = 7; g_ra_stage = -1; g_ra_night = id == 4658; }
    else if (g_ra_left && ra_own(id)) { g_ra_stage = id; g_ra_left--; }
}
static int32_t stage_next(const PART *pt, int32_t after) {      /* the entry a stage load opens after `after`; -1 = none / not known */
    const int32_t last = *(volatile int32_t *)&g_ra_stage;    /* read once: the worker comes here while ra_note() may set it to -1 */
    uint32_t at, best = ~0u;
    int32_t id = -1;
    if (!g_ra_left || g_ra_left > 5 + !ra_own(after) || last < 0) return -1;     /* space.bin: the player comes 4 s later */
    if (!ra_own(after) && !RA_IN(after, 4654, 4655) && !RA_IN(after, 4666, 4682)) return -1;
    if (after == last && RA_IN(after, 4683, 4708)) return g_ra_night ? 4666 : 4676;
    at = ENT_SCT(pt, last);
    for (uint32_t i = 0; i < pt->nfiles; i++)
        if (ENT_SCT(pt, i) > at && ENT_SCT(pt, i) < best && ENT_BYTES(pt, i) >= 16) { best = ENT_SCT(pt, i); id = (int32_t)i; }
    return id;
}
static void ra_kick(int32_t ptid, int32_t after) {      /* game thread or worker: read end / Close / partition load */
    PART *pt;
    int32_t id = -1;
    uint32_t lba, n;
    int i;
    if (!adxf_dc_readahead || ptid < 0 || ptid >= ADXF_PART_MAX) return;
    pt = &g_part[ptid];
    if (pt->stat != ADXF_STAT_READEND) return;
    for (i = 0; i < g_ra_npairs; i++) if (g_ra_tab[2 * i] == after) { id = g_ra_tab[2 * i + 1]; break; }
    if (id < 0) id = stage_next(pt, after);
    if (id < 0 || (uint32_t)id >= pt->nfiles || ENT_BYTES(pt, id) < 16) return;
    n = (ENT_BYTES(pt, id) + ADXF_SCT_SIZE - 1) / ADXF_SCT_SIZE;
    if (n > PF_SCT) n = PF_SCT;
    lba = pt->io.f.lba + ENT_SCT(pt, id);
    mutex_lock(&g_am);
    if (g_pf_owner || g_ra_busy || (g_ra_n && g_ra_lba == lba) || !pf_get()) { mutex_unlock(&g_am); return; }
    g_ra_busy = 1; g_ra_lba = lba; g_ra_n = n;
    mutex_unlock(&g_am);
    adxf_stats.ra_issued++;
    TRACE("ADXF T %u ra issue %ld lba %u x%u\n", (unsigned)(now_us() / 1000), (long)id, (unsigned)lba, (unsigned)n);
    memset(&g_ra_req, 0, sizeof g_ra_req);
    g_ra_req.lba = lba; g_ra_req.nsct = n; g_ra_req.buf = g_pf; g_ra_req.done = ra_done; g_ra_req.opt = 1;
    if (dc_disc_submit(&g_ra_req, 0)) { g_ra_req.state = DC_DISC_REQ_ERR; ra_done(&g_ra_req); }
}
/* Worker, no job for ADXF_IDLE_MS: the ring (no DMA left after slot_drain) and g_pf (no owner, no read-ahead in flight;
 * unclaimed read-ahead data is dropped) go back to the ANON pool; the next job or open carves them again. */
static void adxf_bufs_idle(void) {
    int back = 0;
    if (g_rf[0] || g_rf[1]) {
        slot_drain((ZSRC *)0);
        for (unsigned k = 0; k < NZSLOT; k++) { pbuf_free(g_rf[k]); g_rf[k] = 0; }
        back = 1;
    }
    mutex_lock(&g_am);
    if (g_pf && !g_pf_owner && !g_ra_busy) { pbuf_free(g_pf); g_pf = 0; g_ra_n = 0; back |= 2; }
    mutex_unlock(&g_am);
    if (back && (g_bufs.idle++ & 15) == 0)
        printf("ADXF: idle %d ms: %s%s%s back to the pool (carved: ring %lu, prefetch %lu; hand-backs %lu)\n", ADXF_IDLE_MS,
               back & 1 ? "read ring 128 KiB" : "", back == 3 ? " + " : "", back & 2 ? "prefetch 64 KiB" : "",
               (unsigned long)g_bufs.ring, (unsigned long)g_bufs.pf, (unsigned long)g_bufs.idle);
}
/* OpenAfs, under g_am: 0 no read-ahead data for this entry, 1 claimed in flight (ra_done completes the open),
 * 2 claimed complete (caller parses the header). */
static int ra_claim(ADXF f, uint32_t lba, uint32_t n) {
    if (!g_ra_n || g_ra_lba != lba || g_pf_owner) return 0;
    g_pf_owner = f; f->pf_sct = g_ra_n < n ? g_ra_n : n; g_ra_n = 0;
    adxf_stats.ra_hits++;
    if (!g_ra_busy) return 2;
    g_ra_waiter = f; f->ra_wait = 1;
    return 1;
}
static void wait_open(ADXF f) {
    uint64_t t0;
    if (!f->open_pend) return;
    t0 = now_us();
    wait_hdr(f);
    adxf_stats.blocked_us += now_us() - t0;
    TRACE("ADXF T %u wait open %p %u us\n", (unsigned)(now_us() / 1000), (void *)f, (unsigned)(now_us() - t0));
    adxf_stats.open_waits++;
}
#else
static void start_job(ADXF f) { f->busy = 1; if (f->zsize) run_z(f); else {
    if (io_read_sct(f->io, f->base_sct + f->jpos, f->jsct, f->jbuf)) { finish(f, ADXF_STAT_ERROR); return; }
    f->jdone = f->jsct; finish(f, ADXF_STAT_READEND); } }
static void wait_job(ADXF f) { (void)f; }
static void wait_open(ADXF f) { (void)f; }
static const int32_t *g_ra_tab;
static int g_ra_npairs;
int adxf_dc_readahead = 1;
static void ra_kick(int32_t ptid, int32_t after) { (void)ptid; (void)after; }   /* host reads are synchronous */
#endif
void ADXF_DcSetReadAhead(const int32_t *pairs, int npairs) { g_ra_tab = pairs; g_ra_npairs = pairs ? npairs : 0; }

/* ---------------- partitions ---------------- */
static int32_t load_partition(unsigned char *hdr, int32_t ptid, const char *fname, void *dir, void *ptinfo) {
    PART *pt;
    uint32_t i, tsct;
    (void)dir; (void)ptinfo;
    if (ptid < 0 || ptid >= ADXF_PART_MAX || !fname) return -1;
    pt = &g_part[ptid];
    if (pt->io.open) io_close(&pt->io);
    free(pt->ent);
    memset(pt, 0, sizeof *pt);
    pt->used = 1;
    pt->stat = ADXF_STAT_ERROR;
    if (open_path(&pt->io, fname)) return -1;
    if (io_read_sct(&pt->io, 0, 1, hdr) || memcmp(hdr, "AFS", 4) != 0) return -1;  /* "Illigal format(not AFS)" */
    pt->nfiles = rd32(hdr + 4);
    if (pt->nfiles == 0 || pt->nfiles > 8191) return -1;                         /* "Illigal number of file" */
    if (!(pt->ent = malloc(pt->nfiles * 8u))) { printf("ADXF: no memory for %u-entry table\n", (unsigned)pt->nfiles); return -1; }
    tsct = (8 + pt->nfiles * 8 + 2047) / 2048;
    if (tsct > 1 && io_read_sct(&pt->io, 1, tsct - 1, hdr + 2048)) return -1;
    for (i = 0; i < pt->nfiles; i++) {
        const uint32_t sct = rd32(hdr + 8 + i * 8) / ADXF_SCT_SIZE, n = rd32(hdr + 12 + i * 8);
        if (sct >> 20 || n >> 24) { printf("ADXF: entry %u: sector %u, %u bytes do not fit the table\n", (unsigned)i, (unsigned)sct, (unsigned)n); return -1; }
        pt->ent[i][0] = sct; pt->ent[i][1] = n;
    }
    /* size list (build_dc_afs.py), from the next sector on: 'USZ1', entry count, inflated bytes / 32 of each (0 = not known).
     * An archive without it (tests): every size comes from the entry's header, after a wait */
    {
        const uint32_t at = (8 + (pt->nfiles + 1) * 8 + ADXF_SCT_SIZE - 1) / ADXF_SCT_SIZE, n = (8 + pt->nfiles * 4 + ADXF_SCT_SIZE - 1) / ADXF_SCT_SIZE;
        uint32_t known = 0;
        if (io_size(&pt->io) / ADXF_SCT_SIZE >= at + n && !io_read_sct(&pt->io, at, n, hdr) && !memcmp(hdr, "USZ1", 4) && rd32(hdr + 4) == pt->nfiles)
            for (i = 0; i < pt->nfiles; i++) {
                const uint32_t u = rd32(hdr + 8 + i * 4);
                if (u >> 20) continue;
                pt->ent[i][0] |= u << 20; pt->ent[i][1] |= u >> 12 << 24; known += u != 0;
            }
        printf("ADXF: %u of %u inflated sizes resident\n", (unsigned)known, (unsigned)pt->nfiles);
    }
    pt->stat = ADXF_STAT_READEND;
    return 0;
}

/* The partition table is loaded synchronously (once, at boot; the game busy-waits on GetPtStat right after). */
int32_t ADXF_LoadPartitionNw(int32_t ptid, const char *fname, void *dir, void *ptinfo) {
    sync_init();
    /* header + table for up to 8191 entries, read in sector units; temporary (66 KiB is not kept resident) */
    unsigned char *hdr = TABLE_ALLOC(2048 * 33);
    int32_t r = hdr ? load_partition(hdr, ptid, fname, dir, ptinfo) : -1;
    if (!hdr) printf("ADXF: no memory for partition table\n");
    printf("ADXF: LoadPartition %ld '%s' -> %ld (%u files)\n", (long)ptid, fname ? fname : "(null)", (long)r,
           r == 0 ? (unsigned)g_part[ptid].nfiles : 0u);
    free(hdr);
    if (r == 0) ra_kick(ptid, -1);
    return r;
}

int32_t ADXF_GetPtStat(int32_t ptid) {
    if (ptid < 0 || ptid >= ADXF_PART_MAX || !g_part[ptid].used) return ADXF_STAT_ERROR;
    return g_part[ptid].stat;
}

int32_t ADXF_GetPtNumFiles(int32_t ptid) {
    if (ptid < 0 || ptid >= ADXF_PART_MAX || g_part[ptid].stat != ADXF_STAT_READEND) return -1;
    return (int32_t)g_part[ptid].nfiles;
}

/* ---------------- handles ---------------- */
static ADXF alloc_handle(void) {
    static int peak;   /* lowest free slot first: the highest slot used = most handles open at once (= header buffers) */
    int i;
    for (i = 0; i < ADXF_FILE_MAX; i++)
        if (!g_file[i].used) {
            uint8_t *hdr = g_file[i].hdr;
            memset(&g_file[i], 0, sizeof g_file[i]); g_file[i].used = 1; g_file[i].stat = ADXF_STAT_STOP; g_file[i].hdr = hdr;
            if (i + 1 > peak) { peak = i + 1; printf("ADXF: handle peak %d of %d\n", peak, ADXF_FILE_MAX); }
            return &g_file[i];
        }
    { static unsigned full; if (full++ < 4) printf("ADXF: all %d handles open\n", ADXF_FILE_MAX); }
    return 0;                                                                  /* "not enough ADXF handle" */
}

ADXF ADXF_Open(const char *fname, void *atr) {
    ADXF f;
    IOH h;
    (void)atr;
    sync_init();
    if (!fname || open_path(&h, fname)) return 0;
    if (!(f = alloc_handle())) { io_close(&h); return 0; }
    f->own = h; f->io = &f->own; f->own_io = 1; f->base_sct = 0; f->size_byte = io_size(&f->own); f->ptid = f->flid = -1;
    adxf_stats.opens++;
    TRACE("ADXF T %u open '%s' %p bytes %u\n", (unsigned)(now_us() / 1000), fname, (void *)f, (unsigned)f->size_byte);
    return f;
}

static ADXF open_afs(int32_t ptid, int32_t flid, int soft) {
    PART *pt;
    ADXF f;
    if (ptid < 0 || ptid >= ADXF_PART_MAX) return 0;
    pt = &g_part[ptid];
    if (pt->stat != ADXF_STAT_READEND || flid < 0 || (uint32_t)flid >= pt->nfiles) {
        static int told;
        if (told++ < 4) printf("ADXF: OpenAfs(%ld, %ld) failed: partition stat %ld, %u files\n", (long)ptid, (long)flid,
                               (long)pt->stat, (unsigned)pt->nfiles);
        return 0;
    }
    if (!(f = alloc_handle())) { printf("ADXF: OpenAfs(%ld, %ld): no free handle\n", (long)ptid, (long)flid); return 0; }
    f->io = &pt->io; f->own_io = 0; f->ptid = ptid; f->flid = flid; f->soft = soft;
    f->base_sct = ENT_SCT(pt, flid); f->size_byte = ENT_BYTES(pt, flid); f->full = f->size_byte >= 16 ? ENT_FULL(pt, flid) : 0;
    adxf_stats.opens++;
    TRACE("ADXF T %u openafs %ld %p sct %u bytes %u\n", (unsigned)(now_us() / 1000), (long)flid, (void *)f,
          (unsigned)f->base_sct, (unsigned)f->size_byte);
    if (f->size_byte >= 16 && !f->hdr && !(f->hdr = (uint8_t *)TABLE_ALLOC(ADXF_SCT_SIZE))) {
        printf("ADXF: OpenAfs(%ld, %ld): no memory for the header sector\n", (long)ptid, (long)flid);
        f->used = 0; return 0;
    }
    if (f->size_byte >= 16) {   /* compressed entry? present the inflated size to the game (header read below) */
#ifdef _arch_dreamcast
        uint32_t n = (f->size_byte + ADXF_SCT_SIZE - 1) / ADXF_SCT_SIZE;
        int ra;
        f->open_pend = 1;
        f->hreq.lba = f->io->f.lba + f->base_sct; f->hreq.nsct = 1; f->hreq.buf = HDR(f);
        ra_note(flid);
        mutex_lock(&g_am);
        if (!(ra = ra_claim(f, f->hreq.lba, n)) && adxf_dc_prefetch && g_pf && !g_pf_owner && !g_ra_busy
            && n > 1) {                                 /* g_pf exists only while a load runs (ring_get, ra_kick) */
            g_ra_n = 0;                                 /* unclaimed read-ahead (other entry) is overwritten */
            g_pf_owner = f; f->pf_sct = n < PF_SCT ? n : PF_SCT; f->hreq.nsct = f->pf_sct; f->hreq.buf = g_pf;
        }
        mutex_unlock(&g_am);
        if (ra) TRACE("ADXF T %u ra hit %p%s\n", (unsigned)(now_us() / 1000), (void *)f, ra == 1 ? " (in flight)" : "");
        if (ra == 2) { hdr_parse(f, 1); f->open_pend = 0; }
        else if (!ra) {
            f->hreq.done = hdr_done; f->hreq.user = f; f->hreq.opt = (uint8_t)f->soft;
            if (dc_disc_submit(&f->hreq, 1)) { f->open_pend = 0; f->open_err = 1; }
        }
#else
        /* host: the DC open as during a load (g_pf carved and free): the first PF_SCT sectors into g_pf */
        uint32_t n = (f->size_byte + ADXF_SCT_SIZE - 1) / ADXF_SCT_SIZE;
        if (adxf_dc_prefetch && !g_pf_owner && n > 1) {
            g_pf_owner = f; f->pf_sct = n < PF_SCT ? n : PF_SCT;
            hdr_parse(f, !io_read_sct(f->io, f->base_sct, f->pf_sct, g_pf));
        } else hdr_parse(f, !io_read_sct(f->io, f->base_sct, 1, HDR(f)));
#endif
    }
    return f;
}

ADXF ADXF_OpenAfs(int32_t ptid, int32_t flid) { return open_afs(ptid, flid, 0); }
/* Music: a header sector that cannot be read is no reason to stop; ADXF_DcReadTry reads it again. */
ADXF ADXF_DcOpenAfsSoft(int32_t ptid, int32_t flid) { return open_afs(ptid, flid, 1); }

int32_t ADXF_Stop(ADXF f) {
    if (!f) return -3;
    if (f->stat == ADXF_STAT_STOP) return (int32_t)f->pos_sct;
    if (f->busy) { f->cancel = 1; wait_job(f); f->cancel = 0; }
    f->stat = ADXF_STAT_STOP;
    return (int32_t)f->pos_sct;
}

void ADXF_Close(ADXF f) {
    if (!f || !f->used) return;
    TRACE("ADXF T %u close %p%s%s\n", (unsigned)(now_us() / 1000), (void *)f, f->open_pend ? " open-pending" : "", f->busy ? " busy" : "");
#if defined(DC_ADXF_TRACE) && defined(_arch_dreamcast)
    dc_disc_stats_print("trace");
#endif
    wait_open(f);
    if (f->busy) { f->cancel = 1; wait_job(f); }
    if (f->pf_sct) pf_release(f);
    pbuf_free(f->zcache); f->zcache = 0;
    sc_free(f);
    if (f->own_io) io_close(&f->own);
    f->used = 0;
    if (f->ptid >= 0 && !f->no_ra) ra_kick(f->ptid, f->flid);
}

/* 0x6A16B8 (name unknown, CRI 2005 API): open finished. An AFS entry open needs no disc access in CRI (the
 * partition table is resident), so this is 1 at once; the DCZ1 header read issued by OpenAfs completes behind it
 * and the size queries / ReadNw / Close wait for it (synchronous results, as in CRI). The game's loader
 * (func_000D4810) polls this in a loop at boot and closes + reopens the file after 151 polls in total (global
 * counter at gp-0x52F8): returning 0 until the header DMA (>= 1 vblank) had landed made it reopen forever.
 * NULL returns 0 like the original; a failed header read reports 0 once known. */
int32_t ADXF_DcIsOpenDone(ADXF f) { return f && f->used && !f->open_err ? 1 : 0; }
static uint32_t fsize(ADXF f) {                         /* the listed size while the header is on its way: what the header will say */
    if (f->open_pend && f->full) return f->full;
    wait_open(f);
    return f->size_byte;
}
int32_t ADXF_GetFsizeSct(ADXF f)  { return f ? (int32_t)((fsize(f) + ADXF_SCT_SIZE - 1) / ADXF_SCT_SIZE) : -1; }
int32_t ADXF_GetFsizeByte(ADXF f) { return f ? (int32_t)fsize(f) : -1; }
int32_t ADXF_Tell(ADXF f)         { return f ? (int32_t)f->pos_sct : -1; }
int32_t ADXF_GetNumReadSct(ADXF f){ return f ? (int32_t)f->nread_sct : -3; }

int32_t ADXF_GetStat(ADXF f) {
    int s;
    if (!f) return -3;
    s = f->stat;
#ifdef _arch_dreamcast
    if (s == ADXF_STAT_READING) {   /* busy-wait detection: hand the CPU to the inflater / reader thread */
        uint64_t t = now_us();
        if (t - f->last_poll < BUSY_MS * 1000u) {
            if (f->zsize && g_worker) thd_set_prio(g_worker, PRIO_DEFAULT - 1);
            thd_pass();             /* also runs the scheduler, which checks the reader's KOS cdrom poll */
            adxf_stats.boosts++;
        }
        f->last_poll = t;
    }
#endif
    return s;
}

int32_t ADXF_Seek(ADXF f, int32_t pos, int32_t type) {
    int32_t base, n;
    if (!f) return -1;
    if (type < 0 || type > 2) return -1;                                       /* "'type' is illigal" */
    n = ADXF_GetFsizeSct(f);
    base = type == ADXF_SEEK_CUR ? (int32_t)f->pos_sct : type == ADXF_SEEK_END ? n : 0;
    pos += base;
    if (pos < 0) pos = 0;
    if (pos > n) pos = n;
    f->pos_sct = (uint32_t)pos;
    return pos;
}

/* Starts reading up to nsct sectors from the current position into buf (whole sectors, as the CRI library
 * does; bytes past EOF are whatever the disc holds there: zero padding in AFS, zero-filled for DCZ1/host). */
int32_t ADXF_ReadNw(ADXF f, int32_t nsct, void *buf) {
    int32_t avail;
    if (!f || !buf || nsct < 0 || nsct > 0xFFFFF) return -3;                  /* "'nsct' is negative" etc. */
    if (f->stat == ADXF_STAT_READING) return 0;
    if (!f->full || f->no_ra) wait_open(f);            /* else the job waits, not the game: in the original an open asks the disc for nothing */
    if (!f->open_pend && f->open_err) { f->stat = ADXF_STAT_ERROR; return -1; }
    avail = ADXF_GetFsizeSct(f) - (int32_t)f->pos_sct;
    if (nsct > avail) nsct = avail;
    f->nread_sct = 0;
    if (nsct <= 0) { f->stat = ADXF_STAT_READEND; return 0; }
    f->jbuf = (uint8_t *)buf; f->jsct = (uint32_t)nsct; f->jdone = 0; f->jpos = f->pos_sct; f->cancel = 0;
    f->t_start = now_us(); f->last_poll = 0;
    adxf_stats.reads++;
    adxf_stats.read_sct += (uint32_t)nsct;
#ifdef DC_ADXF_TRACE
    if (!(adxf_stats.reads & 31)) ADXF_DcStatsPrint("trace");
#endif
    TRACE("ADXF T %u read %p pos %u sct %u buf %p%s\n", (unsigned)(f->t_start / 1000), (void *)f, (unsigned)f->pos_sct,
          (unsigned)nsct, buf, f->zsize ? " z" : "");
    f->stat = ADXF_STAT_READING;
    f->skipped = 0;
#ifdef _arch_dreamcast
    dc_vm_note_write((uint32_t)(uintptr_t)buf, (uint32_t)nsct * ADXF_SCT_SIZE);   /* old file pages there: not file-backed */
#endif
    start_job(f);
    return nsct;
}

int32_t ADXF_DcReadSync(ADXF f, int32_t nsct, void *buf) {
    int32_t r;
    if (f) f->no_ra = 1;              /* platform self-tests/tools: not part of the game's access order */
    r = ADXF_ReadNw(f, nsct, buf);
    if (r > 0) wait_job(f);
    return r > 0 && f->stat == ADXF_STAT_READEND ? r : (r > 0 ? -1 : r);
}

/* The same for music, one try, the k-th of this piece: < 0 = failed, the caller pauses and repeats or goes on without. */
int32_t ADXF_DcReadTry(ADXF f, int32_t nsct, void *buf, int k) {
    if (!f) return -3;
    f->soft = 1 + k;
#ifdef _arch_dreamcast
    wait_open(f);
    if (f->open_err && HDR(f)) {
        dc_disc_req r;
        memset(&r, 0, sizeof r);
        r.lba = f->io->f.lba + f->base_sct; r.nsct = 1; r.buf = HDR(f); r.opt = (uint8_t)(DC_DISC_TRY + k);
        if (dc_disc_submit(&r, 1) || dc_disc_wait(&r)) return -1;
        f->open_err = 0;
        hdr_parse(f, 1);
    }
#endif
    return ADXF_DcReadSync(f, nsct, buf);
}

void ADXF_DcStatsPrint(const char *tag) {
    ADXF_DcStats *s = &adxf_stats;
    printf("ADXF %s: opens %u reads %u (%u sct) jobs %u errors %u | job total %u ms max %u ms | inflate %u ms (disc wait %u) %u -> %u KiB"
           " | caller blocked %u ms (open waits %u) boosts %u prefetch hits %u read-ahead %u/%u | skip %u KiB\n", tag ? tag : "", (unsigned)s->opens, (unsigned)s->reads,
           (unsigned)s->read_sct, (unsigned)s->jobs, (unsigned)s->errors, (unsigned)(s->job_us / 1000),
           (unsigned)(s->job_max_us / 1000), (unsigned)(s->inflate_us / 1000), (unsigned)(s->zwait_us / 1000), (unsigned)(s->zin_bytes >> 10),
           (unsigned)(s->zout_bytes >> 10), (unsigned)(s->blocked_us / 1000), (unsigned)s->open_waits, (unsigned)s->boosts, (unsigned)s->pf_hits,
           (unsigned)s->ra_hits, (unsigned)s->ra_issued, (unsigned)(g_skip_bytes >> 10));
}
