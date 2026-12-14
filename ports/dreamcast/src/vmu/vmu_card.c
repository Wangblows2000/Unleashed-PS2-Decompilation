/* Virtual PS2 memory card on a Dreamcast VMU: see vmu_card.h for the storage format and commit rules. */
#include "vmu_card.h"
#include "vmu_util.h"
#include <stdlib.h>
#include <string.h>

#define CMAGIC 0x4D565553u   /* 'SUVM' */
#define CVERSION 2          /* written; version 1 copies (earlier builds: icon.sys stored as is) are still read */
#define CHDR 0x1C
#define FF_VIRT 1
#define FF_ISYS 2           /* contents stored XOR the directory's icon.sys template (version 2) */
#define VMS_HDR 128
#define PREFIX "SONICUL"
#define PRODUCT "BASLUS-21846"
#define F_RD 1
#define F_WR 2
#define F_MKDIR 0x40
#define F_CREAT 0x200
#define F_TRUNC 0x400
#define ATTR_FILE 0x8497
#define ATTR_DIR 0x8427

static uint32_t g_now_ms;
void mcc_set_time_ms(uint32_t ms) { g_now_ms = ms; }

/* ---------------------------------------------------------------- helpers */
static int is_ico(const char *n) {
    size_t l = strlen(n);
    return l > 4 && n[l - 4] == '.' && (n[l - 3] | 32) == 'i' && (n[l - 2] | 32) == 'c' && (n[l - 1] | 32) == 'o';
}
static void now_bcd(mcc_t *c, uint8_t *t) {
    if (c->now_bcd) c->now_bcd(t);
    else { static const uint8_t def[8] = { 0x20, 0x08, 0x10, 0x13, 0x12, 0x00, 0x00, 0x00 }; memcpy(t, def, 8); }
}
static int bcd(uint8_t v) { return (v >> 4) * 10 + (v & 15); }
/* sceMcStDateTime {resv, sec, min, hour, day, month, u16 year} from the VMU BCD clock */
static void ps2_time(mcc_t *c, uint8_t *t) {
    uint8_t b[8]; int y;
    now_bcd(c, b);
    y = bcd(b[0]) * 100 + bcd(b[1]);
    t[0] = 0; t[1] = (uint8_t)bcd(b[6]); t[2] = (uint8_t)bcd(b[5]); t[3] = (uint8_t)bcd(b[4]);
    t[4] = (uint8_t)bcd(b[3]); t[5] = (uint8_t)bcd(b[2]); vmu_wr16(t + 6, (uint16_t)y);
}

static void code_for(const char *name, char *code) {
    size_t lp = strlen(PRODUCT), l = strlen(name);
    if (!name[0]) { strcpy(code, "ROOT"); return; }
    if (l > lp && l <= lp + 4 && !strncmp(name, PRODUCT, lp)) {
        int ok = 1;
        for (size_t i = lp; i < l; i++) ok &= (name[i] >= 'A' && name[i] <= 'Z') || (name[i] >= '0' && name[i] <= '9');
        if (ok) { memset(code, '_', 4); memcpy(code, name + lp, l - lp); code[4] = 0; return; }
    }
    {   /* other directory names: 'h' + 3 hex digits of the CRC (stored name is authoritative) */
        static const char hx[] = "0123456789ABCDEF";
        uint32_t h = vmu_crc32(0, name, l);
        code[0] = 'h'; code[1] = hx[(h >> 8) & 15]; code[2] = hx[(h >> 4) & 15]; code[3] = hx[h & 15]; code[4] = 0;
    }
}
static int name_from_code(const char *code, char *name) {   /* product codes and ROOT only */
    if (!strcmp(code, "ROOT")) { name[0] = 0; return 1; }
    if (code[0] == 'h') return 0;
    strcpy(name, PRODUCT);
    for (int i = 0; i < 4 && code[i] != '_'; i++) { size_t l = strlen(name); name[l] = code[i]; name[l + 1] = 0; }
    return 1;
}
static void vmu_name(const mcc_dir_t *d, int copy, char *out) {
    strcpy(out, PREFIX); strcat(out, d->code); out[11] = (char)('A' + copy); out[12] = 0;
}

/* icon.sys template (vmu_card.h): the 964 bytes the game writes for directory code `code`, byte i. Fixed part = the
 * nonzero words of 0x00..0xBF (magic, title line break, background alpha and colours, light directions and colours,
 * ambient); title at 0xC0 in full-width Shift-JIS; "vew.ico" at 0x104 / 0x144 / 0x184; the rest zero. Equal to the
 * bytes of the SYS and DAT0 icon.sys written by the game (docs/VMU.md, host_test test_real). */
static const struct { uint8_t off; uint32_t v; } isys_words[] = {
    { 0x00, 0x44325350 }, { 0x04, 0x001E0000 }, { 0x0C, 0x60 }, { 0x10, 0x80 }, { 0x24, 0x80 }, { 0x38, 0x80 },
    { 0x40, 0x80 }, { 0x44, 0x80 }, { 0x48, 0x80 }, { 0x50, 0x3F000000 }, { 0x54, 0x3F000000 }, { 0x58, 0x3F000000 },
    { 0x64, 0xBECCCCCD }, { 0x68, 0xBDCCCCCD }, { 0x70, 0xBF000000 }, { 0x74, 0xBF000000 }, { 0x78, 0x3F000000 },
    { 0x80, 0x3E75C28F }, { 0x84, 0x3E75C28F }, { 0x88, 0x3C23D70A }, { 0x90, 0x3E800000 }, { 0x94, 0x3E23D70A },
    { 0x98, 0x3DCCCCCD }, { 0xA0, 0x3D8F5C29 }, { 0xA4, 0x3D8F5C29 }, { 0xA8, 0x3E428F5C }, { 0xB0, 0x3F000000 },
    { 0xB4, 0x3F000000 }, { 0xB8, 0x3F000000 } };
