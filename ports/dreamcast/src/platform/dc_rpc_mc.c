/* Native mcserv (IOP rpc 0x80000400) on Dreamcast VMUs. The unchanged EE libmc (0x68B7C0-0x68D100) sends fnos
 * (derived from the binary): 1 GetInfo, 2 Open (flag 0x40 = Mkdir), 3 Close, 4 Seek, 5 Read, 6 Write, 0xA Flush,
 * 0xC Chdir, 0xD GetDir, 0xE SetFileInfo/Rename (send+8 == 0x10), 0xF Delete, 0x10 Format, 0x11 Unformat,
 * 0x12 GetEntSpace, 0x14/0x15/0x35 misc, 0xFE Init. recv[0] = result code (libmc result: >=0 ok, <0 sceMcRes*).
 * Send layout: +0 port (or fd), +4 slot, +8 flags/mode, +0xC maxent/size, +0x10 table/ptr, +0x14 name[0x400].
 *
 * Storage: PS2 port 0/1 slot 0 -> VMU A1/B1 (maple unit 1). All PS2 files/dirs of a card live in ONE VMU file
 * "SONICUNL" (vmu_pkg header + icon + container: u32 magic, u32 n, n*{name[40],size,isdir}, data blobs). The
 * container is cached in the heap while a card is in use and rewritten on close/flush/delete/mkdir. Limits: a
 * VMU has 200 blocks of 512 B (~100 KiB minus header 640 B + dir/FAT); max 12 entries, depth 2. Free space is
 * reported in 1 KiB clusters (free 512 B blocks / 2). Card type is always 2 (PS2); format flag 1 when readable. */
#include "dc_sifrpc.h"
#include <dc/maple.h>
#include <dc/vmu_pkg.h>
#include <dc/vmufs.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAXE 12
#define NAMELEN 40
#define VMUNAME "SONICUNL"
#define MAGIC 0x534C4E55u
#define HDR_BYTES 640   /* vmu_pkg header (128) + 1 icon (512) */

#define R_CHANGED (-1)
#define R_NOFORMAT (-2)
#define R_FULL (-3)
#define R_NOENTRY (-4)
#define R_DENIED (-5)
#define R_NOTEMPTY (-6)
#define R_UPLIMIT (-7)
#define R_NOCARD (-10)

typedef struct { char name[NAMELEN]; uint32_t size; uint32_t isdir; uint8_t *data; } ent_t;
typedef struct { int loaded, dirty, seen, nent; uint32_t pos; ent_t e[MAXE]; char cwd[NAMELEN]; } card_t;
static card_t card[2];
static struct { int used, port, idx; uint32_t pos, flags; } fdt[3];

static uint32_t rd32(const void *s, int o) { return *(const uint32_t *)((const char *)s + o); }
static void wr32(void *s, int o, uint32_t v) { *(uint32_t *)((char *)s + o) = v; }
static void *ptr(uint32_t a) { return (void *)(uintptr_t)a; }

static maple_device_t *dev(int port, int slot) {
    maple_device_t *d;
    if (port < 0 || port > 1 || slot != 0) return 0;
    d = maple_enum_dev(port, 1);
    return d && d->valid && (d->info.functions & MAPLE_FUNC_MEMCARD) ? d : 0;
}

static void unload(card_t *c) {
    for (int i = 0; i < c->nent; i++) { free(c->e[i].data); c->e[i].data = 0; }
    c->nent = 0; c->loaded = 0; c->dirty = 0;
}
static int nopen(int port) { int n = 0; for (int i = 0; i < 3; i++) n += fdt[i].used && fdt[i].port == port; return n; }

/* container (de)serialisation */
static int load(int port, maple_device_t *d) {
    card_t *c = &card[port];
    void *buf = 0; int sz = 0; vmu_pkg_t pkg;
    if (c->loaded) return 0;
    c->nent = 0;
    if (vmufs_read(d, VMUNAME, &buf, &sz) == 0) {
        const uint8_t *p;
        if (vmu_pkg_parse(buf, (size_t)sz, &pkg) == 0 && pkg.data_len >= 8 && rd32(pkg.data, 0) == MAGIC) {
            uint32_t n = rd32(pkg.data, 4), off;
            p = pkg.data;
            if (n > MAXE) n = MAXE;
            off = 8 + n * 48;
            for (uint32_t i = 0; i < n; i++) {
                ent_t *e = &c->e[i];
                memcpy(e->name, p + 8 + i * 48, NAMELEN); e->name[NAMELEN - 1] = 0;
                e->size = rd32(p, 8 + i * 48 + 40); e->isdir = rd32(p, 8 + i * 48 + 44);
                e->data = 0;
                if (!e->isdir) {
                    if (off + e->size > pkg.data_len) e->size = 0;
                    e->data = malloc(e->size ? e->size : 1);
                    if (e->data && e->size) memcpy(e->data, p + off, e->size); else e->size = 0;
                    off += e->size;
                }
                c->nent++;
            }
        }
        free(buf);
    }
    c->loaded = 1; c->dirty = 0;
    return 0;
}

