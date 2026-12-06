/* See cri_adxf_dc.h. Portable C over stdio so the same file runs on the
 * host (tests/test_adxf.c against the real ONEPS2.AFS) and on KOS (/cd).
 * Behavioural difference vs CRI: ReadNw completes synchronously, so
 * GetStat returns READEND on the first poll (game polls in a loop, so
 * the observable result is the same; load timing is shorter). */
#include "cri_adxf_dc.h"
#include <stdio.h>
#include <string.h>

typedef struct {
    int      used, stat;
    FILE    *fp;
    uint32_t nfiles;
    uint32_t base_sct[8192];   /* start sector of each entry */
    uint32_t size_byte[8192];  /* exact byte size of each entry */
} PART;

struct ADXF_OBJ {
    int      used, stat, own_fp;
    FILE    *fp;
    uint32_t base_sct, size_byte, pos_sct, nread_sct;
};

static PART  g_part[ADXF_PART_MAX];
static struct ADXF_OBJ g_file[ADXF_FILE_MAX];
static char  g_root[128];

void ADXF_DcSetRoot(const char *root) {
    strncpy(g_root, root ? root : "", sizeof g_root - 1);
}

static FILE *open_path(const char *fname) {
    char p[256];
    size_t i, n;
    snprintf(p, sizeof p, "%s%s%s", g_root, (g_root[0] && fname[0] != '/' && fname[0] != '\\') ? "/" : "", fname);
    for (i = 0, n = strlen(p); i < n; i++) if (p[i] == '\\') p[i] = '/';
    return fopen(p, "rb");
}

static uint32_t rd32(const unsigned char *b) {
    return b[0] | (b[1] << 8) | (b[2] << 16) | ((uint32_t)b[3] << 24);
}

int32_t ADXF_LoadPartitionNw(int32_t ptid, const char *fname, void *dir, void *ptinfo) {
    PART *pt;
    unsigned char h[8], e[8];
    uint32_t i;
    (void)dir; (void)ptinfo;
    if (ptid < 0 || ptid >= ADXF_PART_MAX || !fname) return -1;
    pt = &g_part[ptid];
    if (pt->fp) fclose(pt->fp);
    memset(pt, 0, sizeof *pt);
    pt->used = 1;
    pt->stat = ADXF_STAT_ERROR;
    if (!(pt->fp = open_path(fname))) return -1;
    if (fread(h, 1, 8, pt->fp) != 8 || memcmp(h, "AFS", 4) != 0) return -1;   /* "Illigal format(not AFS)" */
    pt->nfiles = rd32(h + 4);
    if (pt->nfiles == 0 || pt->nfiles > 8192) return -1;                     /* "Illigal number of file" */
    for (i = 0; i < pt->nfiles; i++) {
        if (fread(e, 1, 8, pt->fp) != 8) return -1;
        pt->base_sct[i]  = rd32(e) / ADXF_SCT_SIZE;
        pt->size_byte[i] = rd32(e + 4);
    }
    pt->stat = ADXF_STAT_READEND;
    return 0;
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
    FILE *fp;
    long sz;
    (void)atr;
    if (!fname || !(fp = open_path(fname))) return 0;
    if (!(f = alloc_handle())) { fclose(fp); return 0; }
    fseek(fp, 0, SEEK_END); sz = ftell(fp);
    f->fp = fp; f->own_fp = 1; f->base_sct = 0; f->size_byte = (uint32_t)sz;
    return f;
}

ADXF ADXF_OpenAfs(int32_t ptid, int32_t flid) {
    PART *pt;
    ADXF f;
    if (ptid < 0 || ptid >= ADXF_PART_MAX) return 0;
    pt = &g_part[ptid];
    if (pt->stat != ADXF_STAT_READEND || flid < 0 || (uint32_t)flid >= pt->nfiles) return 0;
    if (!(f = alloc_handle())) return 0;
    f->fp = pt->fp; f->own_fp = 0;
    f->base_sct = pt->base_sct[flid]; f->size_byte = pt->size_byte[flid];
    return f;
}

void ADXF_Close(ADXF f) {
    if (!f || !f->used) return;
    if (f->own_fp && f->fp) fclose(f->fp);
    f->used = 0;
}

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

/* Reads up to nsct sectors from the current position into buf. The final
 * partial sector is zero-padded, as a CD sector read would deliver padding. */
int32_t ADXF_ReadNw(ADXF f, int32_t nsct, void *buf) {
    int32_t avail;
    uint32_t want, got;
    if (!f || !buf || nsct < 0) return -1;                                     /* "'nsct' is negative" */
    avail = ADXF_GetFsizeSct(f) - (int32_t)f->pos_sct;
    if (nsct > avail) nsct = avail;
    f->nread_sct = 0;
    if (nsct <= 0) { f->stat = ADXF_STAT_READEND; return 0; }
    want = (uint32_t)nsct * ADXF_SCT_SIZE;
    if (f->pos_sct * ADXF_SCT_SIZE + want > f->size_byte) {
        uint32_t tail = f->size_byte - f->pos_sct * ADXF_SCT_SIZE;
        memset((char *)buf + tail, 0, want - tail);
        want = tail;
    }
    f->stat = ADXF_STAT_READING;
    if (fseek(f->fp, (long)(f->base_sct + f->pos_sct) * ADXF_SCT_SIZE, SEEK_SET) != 0) { f->stat = ADXF_STAT_ERROR; return -1; }
    got = (uint32_t)fread(buf, 1, want, f->fp);
    if (got != want) { f->stat = ADXF_STAT_ERROR; return -1; }
    f->pos_sct += (uint32_t)nsct;
    f->nread_sct = (uint32_t)nsct;
    f->stat = ADXF_STAT_READEND;
    return nsct;
}