static uint8_t isys_byte(const char *code, unsigned i) {
    if (i < 0xC0) {
        for (unsigned k = 0; k < sizeof isys_words / sizeof isys_words[0]; k++)
            if (isys_words[k].off == (i & ~3u)) return (uint8_t)(isys_words[k].v >> (8 * (i & 3)));
        return 0;
    }
    if (i < 0x104) {   /* title */
        static const char pre[] = "SONIC UNLEASHED ";
        unsigned c = (i - 0xC0) / 2, np = sizeof pre - 1; char ch;
        if (c < np) ch = pre[c];
        else if (!strcmp(code, "SYS_")) ch = c - np < 11 ? "SYSTEM DATA"[c - np] : 0;
        else if (!strncmp(code, "DAT", 3) && code[3] >= '0' && code[3] <= '8')
            ch = c - np < 9 ? "GAME DATA"[c - np] : c - np == 9 ? (char)(code[3] + 1) : 0;
        else ch = 0;
        if (!ch) return 0;
        if (!((i - 0xC0) & 1)) return ch == ' ' ? 0x81 : 0x82;
        return (uint8_t)(ch == ' ' ? 0x40 : ch <= '9' ? 0x4F + (ch - '0') : 0x60 + (ch - 'A'));
    }
    if (i < 0x1C4) { unsigned j = (i - 0x104) & 63; return j < 7 ? (uint8_t)"vew.ico"[j] : 0; }
    return 0;
}
static int isys_xor(const mcc_file_t *f) {
    return !f->virt && f->data && f->size == MCC_ISYS_LEN && !strcmp(f->name, "icon.sys");
}

static void free_files(mcc_dir_t *d) {
    for (int i = 0; i < d->nfile; i++) { free(d->f[i].data); d->f[i].data = 0; }
    d->nfile = 0; d->loaded = 0;
}
static uint32_t dir_bytes(const mcc_dir_t *d) { uint32_t n = 0; for (int i = 0; i < d->nfile; i++) if (d->f[i].data) n += d->f[i].size; return n; }

static mcc_dir_t *find_dir(mcc_t *c, const char *name) {
    for (int i = 0; i < MC_MAXDIR; i++) {
        mcc_dir_t *d = &c->d[i];
        if (d->used && d->exists && !strcmp(d->name, name) && (name[0] || !strcmp(d->code, "ROOT"))) return d;
    }
    return 0;
}
static mcc_dir_t *dir_by_code(mcc_t *c, const char *code) {
    for (int i = 0; i < MC_MAXDIR; i++) if (c->d[i].used && !strcmp(c->d[i].code, code)) return &c->d[i];
    return 0;
}
static mcc_dir_t *new_dir(mcc_t *c, const char *code) {
    for (int i = 0; i < MC_MAXDIR; i++) if (!c->d[i].used) {
        mcc_dir_t *d = &c->d[i];
        memset(d, 0, sizeof *d);
        d->used = 1; d->cur = -1; strcpy(d->code, code);
        return d;
    }
    return 0;
}
static int dir_open(const mcc_t *c, const mcc_dir_t *d) {
    for (int i = 0; i < MC_MAXFD; i++) if (c->fd[i].used == 1 && c->fd[i].dir == (int)(d - c->d)) return 1;
    return 0;
}

void mcc_init(mcc_t *c, int (*br)(void *, int, uint8_t *), int (*bw)(void *, int, const uint8_t *), void *ctx) {
    memset(c, 0, sizeof *c);
    c->vfs.bread = br; c->vfs.bwrite = bw; c->vfs.ctx = ctx;
    c->mem_budget = 48 * 1024;
}

void mcc_reset(mcc_t *c) {
    for (int i = 0; i < MC_MAXDIR; i++) { free_files(&c->d[i]); c->d[i].used = 0; }
    for (int i = 0; i < MC_MAXFD; i++) if (c->fd[i].used) c->fd[i].used = 2;   /* stale: report no card */
    c->mounted = 0; c->unformatted = 0; c->cwd[0] = 0; c->list_pos = 0;
    vfs_unmount(&c->vfs);
}

/* ---------------------------------------------------------------- per-call scratch (see mcc_t.work_get) */
static void *tmp_alloc(mcc_t *c, size_t n) {
    uint32_t a = ((uint32_t)n + 31u) & ~31u;
    if (!c->work && c->work_get) {
        c->work = c->work_get(&c->work_len);
        c->work_top = 0; c->work_n = 0;
        if (!c->work) c->work_len = 0;
    }
    if (c->work && c->work_n < 8 && n && a <= c->work_len - c->work_top) {
        uint8_t *p = c->work + c->work_top;
        c->work_off[c->work_n++] = c->work_top;
        c->work_top += a;
        if (c->work_top > c->work_peak) c->work_peak = c->work_top;
        return p;
    }
    return malloc(n ? n : 1);
}
static void tmp_free(mcc_t *c, void *p) {
    if (!p) return;
    if (c->work && (uint8_t *)p >= c->work && (uint8_t *)p < c->work + c->work_len) {
        uint32_t off = (uint32_t)((uint8_t *)p - c->work);
        for (int i = 0; i < c->work_n; i++) if (c->work_off[i] == off) c->work_off[i] |= 0x80000000u;
        while (c->work_n && (c->work_off[c->work_n - 1] & 0x80000000u)) c->work_top = c->work_off[--c->work_n] & 0x7FFFFFFFu;
        return;
    }
    free(p);
}
void *mcc_work_end(mcc_t *c) {
    void *w = c->work;
    c->work = 0; c->work_len = c->work_top = 0; c->work_n = 0;
    return w;
}

/* ---------------------------------------------------------------- mount / load / commit (VMU I/O) */
static int io_err(mcc_t *c, int rc) {
    c->last_err = rc;
    if (rc == VFS_EFULL || rc == VFS_EDIRFULL) return MC_FULL;
    if (rc == VFS_EIO) { mcc_reset(c); return MC_NOCARD; }
    return MC_DENIED;
}