static void make_icon(uint8_t *ic, uint16_t *pal) {   /* 32x32 4bpp: blue field, white frame */
    pal[0] = 0xF138; pal[1] = 0xFFFF; pal[2] = 0xF38F;
    for (int y = 0; y < 32; y++) for (int x = 0; x < 32; x += 2) {
        int a = (x == 0 || y == 0 || y == 31) ? 1 : ((y > 8 && y < 24 && x > 8 && x < 22) ? 2 : 0);
        int b = (x == 30 || y == 0 || y == 31) ? 1 : ((y > 8 && y < 24 && x + 1 > 8 && x + 1 < 22) ? 2 : 0);
        ic[y * 16 + x / 2] = (uint8_t)(a << 4 | b);
    }
}

static uint32_t payload_bytes(const card_t *c) {
    uint32_t n = 8 + (uint32_t)c->nent * 48;
    for (int i = 0; i < c->nent; i++) n += c->e[i].size;
    return n;
}
static int need_blocks(const card_t *c) { return (int)((HDR_BYTES + payload_bytes(c) + 511) / 512); }

static int existing_blocks(maple_device_t *d) {
    vmu_dir_t *dir = 0; int cnt = 0, r = 0;
    if (vmufs_readdir(d, &dir, &cnt) == 0) {
        for (int i = 0; i < cnt; i++) if (!strncmp(dir[i].filename, VMUNAME, 12)) r = dir[i].filesize;
        free(dir);
    }
    return r;
}

static int store(int port, maple_device_t *d) {
    card_t *c = &card[port];
    vmu_pkg_t pkg; uint8_t *out = 0, *pl, icon[512]; int osz = 0, rc; uint32_t off;
    if (!c->nent) { vmufs_delete(d, VMUNAME); c->dirty = 0; return 0; }
    pl = malloc(payload_bytes(c));
    if (!pl) return R_FULL;
    wr32(pl, 0, MAGIC); wr32(pl, 4, (uint32_t)c->nent);
    off = 8 + (uint32_t)c->nent * 48;
    for (int i = 0; i < c->nent; i++) {
        ent_t *e = &c->e[i];
        memcpy(pl + 8 + i * 48, e->name, NAMELEN);
        wr32(pl, 8 + i * 48 + 40, e->size); wr32(pl, 8 + i * 48 + 44, e->isdir);
        if (e->size) { memcpy(pl + off, e->data, e->size); off += e->size; }
    }
    memset(&pkg, 0, sizeof pkg);
    strcpy(pkg.desc_short, "Sonic Unleashed"); strcpy(pkg.desc_long, "Sonic Unleashed Save Data");
    strcpy(pkg.app_id, "SonicUnleashed");
    pkg.icon_cnt = 1; pkg.icon_data = icon; pkg.eyecatch_type = VMUPKG_EC_NONE;
    pkg.data_len = (int)off; pkg.data = pl;
    make_icon(icon, pkg.icon_pal);
    rc = vmu_pkg_build(&pkg, &out, &osz);
    free(pl);
    if (rc < 0) return R_FULL;
    rc = vmufs_write(d, VMUNAME, out, osz, VMUFS_OVERWRITE);
    free(out);
    if (rc < 0) return R_FULL;
    c->dirty = 0;
    return 0;
}

