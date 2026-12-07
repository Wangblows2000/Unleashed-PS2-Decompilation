/* See cri_adxf_dc.h. Portable C over stdio so the same file runs on the
 * host (tests/test_adxf.c against the real ONEPS2.AFS) and on KOS (/cd).
 * Behavioural difference vs CRI: ReadNw completes synchronously, so
 * GetStat returns READEND on the first poll (game polls in a loop, so
 * the observable result is the same; load timing is shorter). */
#include "cri_adxf_dc.h"
#include "dc_inflate.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ---- I/O backend: KOS raw GD-ROM sectors, or host stdio ---- */
#ifdef _arch_dreamcast
#include "dc_disc.h"
typedef struct { int open; dc_disc_file f; } IOH;
static int io_open(IOH *h, const char *path) { h->open = dc_disc_open(path, &h->f) == 0; return h->open ? 0 : -1; }
static uint32_t io_size(IOH *h) { return h->f.size; }
static void io_close(IOH *h) { h->open = 0; }
static int io_read_sct(IOH *h, uint32_t sct, uint32_t n, void *buf) { return dc_disc_read(&h->f, sct, n, buf); }
#else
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
#endif

typedef struct {
    int      used, stat;
    IOH      io;
    uint32_t nfiles;
    uint32_t *base_sct;        /* start sector of each entry (nfiles, KOS heap: sized by the real table) */
    uint32_t *size_byte;       /* exact byte size of each entry */
} PART;

struct ADXF_OBJ {
    int      used, stat, own_io;
    uint32_t zsize;            /* compressed entry ('DCZ1'): stream bytes; 0 = stored */
    uint8_t *zcache;           /* inflated copy, only for partial/non-zero-offset reads */
    IOH      own;
    IOH     *io;
    uint32_t base_sct, size_byte, pos_sct, nread_sct;
};

static PART  g_part[ADXF_PART_MAX];
static struct ADXF_OBJ g_file[ADXF_FILE_MAX];
static char  g_root[128];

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

static int32_t load_partition(unsigned char *hdr, int32_t ptid, const char *fname, void *dir, void *ptinfo) {
    PART *pt;
    uint32_t i, tsct;
    (void)dir; (void)ptinfo;
    if (ptid < 0 || ptid >= ADXF_PART_MAX || !fname) return -1;
    pt = &g_part[ptid];
    if (pt->io.open) io_close(&pt->io);
    free(pt->base_sct);
    memset(pt, 0, sizeof *pt);
    pt->used = 1;
    pt->stat = ADXF_STAT_ERROR;
    if (open_path(&pt->io, fname)) return -1;
    if (io_read_sct(&pt->io, 0, 1, hdr) || memcmp(hdr, "AFS", 4) != 0) return -1;  /* "Illigal format(not AFS)" */
    pt->nfiles = rd32(hdr + 4);
    if (pt->nfiles == 0 || pt->nfiles > 8191) return -1;                         /* "Illigal number of file" */
    if (!(pt->base_sct = malloc(pt->nfiles * 8u))) { printf("ADXF: no memory for %u-entry table\n", (unsigned)pt->nfiles); return -1; }
    pt->size_byte = pt->base_sct + pt->nfiles;
    tsct = (8 + pt->nfiles * 8 + 2047) / 2048;
    if (tsct > 1 && io_read_sct(&pt->io, 1, tsct - 1, hdr + 2048)) return -1;
    for (i = 0; i < pt->nfiles; i++) {
        pt->base_sct[i]  = rd32(hdr + 8 + i * 8) / ADXF_SCT_SIZE;
        pt->size_byte[i] = rd32(hdr + 12 + i * 8);
    }
    pt->stat = ADXF_STAT_READEND;
    return 0;
}