static int mount(mcc_t *c) {
    vfs_ent_t ent[VFS_MAXDIRBLK * VFS_ENT_PER_BLK];
    int rc, n;
    if (c->mounted) return MC_OK;
    rc = vfs_mount(&c->vfs);
    if (rc == VFS_ENOFMT) { c->mounted = 1; c->unformatted = 1; return MC_OK; }
    if (rc) return MC_NOCARD;
    c->mounted = 1; c->unformatted = 0;
    n = vfs_list(&c->vfs, ent, VFS_MAXDIRBLK * VFS_ENT_PER_BLK);
    for (int i = 0; i < n; i++) {
        const char *fn = ent[i].name;
        char code[5]; mcc_dir_t *d; int copy;
        if (strlen(fn) != 12 || strncmp(fn, PREFIX, 7) || (fn[11] != 'A' && fn[11] != 'B') || ent[i].type != 0x33) continue;
        memcpy(code, fn + 7, 4); code[4] = 0; copy = fn[11] - 'A';
        if (!(d = dir_by_code(c, code)) && !(d = new_dir(c, code))) continue;
        d->has[copy] = 1; d->exists = 1;
        if (!name_from_code(code, d->name)) d->name[0] = 0;   /* generic code: name known after load (below) */
    }
    return MC_OK;
}
static int load_dir(mcc_t *c, mcc_dir_t *d);
static int mount_full(mcc_t *c) {
    int rc = mount(c);
    if (rc || c->unformatted) return rc;
    for (int i = 0; i < MC_MAXDIR; i++) {
        mcc_dir_t *d = &c->d[i];
        if (d->used && !d->loaded && d->code[0] == 'h' && (rc = load_dir(c, d))) return rc;
        if (d->used && d->code[0] == 'h' && !d->name[0]) d->used = 0;   /* unreadable and nameless: invisible */
    }
    return MC_OK;
}

/* Parse one VMU copy; on success fills d's files (taking ownership of new buffers) and *gen. */
static int parse_copy(mcc_t *c, mcc_dir_t *d, const uint8_t *img, int len, uint32_t *gen) {
    const uint8_t *p, *body; uint8_t *raw = 0;
    uint32_t blen, slen, flags; int icons, nf, ver; size_t off;
    mcc_file_t tmp[MC_MAXFILE]; uint8_t ff[MC_MAXFILE];
    if (len < VMS_HDR + CHDR) return -1;
    icons = vmu_rd16(img + 0x40);
    if (icons < 1 || icons > 3 || vmu_rd16(img + 0x44) != 0) return -1;
    off = VMS_HDR + (size_t)icons * 512;
    if (off + CHDR > (size_t)len) return -1;
    p = img + off;
    ver = vmu_rd16(p + 4);
    if (vmu_rd32(p) != CMAGIC || ver < 1 || ver > CVERSION || vmu_crc32(0, p, 0x18) != vmu_rd32(p + 0x18)) return -1;
    flags = vmu_rd16(p + 6); *gen = vmu_rd32(p + 8); blen = vmu_rd32(p + 0xC); slen = vmu_rd32(p + 0x10);
    if (off + CHDR + slen > (size_t)len || blen > 256 * 1024 || slen > 256 * 1024) return -1;
    if (flags & 1) {
        if (!(raw = tmp_alloc(c, blen)) || vmu_lz_decompress(p + CHDR, slen, raw, blen, ver >= 2)) { tmp_free(c, raw); return -1; }
        body = raw;
    } else {
        if (slen != blen) return -1;
        body = p + CHDR;
    }
    if (vmu_crc32(0, body, blen) != vmu_rd32(p + 0x14)) { tmp_free(c, raw); return -1; }
    /* body */
    {
        size_t q = 0, dl; char name[MC_NAMELEN];
        memset(tmp, 0, sizeof tmp);
        if (blen < 3) goto bad;
        dl = body[q++];
        if (dl >= MC_NAMELEN || q + dl + 2 > blen) goto bad;
        memcpy(name, body + q, dl); name[dl] = 0; q += dl;
        nf = vmu_rd16(body + q); q += 2;
        if (nf > MC_MAXFILE) goto bad;
        for (int i = 0; i < nf; i++) {
            size_t nl;
            if (q + 1 > blen) goto bad;
            nl = body[q++];
            if (nl < 1 || nl >= MC_NAMELEN || q + nl + 4 + 2 + 1 + 8 > blen) goto bad;
            memcpy(tmp[i].name, body + q, nl); tmp[i].name[nl] = 0; q += nl;
            tmp[i].size = vmu_rd32(body + q); q += 4;
            tmp[i].attr = vmu_rd16(body + q); q += 2;
            ff[i] = ver == 1 ? body[q] & FF_VIRT : body[q]; q++;
            tmp[i].virt = ff[i] & FF_VIRT;
            if ((ff[i] & ~(FF_VIRT | FF_ISYS)) ||
                ((ff[i] & FF_ISYS) && (tmp[i].virt || tmp[i].size != MCC_ISYS_LEN || strcmp(tmp[i].name, "icon.sys")))) goto bad;
            memcpy(tmp[i].time, body + q, 8); q += 8;
        }
        {   /* contents follow the table in order and must end the body exactly */
            size_t need = q;
            for (int i = 0; i < nf; i++) if (!tmp[i].virt) need += tmp[i].size;
            if (need != blen) goto bad;
        }
        for (int i = 0; i < nf; i++) {
            if (tmp[i].virt || !tmp[i].size) continue;
            if (!(tmp[i].data = malloc(tmp[i].size))) { for (int k = 0; k < i; k++) free(tmp[k].data); goto bad; }
            memcpy(tmp[i].data, body + q, tmp[i].size); q += tmp[i].size;
            if (ff[i] & FF_ISYS) for (unsigned k = 0; k < MCC_ISYS_LEN; k++) tmp[i].data[k] ^= isys_byte(d->code, k);
        }
        free_files(d);
        memcpy(d->f, tmp, sizeof tmp); d->nfile = nf;
        strcpy(d->name, name);
        tmp_free(c, raw);
        return 0;
    }
bad:
    tmp_free(c, raw);
    return -1;
}

static int load_dir(mcc_t *c, mcc_dir_t *d) {
    uint32_t gbest = 0; int best = -1;
    for (int k = 0; k < 2; k++) {
        vfs_ent_t e; char vn[13]; uint8_t *img; uint32_t g; mcc_dir_t tmp;
        if (!d->has[k]) continue;
        vmu_name(d, k, vn);
        if (vfs_find(&c->vfs, vn, &e)) { d->has[k] = 0; continue; }
        if (!(img = tmp_alloc(c, (size_t)e.blocks * VFS_BLK))) return MC_FULL;
        if (vfs_read(&c->vfs, &e, img, e.blocks * VFS_BLK) == VFS_EIO) { tmp_free(c, img); return io_err(c, VFS_EIO); }
        memset(&tmp, 0, sizeof tmp); strcpy(tmp.code, d->code); strcpy(tmp.name, d->name);
        c->loads++;
        if (!parse_copy(c, &tmp, img, e.blocks * VFS_BLK, &g) && (best < 0 || g > gbest)) {
            free_files(d);
            memcpy(d->f, tmp.f, sizeof tmp.f); d->nfile = tmp.nfile; strcpy(d->name, tmp.name);
            best = k; gbest = g;
        } else free_files(&tmp);
        tmp_free(c, img);
    }
    d->loaded = 1; d->dirty = 0;
    d->cur = (int8_t)best; d->gen = best >= 0 ? gbest : 0;
    d->corrupt = best < 0;
    if (best < 0) d->nfile = 0;   /* no valid copy: an existing but empty directory (game reports damaged data) */
    d->lru = ++c->lru_clock;
    return MC_OK;
}