/* name handling: "/A/B", "A/B", relative to cwd; returns path without leading '/' */
static void resolve(const card_t *c, const char *n, char *out, int *wild) {
    char t[NAMELEN * 2 + 2]; size_t l;
    if (*n == '/' || *n == '\\') { n++; t[0] = 0; }
    else { strncpy(t, c->cwd, NAMELEN); t[NAMELEN] = 0; if (t[0]) strcat(t, "/"); }
    l = strlen(t); strncat(t, n, sizeof t - l - 1);
    for (char *p = t; *p; p++) if (*p == '\\') *p = '/';
    l = strlen(t); while (l && t[l - 1] == '/') t[--l] = 0;
    *wild = strpbrk(t, "*?") != 0;
    strncpy(out, t, NAMELEN * 2); out[NAMELEN * 2] = 0;
}
static int glob(const char *p, const char *s) {
    if (!*p) return !*s;
    if (*p == '*') return glob(p + 1, s) || (*s && glob(p, s + 1));
    return *s && (*p == '?' || *p == *s) && glob(p + 1, s + 1);
}
static int find(card_t *c, const char *path) {
    for (int i = 0; i < c->nent; i++) if (!strcmp(c->e[i].name, path)) return i;
    return -1;
}
/* parent dir of path must exist (root has none) */
static int parent_ok(card_t *c, const char *path) {
    const char *s = strrchr(path, '/'); char par[NAMELEN * 2 + 1];
    if (!s) return 1;
    memcpy(par, path, (size_t)(s - path)); par[s - path] = 0;
    int i = find(c, par);
    return i >= 0 && c->e[i].isdir;
}
static int add(card_t *c, const char *path, int isdir) {
    if (c->nent >= MAXE || strlen(path) >= NAMELEN) return R_FULL;
    ent_t *e = &c->e[c->nent];
    memset(e, 0, sizeof *e); strcpy(e->name, path); e->isdir = (uint32_t)isdir;
    return c->nent++;
}
static void remove_ent(card_t *c, int i) {
    free(c->e[i].data);
    for (int k = i; k < c->nent - 1; k++) c->e[k] = c->e[k + 1];
    c->nent--;
    for (int k = 0; k < 3; k++) if (fdt[k].used && fdt[k].port == (int)(c - card)) {
        if (fdt[k].idx == i) fdt[k].used = 0; else if (fdt[k].idx > i) fdt[k].idx--;
    }
}

static void stamp(uint8_t *t) {   /* sceMcStDateTime: resv, sec, min, hour, day, month, year(u16) */
    time_t now = time(0); struct tm *tm = gmtime(&now);
    t[0] = 0; t[1] = (uint8_t)tm->tm_sec; t[2] = (uint8_t)tm->tm_min; t[3] = (uint8_t)tm->tm_hour;
    t[4] = (uint8_t)tm->tm_mday; t[5] = (uint8_t)(tm->tm_mon + 1); *(uint16_t *)(t + 6) = (uint16_t)(tm->tm_year + 1900);
}
static void tbl(uint8_t *t, const char *name, uint32_t size, int isdir) {   /* sceMcTblGetDir, 64 bytes */
    memset(t, 0, 64);
    stamp(t); stamp(t + 0x18);
    *(uint32_t *)(t + 8) = size;
    *(uint16_t *)(t + 0xC) = isdir ? 0x8427 : 0x8497;
    strncpy((char *)t + 0x20, name, 31);
}

static int getdir(card_t *c, const char *name, uint32_t mode, uint32_t maxent, uint8_t *table) {
    char path[NAMELEN * 2 + 1], dir[NAMELEN * 2 + 1], *pat; int wild, n = 0; uint32_t skip, idx = 0;
    resolve(c, name, path, &wild);
    pat = strrchr(path, '/');
    if (pat) { memcpy(dir, path, (size_t)(pat - path)); dir[pat - path] = 0; pat++; } else { dir[0] = 0; pat = path; }
    if (dir[0]) { int i = find(c, dir); if (i < 0 || !c->e[i].isdir) return R_NOENTRY; }
    skip = mode ? c->pos : 0;
    for (int pass = 0; pass < 2 + c->nent; pass++) {
        const char *nm; uint32_t size = 0; int isdir = 1;
        if (pass < 2) nm = pass ? ".." : ".";
        else {
            ent_t *e = &c->e[pass - 2]; const char *s = strrchr(e->name, '/');
            if (dir[0] ? (strncmp(e->name, dir, strlen(dir)) || e->name[strlen(dir)] != '/') : (s != 0)) continue;
            nm = s ? s + 1 : e->name; size = e->isdir ? 0 : e->size; isdir = (int)e->isdir;
        }
        if (!glob(pat, nm)) continue;
        if (idx++ < skip) continue;
        if ((uint32_t)n >= maxent) break;
        tbl(table + n * 64, nm, size, isdir); n++;
    }
    c->pos = skip + (uint32_t)n;
    return n;
}