int32_t ADXF_LoadPartitionNw(int32_t ptid, const char *fname, void *dir, void *ptinfo) {
    /* header + table for up to 8191 entries, read in sector units; temporary (66 KiB is not kept resident) */
    unsigned char *hdr = malloc(2048 * 33);
    int32_t r = hdr ? load_partition(hdr, ptid, fname, dir, ptinfo) : -1;
    if (!hdr) printf("ADXF: no memory for partition table\n");
    printf("ADXF: LoadPartition %ld '%s' -> %ld (%u files)\n", (long)ptid, fname ? fname : "(null)", (long)r,
           r == 0 ? (unsigned)g_part[ptid].nfiles : 0u);
    free(hdr);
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

static ADXF alloc_handle(void) {
    int i;
    for (i = 0; i < ADXF_FILE_MAX; i++)
        if (!g_file[i].used) { memset(&g_file[i], 0, sizeof g_file[i]); g_file[i].used = 1; g_file[i].stat = ADXF_STAT_STOP; return &g_file[i]; }
    return 0;                                                                  /* "not enough ADXF handle" */
}

ADXF ADXF_Open(const char *fname, void *atr) {
    ADXF f;
    IOH h;
    (void)atr;
    if (!fname || open_path(&h, fname)) return 0;
    if (!(f = alloc_handle())) { io_close(&h); return 0; }
    f->own = h; f->io = &f->own; f->own_io = 1; f->base_sct = 0; f->size_byte = io_size(&f->own);
    return f;
}

ADXF ADXF_OpenAfs(int32_t ptid, int32_t flid) {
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
    f->io = &pt->io; f->own_io = 0;
    f->base_sct = pt->base_sct[flid]; f->size_byte = pt->size_byte[flid];
    if (f->size_byte >= 16) {   /* compressed entry? present the inflated size to the game */
        static uint8_t s0[2048] __attribute__((aligned(32)));
        if (io_read_sct(f->io, f->base_sct, 1, s0) == 0 && !memcmp(s0, "DCZ1", 4)) {
            f->zsize = rd32(s0 + 8);
            f->size_byte = rd32(s0 + 4);
        }
    }
    return f;
}

void ADXF_Close(ADXF f) {
    if (!f || !f->used) return;
    free(f->zcache);
    if (f->own_io) io_close(&f->own);
    f->used = 0;
}

/* 0x6A16B8 (name unknown, CRI 2005 API): 1 once an asynchronous open has finished. Native opens complete inside
 * ADXF_Open/ADXF_OpenAfs, so a valid handle is always done; NULL returns 0 like the original. */
int32_t ADXF_DcIsOpenDone(ADXF f) { return f && f->used ? 1 : 0; }
int32_t ADXF_GetFsizeSct(ADXF f)  { return f ? (int32_t)((f->size_byte + ADXF_SCT_SIZE - 1) / ADXF_SCT_SIZE) : -1; }
int32_t ADXF_GetFsizeByte(ADXF f) { return f ? (int32_t)f->size_byte : -1; }
int32_t ADXF_Tell(ADXF f)         { return f ? (int32_t)f->pos_sct : -1; }
int32_t ADXF_GetStat(ADXF f)      { return f ? f->stat : ADXF_STAT_ERROR; }
int32_t ADXF_GetNumReadSct(ADXF f){ return f ? (int32_t)f->nread_sct : -1; }
int32_t ADXF_Stop(ADXF f)         { if (!f) return -1; if (f->stat == ADXF_STAT_READING) f->stat = ADXF_STAT_STOP; return 0; }

int32_t ADXF_Seek(ADXF f, int32_t pos, int32_t type) {
    int32_t base, n;
    if (!f) return -1;
    n = ADXF_GetFsizeSct(f);
    base = type == ADXF_SEEK_CUR ? (int32_t)f->pos_sct : type == ADXF_SEEK_END ? n : 0;
    if (type < 0 || type > 2) return -1;                                       /* "'type' is illigal" */
    pos += base;
    if (pos < 0) pos = 0;
    if (pos > n) pos = n;
    f->pos_sct = (uint32_t)pos;
    return pos;
}

/* Inflate a DCZ1 entry into dst (capacity >= size_byte). */
static int inflate_entry(ADXF f, uint8_t *dst) {
    uint32_t total = 16 + f->zsize, nsct = (total + ADXF_SCT_SIZE - 1) / ADXF_SCT_SIZE;
    uint8_t *z = (uint8_t *)malloc((size_t)nsct * ADXF_SCT_SIZE);
    long r;
    if (!z) return -1;
    if (io_read_sct(f->io, f->base_sct, nsct, z)) { free(z); return -1; }
    r = dc_inflate(dst, f->size_byte, z + 16, f->zsize);
    free(z);
    return r == (long)f->size_byte ? 0 : -1;
}

/* Reads up to nsct sectors from the current position into buf (whole
 * sectors, as the CRI library does; bytes past EOF are whatever the disc
 * holds there: zero padding in AFS, zero-filled on host). */
int32_t ADXF_ReadNw(ADXF f, int32_t nsct, void *buf) {
    int32_t avail;
    if (!f || !buf || nsct < 0) return -1;                                     /* "'nsct' is negative" */
    avail = ADXF_GetFsizeSct(f) - (int32_t)f->pos_sct;
    if (nsct > avail) nsct = avail;
    f->nread_sct = 0;
    if (nsct <= 0) { f->stat = ADXF_STAT_READEND; return 0; }
    f->stat = ADXF_STAT_READING;
    if (f->zsize) {
        uint32_t off = f->pos_sct * ADXF_SCT_SIZE, want = (uint32_t)nsct * ADXF_SCT_SIZE;
        if (!f->zcache && off == 0 && want >= f->size_byte) {
            /* common case: whole-file read straight into the caller's buffer */
            if (inflate_entry(f, (uint8_t *)buf)) { f->stat = ADXF_STAT_ERROR; return -1; }
            memset((uint8_t *)buf + f->size_byte, 0, want - f->size_byte);
        } else {
            uint32_t n;
            if (!f->zcache) {
                if (!(f->zcache = (uint8_t *)malloc(f->size_byte)) || inflate_entry(f, f->zcache)) {
                    free(f->zcache); f->zcache = 0; f->stat = ADXF_STAT_ERROR; return -1;
                }
            }
            n = off < f->size_byte ? f->size_byte - off : 0;
            if (n > want) n = want;
            memcpy(buf, f->zcache + off, n);
            memset((uint8_t *)buf + n, 0, want - n);
        }
    } else if (io_read_sct(f->io, f->base_sct + f->pos_sct, (uint32_t)nsct, buf)) { f->stat = ADXF_STAT_ERROR; return -1; }
    f->pos_sct += (uint32_t)nsct;
    f->nread_sct = (uint32_t)nsct;
    f->stat = ADXF_STAT_READEND;
    return nsct;
}