/* default icon: original abstract emblem (ring on a blue field), used when the adapter supplies none */
static void default_icon(uint16_t *pal, uint8_t *bmp) {
    static const uint16_t p[4] = { 0xF13A, 0xFFC2, 0xFFFF, 0xF026 };
    memset(pal, 0, 32); memcpy(pal, p, sizeof p);
    for (int y = 0; y < 32; y++) for (int x = 0; x < 32; x++) {
        int dx = 2 * x - 31, dy = 2 * y - 31, r2 = dx * dx + dy * dy, v;
        v = (r2 >= 18 * 18 && r2 <= 26 * 26) ? 1 : (r2 > 26 * 26 && r2 <= 28 * 28) ? 3 : 0;
        if (v == 1 && dx < -8 && dy < -8) v = 2;   /* highlight */
        if (x & 1) bmp[y * 16 + x / 2] |= (uint8_t)v; else bmp[y * 16 + x / 2] = (uint8_t)(v << 4);
    }
}

/* Build the full VMU file image for d; returns block count (> 0) and *out (tmp_alloc: release with tmp_free), or MC_*
 * error. The body is compressed straight into the image (sized for the raw body; the LZ output is capped below it). */
static int build_image(mcc_t *c, const mcc_dir_t *d, uint32_t gen, uint8_t **out) {
    size_t blen = 1 + strlen(d->name) + 2, slen, total, nblk, q = 0;
    uint8_t *body, *img, *ws, *cp; int lz = 0;
    for (int i = 0; i < d->nfile; i++) blen += 1 + strlen(d->f[i].name) + 4 + 2 + 1 + 8 + (d->f[i].virt ? 0 : d->f[i].size);
    if (!(body = tmp_alloc(c, blen))) return MC_FULL;
    body[q++] = (uint8_t)strlen(d->name); memcpy(body + q, d->name, strlen(d->name)); q += strlen(d->name);
    vmu_wr16(body + q, (uint16_t)d->nfile); q += 2;
    for (int i = 0; i < d->nfile; i++) {
        const mcc_file_t *f = &d->f[i]; size_t nl = strlen(f->name);
        body[q++] = (uint8_t)nl; memcpy(body + q, f->name, nl); q += nl;
        vmu_wr32(body + q, f->size); q += 4; vmu_wr16(body + q, f->attr); q += 2;
        body[q++] = (uint8_t)((f->virt ? FF_VIRT : 0) | (isys_xor(f) ? FF_ISYS : 0)); memcpy(body + q, f->time, 8); q += 8;
    }
    for (int i = 0; i < d->nfile; i++) {
        const mcc_file_t *f = &d->f[i];
        if (f->virt || !f->size) continue;
        if (isys_xor(f)) for (unsigned k = 0; k < MCC_ISYS_LEN; k++) body[q + k] = f->data[k] ^ isys_byte(d->code, k);
        else if (f->data) memcpy(body + q, f->data, f->size); else memset(body + q, 0, f->size);
        q += f->size;
    }
    nblk = (VMS_HDR + 512 + CHDR + blen + VFS_BLK - 1) / VFS_BLK;   /* raw body: the most the image needs */
    if (!(img = tmp_alloc(c, nblk * VFS_BLK))) { tmp_free(c, body); return MC_FULL; }
    memset(img, 0, nblk * VFS_BLK);
    cp = img + VMS_HDR + 512 + CHDR;
    slen = blen;
    if ((ws = tmp_alloc(c, VMU_LZ_WORK))) {   /* no memory for the match tables: stored raw */
        size_t zl = vmu_lz_compress_ws(body, blen, cp, blen, ws, 1);
        tmp_free(c, ws);
        if (zl) { slen = zl; lz = 1; }
    }
    if (!lz) memcpy(cp, body, blen);
    else memset(cp + slen, 0, blen - slen);
    total = VMS_HDR + 512 + CHDR + slen;
    nblk = (total + VFS_BLK - 1) / VFS_BLK;
    /* VMS header (BIOS file manager): descriptions are space padded */
    {
        char lng[33]; const char *s = "SONIC UNLEASHED";
        memset(img, ' ', 16 + 32);
        memcpy(img, s, strlen(s));
        if (!strcmp(d->code, "SYS_")) strcpy(lng, "SONIC UNLEASHED SYSTEM DATA");
        else if (!strncmp(d->code, "DAT", 3) && d->code[3] >= '0' && d->code[3] <= '9') {
            strcpy(lng, "SONIC UNLEASHED GAME DATA "); size_t l = strlen(lng); lng[l] = (char)(d->code[3] + 1); lng[l + 1] = 0;
        } else strcpy(lng, "SONIC UNLEASHED DATA");
        memcpy(img + 16, lng, strlen(lng));
        memset(img + 0x30, 0, 16); memcpy(img + 0x30, "SONICUNLEASHED", 14);
        vmu_wr16(img + 0x40, 1); vmu_wr16(img + 0x42, 0); vmu_wr16(img + 0x44, 0); vmu_wr16(img + 0x46, 0);
        vmu_wr32(img + 0x48, (uint32_t)(CHDR + slen));
        if (c->icon_pal && c->icon_bmp) {
            for (int i = 0; i < 16; i++) vmu_wr16(img + 0x60 + 2 * i, c->icon_pal[i]);
            memcpy(img + VMS_HDR, c->icon_bmp, 512);
        } else {
            uint16_t pal[16]; default_icon(pal, img + VMS_HDR);
            for (int i = 0; i < 16; i++) vmu_wr16(img + 0x60 + 2 * i, pal[i]);
        }
    }
    {   /* container header + body */
        uint8_t *p = img + VMS_HDR + 512;
        vmu_wr32(p, CMAGIC); vmu_wr16(p + 4, CVERSION); vmu_wr16(p + 6, (uint16_t)lz); vmu_wr32(p + 8, gen);
        vmu_wr32(p + 0xC, (uint32_t)blen); vmu_wr32(p + 0x10, (uint32_t)slen); vmu_wr32(p + 0x14, vmu_crc32(0, body, blen));
        vmu_wr32(p + 0x18, vmu_crc32(0, p, 0x18));
    }
    vmu_wr16(img + 0x46, vmu_crc16(0, img, VMS_HDR + 512 + CHDR + slen));
    tmp_free(c, body);
    *out = img;
    return (int)nblk;
}