static int do_open(int port, card_t *c, maple_device_t *d, const char *name, uint32_t flags) {
    char path[NAMELEN * 2 + 1]; int wild, i, fd;
    (void)d;
    resolve(c, name, path, &wild);
    if (!path[0] || wild) return R_NOENTRY;
    i = find(c, path);
    if (flags & 0x40) {   /* mkdir */
        if (i >= 0) return R_DENIED;
        if (strchr(path, '/') || (i = add(c, path, 1)) < 0) return i < 0 ? i : R_NOENTRY;
        c->dirty = 1; return store(port, d);
    }
    if (i < 0) {
        if (!(flags & 0x200) || !parent_ok(c, path)) return R_NOENTRY;
        if ((i = add(c, path, 0)) < 0) return i;
        c->dirty = 1;
    } else if (c->e[i].isdir) return R_DENIED;
    else if ((flags & 0x400) && (flags & 2)) { free(c->e[i].data); c->e[i].data = 0; c->e[i].size = 0; c->dirty = 1; }
    for (fd = 0; fd < 3; fd++) if (!fdt[fd].used) break;
    if (fd == 3) return R_UPLIMIT;
    fdt[fd].used = 1; fdt[fd].port = port; fdt[fd].idx = i; fdt[fd].pos = 0; fdt[fd].flags = flags;
    return fd;
}