static int commit_dir(mcc_t *c, mcc_dir_t *d) {
    char vn[13], on[13]; int rc, t, nblk; uint8_t *img = 0, *chk; uint8_t tm[8];
    if (!d->dirty) return MC_OK;
    if (!d->exists) {   /* rmdir: drop both copies */
        for (int k = 0; k < 2; k++) if (d->has[k]) {
            vmu_name(d, k, vn);
            rc = vfs_delete(&c->vfs, vn);
            if (rc && rc != VFS_ENOENT) return io_err(c, rc);
            d->has[k] = 0;
        }
        free_files(d); d->used = 0;
        c->commits++;
        return MC_OK;
    }
    t = d->cur == 0 ? 1 : d->cur == 1 ? 0 : (!d->has[0] ? 0 : !d->has[1] ? 1 : 1);
    vmu_name(d, t, vn); vmu_name(d, !t, on);
    if (d->has[t]) {   /* stale/invalid copy under the target name (never the committed one) */
        rc = vfs_delete(&c->vfs, vn);
        if (rc && rc != VFS_ENOENT) return io_err(c, rc);
        d->has[t] = 0;
    }
    nblk = build_image(c, d, d->gen + 1, &img);
    if (nblk < 0) return nblk;
    now_bcd(c, tm);
    rc = vfs_create(&c->vfs, vn, img, nblk, tm);
    if (rc) { tmp_free(c, img); return io_err(c, rc); }
    d->has[t] = 1;
    /* verify the new copy before the old one goes */
    if (!(chk = tmp_alloc(c, (size_t)nblk * VFS_BLK))) { tmp_free(c, img); return MC_FULL; }
    {
        vfs_ent_t e;
        rc = vfs_find(&c->vfs, vn, &e);
        if (!rc) rc = vfs_read(&c->vfs, &e, chk, nblk * VFS_BLK);
        if (!rc && memcmp(chk, img, (size_t)nblk * VFS_BLK)) rc = VFS_ECORRUPT;
    }
    tmp_free(c, chk); tmp_free(c, img);
    if (rc == VFS_EIO) return io_err(c, rc);
    if (rc) {   /* written but not read back identically: drop it, keep the old copy */
        vfs_delete(&c->vfs, vn); d->has[t] = 0;
        c->last_err = rc;
        return MC_FULL;
    }
    if (d->has[!t]) {
        rc = vfs_delete(&c->vfs, on);
        if (rc && rc != VFS_ENOENT) return io_err(c, rc);
        d->has[!t] = 0;
    }
    d->cur = (int8_t)t; d->gen++; d->dirty = 0; d->corrupt = 0;
    c->commits++; c->commit_blocks += (uint32_t)nblk;
    return MC_OK;
}

/* commit failure: RAM goes back to what the VMU holds (re-read on next access) */
static void rollback(mcc_t *c, mcc_dir_t *d) {
    if (!c->mounted || !d->used) return;
    free_files(d); d->dirty = 0;
    if (!d->has[0] && !d->has[1]) { d->used = 0; d->exists = 0; }
    else d->exists = 1;
}

static int commit(mcc_t *c, mcc_dir_t *d) {
    int rc = commit_dir(c, d);
    if (rc && rc != MC_NOCARD) rollback(c, d);
    return rc;
}

static void evict(mcc_t *c) {
    uint32_t total = 0;
    for (int i = 0; i < MC_MAXDIR; i++) if (c->d[i].used && c->d[i].loaded) total += dir_bytes(&c->d[i]);
    while (total > c->mem_budget) {
        mcc_dir_t *v = 0;
        for (int i = 0; i < MC_MAXDIR; i++) {
            mcc_dir_t *d = &c->d[i];
            if (d->used && d->loaded && !d->dirty && !dir_open(c, d) && dir_bytes(d) && (!v || d->lru < v->lru)) v = d;
        }
        if (!v) break;
        total -= dir_bytes(v);
        free_files(v);
    }
}

/* ---------------------------------------------------------------- path handling */
typedef struct { int depth; char dir[MC_NAMELEN]; char file[MC_NAMELEN]; } path_t;

static int resolve(const mcc_t *c, const char *in, path_t *p) {
    char comp[4][MC_NAMELEN]; int n = 0;
    const char *s = in;
    memset(p, 0, sizeof *p);
    if (*s != '/' && *s != '\\' && c->cwd[0]) { strcpy(comp[0], c->cwd); n = 1; }
    while (*s) {
        char t[MC_NAMELEN]; size_t l = 0;
        while (*s == '/' || *s == '\\') s++;
        if (!*s) break;
        while (*s && *s != '/' && *s != '\\') { if (l >= MC_NAMELEN - 1) return MC_NOENTRY; t[l++] = *s++; }
        t[l] = 0;
        if (!strcmp(t, ".")) continue;
        if (!strcmp(t, "..")) { if (n) n--; continue; }
        if (n >= 3) return MC_NOENTRY;
        strcpy(comp[n++], t);
    }
    if (n > 2) return MC_DENIED;   /* deeper nesting is not supported (the game never uses it) */
    p->depth = n;
    if (n >= 1) strcpy(p->dir, comp[0]);
    if (n == 2) strcpy(p->file, comp[1]);
    return MC_OK;
}

static int glob(const char *pat, const char *s) {
    if (!*pat) return !*s;
    if (*pat == '*') return glob(pat + 1, s) || (*s && glob(pat, s + 1));
    return *s && (*pat == '?' || *pat == *s) && glob(pat + 1, s + 1);
}

/* Directory that holds a resolved path's leaf (root files live in the "" container). */
static mcc_dir_t *holder(mcc_t *c, const path_t *p) {
    if (p->depth == 1) { mcc_dir_t *d = find_dir(c, ""); return d; }
    return find_dir(c, p->dir);
}
static int find_file(const mcc_dir_t *d, const char *name) {
    for (int i = 0; i < d->nfile; i++) if (!strcmp(d->f[i].name, name)) return i;
    return -1;
}

static int others_dirty(const mcc_t *c, const mcc_dir_t *keep) {
    for (int i = 0; i < MC_MAXDIR; i++) if (c->d[i].used && c->d[i].dirty && &c->d[i] != keep) return 1;
    return 0;
}
static int commit_others(mcc_t *c, mcc_dir_t *keep) {
    int rc = MC_OK;
    for (int i = 0; i < MC_MAXDIR; i++) if (c->d[i].used && c->d[i].dirty && &c->d[i] != keep) {
        int r = commit(c, &c->d[i]);
        if (r && !rc) rc = r;
        if (r == MC_NOCARD) return r;
    }
    return rc;
}
static int need_load(const mcc_dir_t *d) { return d && !d->loaded && (d->has[0] || d->has[1]); }
/* Bring d into RAM (no-op for new/never-committed directories). */
static int ensure_loaded(mcc_t *c, mcc_dir_t *d) {
    int rc;
    if (!d) return MC_OK;
    if (!d->loaded) {
        if (d->has[0] || d->has[1]) { if ((rc = load_dir(c, d))) return rc; }
        else d->loaded = 1;
    }
    d->lru = ++c->lru_clock;
    return MC_OK;
}

/* ---------------------------------------------------------------- operations */
void mcc_isys_template(const char *dir, uint8_t *out) {
    char code[5];
    code_for(dir, code);
    for (unsigned k = 0; k < MCC_ISYS_LEN; k++) out[k] = isys_byte(code, k);
}

int mcc_free_clusters(int free_blocks) {   /* the largest SYS + n DAT combination whose budget copies fit */
    int avail = free_blocks - MCC_SLOT_BLOCKS;
    if (avail < MCC_SYS_BLOCKS) return 0;
    return avail / MCC_SLOT_BLOCKS * MCC_PS2_SLOT_CLUSTERS +
           (avail % MCC_SLOT_BLOCKS >= MCC_SYS_BLOCKS ? MCC_PS2_SYS_CLUSTERS : 0);
}

int mcc_getinfo(mcc_t *c, int io, int *type, int *freec, int *formatted) {
    int rc;
    if (!c->mounted) { if (!io) return MC_WOULDBLOCK; if ((rc = mount_full(c))) return rc; }
    if (!c->unformatted && others_dirty(c, 0)) {   /* a new card session: pending changes reach the VMU first */
        if (!io) return MC_WOULDBLOCK;
        if ((rc = commit_others(c, 0)) == MC_NOCARD) return rc;
    }
    *type = 2;
    if (c->unformatted) { *freec = 0; *formatted = 0; return MC_NOFORMAT; }
    *freec = mcc_free_clusters(vfs_free_blocks(&c->vfs));
    *formatted = 1;
    return MC_OK;
}

int mcc_open(mcc_t *c, int io, const char *name, uint32_t flags) {
    path_t p; mcc_dir_t *d; int rc, fi, fd;
    if (!c->mounted) { if (!io) return MC_WOULDBLOCK; if ((rc = mount_full(c))) return rc; }
    if (c->unformatted) return MC_NOFORMAT;
    if ((rc = resolve(c, name, &p))) return rc;
    if (!p.depth || strpbrk(p.depth == 1 ? p.dir : p.file, "*?")) return MC_NOENTRY;
    if (flags & F_MKDIR) {   /* sceMcMkdir */
        char code[5];
        if (p.depth != 1) return MC_DENIED;
        if (find_dir(c, p.dir)) return MC_DENIED;
        if (others_dirty(c, 0)) { if (!io) return MC_WOULDBLOCK; if ((rc = commit_others(c, 0)) == MC_NOCARD) return rc; }
        code_for(p.dir, code);
        if ((d = dir_by_code(c, code))) {
            if (d->exists && strcmp(d->name, p.dir)) return MC_FULL;   /* key collision with another directory */
        } else if (!(d = new_dir(c, code))) return MC_FULL;
        strcpy(d->name, p.dir); d->exists = 1; d->loaded = 1; d->nfile = 0; d->dirty = 1; d->dirty_ms = g_now_ms;
        d->lru = ++c->lru_clock;
        return MC_OK;
    }
    d = holder(c, &p);
    if (p.depth == 1 && find_dir(c, p.dir)) return MC_DENIED;   /* opening a directory as a file */
    if (!d && p.depth == 2) return MC_NOENTRY;
    if ((need_load(d) || others_dirty(c, d)) && !io) return MC_WOULDBLOCK;
    if ((rc = commit_others(c, d)) == MC_NOCARD) return rc;
    if ((rc = ensure_loaded(c, d))) return rc;
    for (fd = 0; fd < MC_MAXFD; fd++) if (!c->fd[fd].used) break;
    if (fd == MC_MAXFD) return MC_UPLIMIT;
    {
        const char *leaf = p.depth == 1 ? p.dir : p.file;
        fi = d ? find_file(d, leaf) : -1;
        if (fi < 0) {
            mcc_file_t *f;
            if (!(flags & F_CREAT)) return MC_NOENTRY;
            if (!d) {   /* first file in the root */
                if (!(d = new_dir(c, "ROOT"))) return MC_FULL;
                d->exists = 1; d->loaded = 1;
            }
            if (d->nfile >= MC_MAXFILE) return MC_FULL;
            f = &d->f[d->nfile];
            memset(f, 0, sizeof *f);
            strcpy(f->name, leaf); f->attr = ATTR_FILE; f->virt = (uint8_t)is_ico(leaf); ps2_time(c, f->time);
            fi = d->nfile++;
            d->dirty = 1; d->dirty_ms = g_now_ms;
        } else if ((flags & F_TRUNC) && (flags & F_WR)) {
            free(d->f[fi].data); d->f[fi].data = 0; d->f[fi].size = 0; d->dirty = 1; d->dirty_ms = g_now_ms;
        }
    }
    c->fd[fd].used = 1; c->fd[fd].dir = (int)(d - c->d); c->fd[fd].file = fi; c->fd[fd].pos = 0;
    c->fd[fd].flags = flags; c->fd[fd].written = 0;
    return fd;
}