static void mc_rpc(uint32_t fno, void *send, uint32_t ssize, void *recv, uint32_t rsize) {
    int res = 0, port, slot; maple_device_t *d = 0; card_t *c;
    (void)ssize;
    if (fno == 0xFE) {   /* Init: libmc requires mcserv >= 0x20A, mcman >= 0x20E */
        wr32(recv, 0, 0); if (rsize >= 12) { wr32(recv, 4, 0x20C); wr32(recv, 8, 0x210); }
        return;
    }
    if (fno == 3 || fno == 4 || fno == 5 || fno == 6 || fno == 0xA) {   /* fd based */
        uint32_t fd = rd32(send, 0);
        if (fd > 2 || !fdt[fd].used) { wr32(recv, 0, (uint32_t)R_DENIED); return; }
        port = fdt[fd].port; c = &card[port]; d = dev(port, 0);
        if (!d) { fdt[fd].used = 0; wr32(recv, 0, (uint32_t)R_NOCARD); return; }
        ent_t *e = &c->e[fdt[fd].idx];
        if (fno == 3 || fno == 0xA) {
            if (c->dirty) res = store(port, d);
            if (fno == 3) { fdt[fd].used = 0; if (!nopen(port) && !c->dirty) unload(c); }
        } else if (fno == 4) {
            int32_t off = (int32_t)rd32(send, 0x10); uint32_t org = rd32(send, 0x14);
            int64_t np = org == 0 ? off : org == 1 ? (int64_t)fdt[fd].pos + off : (int64_t)e->size + off;
            if (np < 0) np = 0;
            if (np > (int64_t)e->size) np = e->size;
            fdt[fd].pos = (uint32_t)np; res = (int)np;
        } else if (fno == 5) {
            uint32_t n = rd32(send, 0xC), dst = rd32(send, 0x18);
            if (!(fdt[fd].flags & 1)) res = R_DENIED;
            else {
                if (fdt[fd].pos >= e->size) n = 0; else if (n > e->size - fdt[fd].pos) n = e->size - fdt[fd].pos;
                if (n) memcpy(ptr(dst), e->data + fdt[fd].pos, n);   /* head/tail scratch (send+0x1C) stays zeroed */
                fdt[fd].pos += n; res = (int)n;
            }
        } else {   /* write: inline head (send+0x20, len +0x14) then tail from EE ptr +0x18, len +0xC */
            uint32_t hn = rd32(send, 0x14), tn = rd32(send, 0xC), tp = rd32(send, 0x18), tot = hn + tn;
            if (!(fdt[fd].flags & 2)) res = R_DENIED;
            else if (fdt[fd].pos + tot > e->size) {
                uint32_t old = e->size; uint8_t *nd; int ob = existing_blocks(d);
                e->size = fdt[fd].pos + tot;   /* capacity check before commit */
                if (need_blocks(c) * 512 > ob * 512 + vmufs_free_blocks(d) * 512) { e->size = old; res = R_FULL; }
                else if (!(nd = realloc(e->data, e->size))) { e->size = old; res = R_FULL; }
                else { memset(nd + old, 0, e->size - old); e->data = nd; }
            }
            if (!res) {
                if (hn) memcpy(e->data + fdt[fd].pos, (const char *)send + 0x20, hn);
                if (tn) memcpy(e->data + fdt[fd].pos + hn, ptr(tp), tn);
                fdt[fd].pos += tot; c->dirty = 1; res = (int)tot;
            }
        }
        wr32(recv, 0, (uint32_t)res);
        return;
    }
    if (fno == 0x14 || fno == 0x15 || fno == 0x35) { wr32(recv, 0, fno == 0x35 ? 0x210 : 0); return; }
    port = (int)rd32(send, 0); slot = (int)rd32(send, 4);
    if (fno == 1) {   /* GetInfo(port, slot): scratch = send+0x1C: +0 type, +4 free clusters, +0x90 format */
        uint32_t *sc = ptr(rd32(send, 0x1C)); int fb;
        d = dev(port, slot);
        if (!d) { if (sc) { sc[0] = 0; sc[1] = 0; sc[0x90 / 4] = 0; } wr32(recv, 0, (uint32_t)R_NOCARD); return; }
        fb = vmufs_free_blocks(d);
        if (sc) { sc[0] = 2; sc[1] = fb > 0 ? (uint32_t)fb / 2 : 0; sc[0x90 / 4] = fb >= 0; }
        res = fb < 0 ? R_NOFORMAT : card[port].seen ? 0 : R_CHANGED;
        card[port].seen = 1;
        wr32(recv, 0, (uint32_t)res);
        return;
    }
    d = dev(port, slot);
    if (!d) { wr32(recv, 0, (uint32_t)R_NOCARD); return; }
    c = &card[port];
    if (load(port, d) < 0) { wr32(recv, 0, (uint32_t)R_NOFORMAT); return; }
    {
        const char *name = (const char *)send + 0x14; char path[NAMELEN * 2 + 1]; int wild, i;
        switch (fno) {
        case 2: res = do_open(port, c, d, name, rd32(send, 8)); break;
        case 0xC: {   /* Chdir: old cwd -> send+0x10 buffer */
            char *old = ptr(rd32(send, 0x10)); int ok = 1;
            resolve(c, name, path, &wild);
            if (path[0] && ((i = find(c, path)) < 0 || !c->e[i].isdir)) ok = 0;
            if (ok) { if (old) { strncpy(old, "/", 2); strncat(old, c->cwd, NAMELEN); } memset(c->cwd, 0, NAMELEN); memcpy(c->cwd, path, strnlen(path, NAMELEN - 1)); }
            else res = R_NOENTRY;
            break; }
        case 0xD: res = getdir(c, name, rd32(send, 8), rd32(send, 0xC), ptr(rd32(send, 0x10))); break;
        case 0xE:
            if (rd32(send, 8) == 0x10) {   /* Rename(old = name, new = 32 B string at +0x10 ptr) */
                const char *nn = (const char *)ptr(rd32(send, 0x10)); size_t ol;
                char np[NAMELEN * 2 + 2], *s;
                resolve(c, name, path, &wild);
                if ((i = find(c, path)) < 0) { res = R_NOENTRY; break; }
                strcpy(np, path); s = strrchr(np, '/'); s = s ? s + 1 : np; *s = 0;
                strncat(np, nn, 31);
                if (strlen(np) >= NAMELEN) { res = R_DENIED; break; }
                if (find(c, np) >= 0) { res = R_DENIED; break; }
                ol = strlen(path);
                for (int k = 0; k < c->nent; k++) {
                    char *en = c->e[k].name; char tmp[NAMELEN * 2 + 2];
                    if (k == i) { strcpy(en, np); continue; }
                    if (c->e[i].isdir && !strncmp(en, path, ol) && en[ol] == '/') {
                        strcpy(tmp, np); strncat(tmp, en + ol, NAMELEN); tmp[NAMELEN - 1] = 0; strcpy(en, tmp);
                    }
                }
                c->dirty = 1; res = store(port, d);
            }   /* SetFileInfo: attributes/times are not stored on VMU -> success */
            break;
        case 0xF:
            resolve(c, name, path, &wild);
            if ((i = find(c, path)) < 0) { res = R_NOENTRY; break; }
            if (c->e[i].isdir) {
                size_t l = strlen(path);
                for (int k = 0; k < c->nent; k++) if (!strncmp(c->e[k].name, path, l) && c->e[k].name[l] == '/') res = R_NOTEMPTY;
                if (res) break;
            }
            remove_ent(c, i); c->dirty = 1; res = store(port, d);
            break;
        case 0x10: case 0x11:   /* Format/Unformat: only this game's container is erased, other VMU files stay */
            unload(c); c->loaded = 1; vmufs_delete(d, VMUNAME); break;
        case 0x12: res = vmufs_free_blocks(d) / 2; break;
        default: res = 0; break;
        }
    }
    if (!nopen(port) && !c->dirty && fno != 0xC) unload(c);   /* free heap cache; cwd persists */
    wr32(recv, 0, (uint32_t)res);
}

void dc_rpc_mc_init(void) { dc_sifrpc_register(0x80000400u, mc_rpc, "mcserv"); }