static mcc_fd_t *getfd(mcc_t *c, int fd, int *rc) {
    if (fd < 0 || fd >= MC_MAXFD || !c->fd[fd].used) { *rc = MC_DENIED; return 0; }
    if (c->fd[fd].used == 2) { *rc = MC_NOCARD; return 0; }
    *rc = MC_OK;
    return &c->fd[fd];
}

int mcc_close(mcc_t *c, int io, int fd) {
    int rc; mcc_fd_t *h = getfd(c, fd, &rc);
    mcc_dir_t *d;
    if (!h) { if (rc == MC_NOCARD) c->fd[fd].used = 0; return rc; }
    d = &c->d[h->dir];
    if (h->written && !strcmp(d->f[h->file].name, "icon.sys") && d->dirty) {   /* save commit point */
        if (!io) return MC_WOULDBLOCK;
        h->used = 0;
        rc = commit(c, d);
        evict(c);
        return rc;
    }
    h->used = 0;
    evict(c);
    return MC_OK;
}

int mcc_flush(mcc_t *c, int io, int fd) {
    int rc; mcc_fd_t *h = getfd(c, fd, &rc);
    if (!h) return rc;
    if (!c->d[h->dir].dirty) return MC_OK;
    if (!io) return MC_WOULDBLOCK;
    return commit(c, &c->d[h->dir]);
}

int mcc_seek(mcc_t *c, int fd, int32_t off, int whence) {
    int rc; mcc_fd_t *h = getfd(c, fd, &rc); int64_t np; uint32_t size;
    if (!h) return rc;
    size = c->d[h->dir].f[h->file].size;
    np = whence == 0 ? off : whence == 1 ? (int64_t)h->pos + off : (int64_t)size + off;
    if (np < 0) np = 0;
    if (np > size) np = size;   /* mcman: no seeking past the end */
    h->pos = (uint32_t)np;
    return (int)np;
}

int mcc_read(mcc_t *c, int fd, void *dst, uint32_t n) {
    int rc; mcc_fd_t *h = getfd(c, fd, &rc); mcc_file_t *f;
    if (!h) return rc;
    if (!(h->flags & F_RD)) return MC_DENIED;
    f = &c->d[h->dir].f[h->file];
    if (h->pos >= f->size) n = 0; else if (n > f->size - h->pos) n = f->size - h->pos;
    if (n) { if (f->data) memcpy(dst, f->data + h->pos, n); else memset(dst, 0, n); }
    h->pos += n;
    return (int)n;
}

int mcc_write(mcc_t *c, int fd, const void *src, uint32_t n) {
    int rc; mcc_fd_t *h = getfd(c, fd, &rc); mcc_file_t *f; mcc_dir_t *d;
    if (!h) return rc;
    if (!(h->flags & F_WR)) return MC_DENIED;
    d = &c->d[h->dir]; f = &d->f[h->file];
    if (h->pos + n < h->pos || h->pos + n > 8u * 1024 * 1024) return MC_FULL;
    if (!f->virt) {
        if (h->pos + n > f->size) {
            uint8_t *nd = realloc(f->data, h->pos + n);
            if (!nd) return MC_FULL;
            memset(nd + f->size, 0, h->pos + n - f->size);
            f->data = nd;
        }
        if (n) memcpy(f->data + h->pos, src, n);
    }
    if (h->pos + n > f->size) f->size = h->pos + n;
    h->pos += n; h->written = 1;
    ps2_time(c, f->time);
    d->dirty = 1; d->dirty_ms = g_now_ms;
    return (int)n;
}

int mcc_chdir(mcc_t *c, int io, const char *name, char *old) {
    path_t p; int rc;
    if (!c->mounted) { if (!io) return MC_WOULDBLOCK; if ((rc = mount_full(c))) return rc; }
    if (c->unformatted) return MC_NOFORMAT;
    if ((rc = resolve(c, name, &p))) return rc;
    if (p.depth > 1 || (p.depth == 1 && !find_dir(c, p.dir))) return MC_NOENTRY;
    if (old) { old[0] = '/'; strcpy(old + 1, c->cwd); }
    strcpy(c->cwd, p.depth ? p.dir : "");
    return MC_OK;
}

static void tbl(mcc_t *c, uint8_t *t, const char *name, uint32_t size, uint16_t attr, const uint8_t *time) {
    memset(t, 0, 64);
    if (time) { memcpy(t, time, 8); memcpy(t + 8, time, 8); } else { ps2_time(c, t); memcpy(t + 8, t, 8); }
    vmu_wr32(t + 0x10, size); vmu_wr16(t + 0x14, attr);
    strncpy((char *)t + 0x20, name, 31);
}

int mcc_getdir(mcc_t *c, int io, const char *name, uint32_t mode, int32_t maxent, uint8_t *table) {
    path_t p; int rc, n = 0; uint32_t idx = 0, skip; const char *pat; mcc_dir_t *d = 0;
    if (!c->mounted) { if (!io) return MC_WOULDBLOCK; if ((rc = mount_full(c))) return rc; }
    if (c->unformatted) return MC_NOFORMAT;
    if ((rc = resolve(c, name, &p))) return rc;
    if (p.depth == 0) return 0;
    if (p.depth == 2) {   /* entries inside a directory */
        if (!(d = find_dir(c, p.dir))) return MC_NOENTRY;
        pat = p.file;
    } else pat = p.dir;
    /* listing a directory needs its table; listing the root needs every generic-coded directory's name */
    if (d && need_load(d)) { if (!io) return MC_WOULDBLOCK; if ((rc = ensure_loaded(c, d))) return rc; }
    if (!d) {
        d = find_dir(c, "");
        if (d && need_load(d)) { if (!io) return MC_WOULDBLOCK; if ((rc = ensure_loaded(c, d))) return rc; }
    }
    skip = mode ? c->list_pos : 0;
#define EMIT(nm, sz, at, tm) do { if (glob(pat, nm)) { if (idx++ >= skip) { \
        if (maxent < 0) n++; else if (n < maxent) { tbl(c, table + n * 64, nm, sz, at, tm); n++; } } } } while (0)
    if (p.depth == 2) {
        EMIT(".", 0, ATTR_DIR, 0);
        EMIT("..", 0, ATTR_DIR, 0);
        for (int i = 0; i < d->nfile; i++) EMIT(d->f[i].name, d->f[i].size, d->f[i].attr, d->f[i].time);
    } else {
        for (int i = 0; i < MC_MAXDIR; i++) {
            mcc_dir_t *e = &c->d[i];
            if (e->used && e->exists && e->name[0]) EMIT(e->name, 0, ATTR_DIR, 0);
        }
        if ((d = find_dir(c, "")) && d->loaded) for (int i = 0; i < d->nfile; i++) EMIT(d->f[i].name, d->f[i].size, d->f[i].attr, d->f[i].time);
    }
#undef EMIT
    if (maxent >= 0) c->list_pos = skip + (uint32_t)n;
    evict(c);
    return n;
}

int mcc_delete(mcc_t *c, int io, const char *name) {
    path_t p; int rc, fi; mcc_dir_t *d;
    if (!c->mounted) { if (!io) return MC_WOULDBLOCK; if ((rc = mount_full(c))) return rc; }
    if (c->unformatted) return MC_NOFORMAT;
    if ((rc = resolve(c, name, &p))) return rc;
    if (!p.depth) return MC_DENIED;
    if (p.depth == 1 && (d = find_dir(c, p.dir))) {   /* rmdir: must be empty; commits at once */
        if (!io && (need_load(d) || d->dirty || others_dirty(c, d) || d->has[0] || d->has[1])) return MC_WOULDBLOCK;
        if ((rc = commit_others(c, d)) == MC_NOCARD) return rc;
        if ((rc = ensure_loaded(c, d))) return rc;
        if (d->nfile) return MC_NOTEMPTY;
        if (!strcmp(c->cwd, d->name)) c->cwd[0] = 0;
        d->exists = 0; d->dirty = 1;
        return commit(c, d);
    }
    d = holder(c, &p);
    if (!d) return MC_NOENTRY;
    if ((need_load(d) || others_dirty(c, d)) && !io) return MC_WOULDBLOCK;
    if ((rc = commit_others(c, d)) == MC_NOCARD) return rc;
    if ((rc = ensure_loaded(c, d))) return rc;
    if ((fi = find_file(d, p.depth == 1 ? p.dir : p.file)) < 0) return MC_NOENTRY;
    for (int k = 0; k < MC_MAXFD; k++) if (c->fd[k].used == 1 && c->fd[k].dir == (int)(d - c->d) && c->fd[k].file == fi) return MC_DENIED;
    free(d->f[fi].data);
    for (int k = fi; k < d->nfile - 1; k++) d->f[k] = d->f[k + 1];
    d->nfile--;
    for (int k = 0; k < MC_MAXFD; k++) if (c->fd[k].used && c->fd[k].dir == (int)(d - c->d) && c->fd[k].file > fi) c->fd[k].file--;
    d->dirty = 1; d->dirty_ms = g_now_ms;
    return MC_OK;
}

int mcc_rename(mcc_t *c, int io, const char *name, const char *newname) {
    path_t p; int rc, fi; mcc_dir_t *d;
    if (!c->mounted) { if (!io) return MC_WOULDBLOCK; if ((rc = mount_full(c))) return rc; }
    if (c->unformatted) return MC_NOFORMAT;
    if ((rc = resolve(c, name, &p))) return rc;
    if (!newname[0] || strlen(newname) >= MC_NAMELEN || strpbrk(newname, "/\\*?")) return MC_DENIED;
    if (p.depth != 2) return MC_DENIED;   /* top-level directory rename: not supported (unused by the game) */
    if (!(d = find_dir(c, p.dir))) return MC_NOENTRY;
    if ((need_load(d) || others_dirty(c, d)) && !io) return MC_WOULDBLOCK;
    if ((rc = commit_others(c, d)) == MC_NOCARD) return rc;
    if ((rc = ensure_loaded(c, d))) return rc;
    if ((fi = find_file(d, p.file)) < 0) return MC_NOENTRY;
    if (find_file(d, newname) >= 0) return MC_DENIED;
    strcpy(d->f[fi].name, newname); d->f[fi].virt = (uint8_t)is_ico(newname) && !d->f[fi].data;
    d->dirty = 1; d->dirty_ms = g_now_ms;
    return MC_OK;
}

/* Format: an unformatted VMU gets a fresh filesystem. A formatted VMU keeps other games' files: only this game's
 * copies are erased (a PS2 format would wipe the whole card). */
int mcc_format(mcc_t *c, int io) {
    int rc;
    if (!io) return MC_WOULDBLOCK;
    if (!c->mounted && (rc = mount_full(c))) return rc;
    if (c->unformatted) {
        uint8_t tm[8]; now_bcd(c, tm);
        rc = vfs_format(&c->vfs, tm);
        mcc_reset(c);
        if (rc) return MC_NOCARD;
        return mount_full(c);
    }
    for (int i = 0; i < MC_MAXDIR; i++) {
        mcc_dir_t *d = &c->d[i];
        if (!d->used) continue;
        for (int k = 0; k < 2; k++) if (d->has[k]) {
            char vn[13]; vmu_name(d, k, vn);
            rc = vfs_delete(&c->vfs, vn);
            if (rc && rc != VFS_ENOENT) return io_err(c, rc);
        }
        free_files(d); d->used = 0;
    }
    for (int i = 0; i < MC_MAXFD; i++) if (c->fd[i].used) c->fd[i].used = 2;
    c->cwd[0] = 0;
    return MC_OK;
}

int mcc_unformat(mcc_t *c, int io) { return mcc_format(c, io); }

int mcc_dirty(const mcc_t *c) { return others_dirty(c, 0); }

int mcc_idle_commit(mcc_t *c, int io, uint32_t now_ms, uint32_t ms_idle) {
    int rc = MC_OK;
    for (int i = 0; i < MC_MAXDIR; i++) {
        mcc_dir_t *d = &c->d[i];
        if (!d->used || !d->dirty || dir_open(c, d) || now_ms - d->dirty_ms < ms_idle) continue;
        if (!io) return MC_WOULDBLOCK;
        if ((rc = commit(c, d)) == MC_NOCARD) return rc;
    }
    evict(c);
    return rc;
}
