/* Crash-safe VMU filesystem layer: see vmu_fs.h for the layout and the write-ordering contract. */
#include "vmu_fs.h"
#include "vmu_util.h"
#include <string.h>

#define FAT_FREE 0xFFFCu
#define FAT_END 0xFFFAu
#define ROOT_BLK 255

static int bread(vfs_t *v, int b, uint8_t *buf) { v->nreads++; return v->bread(v->ctx, b, buf) ? VFS_EIO : VFS_OK; }
static int bwrite(vfs_t *v, int b, const uint8_t *buf) { v->nwrites++; return v->bwrite(v->ctx, b, buf) ? VFS_EIO : VFS_OK; }

static uint8_t *dirent(vfs_t *v, int i) { return v->dir + i * 32; }
static const uint8_t *cdirent(const vfs_t *v, int i) { return v->dir + i * 32; }
static int ndirent(const vfs_t *v) { return v->dir_blocks * VFS_ENT_PER_BLK; }

int vfs_mount(vfs_t *v) {
    uint8_t b[VFS_BLK];
    v->mounted = 0;
    if (bread(v, ROOT_BLK, v->root)) return VFS_EIO;
    for (int i = 0; i < 16; i++) if (v->root[i] != 0x55) return VFS_ENOFMT;
    v->fat_loc = vmu_rd16(v->root + 0x46);
    v->dir_loc = vmu_rd16(v->root + 0x4A);
    v->dir_blocks = vmu_rd16(v->root + 0x4C);
    v->user_blocks = vmu_rd16(v->root + 0x50);
    if (vmu_rd16(v->root + 0x48) != 1 || v->fat_loc > 255 || v->dir_loc > 255 || v->dir_blocks < 1 ||
        v->dir_blocks > VFS_MAXDIRBLK || v->user_blocks < 1 || v->user_blocks > 241 ||
        v->dir_loc - v->dir_blocks + 1 < v->user_blocks || v->fat_loc < v->user_blocks)
        return VFS_ENOFMT;
    if (bread(v, v->fat_loc, b)) return VFS_EIO;
    for (int i = 0; i < 256; i++) v->fat[i] = vmu_rd16(b + 2 * i);
    for (int k = 0; k < v->dir_blocks; k++) if (bread(v, v->dir_loc - k, v->dir + k * VFS_BLK)) return VFS_EIO;
    v->mounted = 1;
    return VFS_OK;
}

void vfs_unmount(vfs_t *v) { v->mounted = 0; }

static void ent_of(const vfs_t *v, int i, vfs_ent_t *e) {
    const uint8_t *d = cdirent(v, i);
    memcpy(e->name, d + 4, 12); e->name[12] = 0;
    for (int k = 11; k >= 0 && (e->name[k] == ' ' || e->name[k] == 0); k--) e->name[k] = 0;
    e->type = d[0]; e->first = vmu_rd16(d + 2); e->blocks = vmu_rd16(d + 0x18); e->hdroff = vmu_rd16(d + 0x1A);
    e->index = i;
}

int vfs_list(const vfs_t *v, vfs_ent_t *out, int max) {
    int n = 0;
    if (!v->mounted) return 0;
    for (int i = 0; i < ndirent(v) && n < max; i++) if (cdirent(v, i)[0]) ent_of(v, i, &out[n++]);
    return n;
}

static int name_eq(const uint8_t *d, const char *name) {
    char t[12]; size_t l = strlen(name);
    if (l > 12) return 0;
    memset(t, 0, 12); memcpy(t, name, l);
    for (int k = 0; k < 12; k++) {
        char c = (char)d[4 + k];
        if (c == ' ' && k >= (int)l) c = 0;   /* tolerate space padding */
        if (c != t[k]) return 0;
    }
    return 1;
}

int vfs_find(const vfs_t *v, const char *name, vfs_ent_t *e) {
    if (!v->mounted) return VFS_EIO;
    for (int i = 0; i < ndirent(v); i++) if (cdirent(v, i)[0] && name_eq(cdirent(v, i), name)) { if (e) ent_of(v, i, e); return VFS_OK; }
    return VFS_ENOENT;
}

/* Follow a chain of exactly n blocks from first; fills blk[] (may be NULL). VFS_ECORRUPT on range/cycle/length. */
static int chain(const vfs_t *v, int first, int n, uint16_t *blk) {
    uint8_t seen[256];
    int b = first;
    memset(seen, 0, sizeof seen);
    for (int i = 0; i < n; i++) {
        if (b < 0 || b > 255 || seen[b]) return VFS_ECORRUPT;
        seen[b] = 1;
        if (blk) blk[i] = (uint16_t)b;
        b = v->fat[b];
        if (i == n - 1) return b == FAT_END ? VFS_OK : VFS_ECORRUPT;
        if (b == FAT_END || b == FAT_FREE) return VFS_ECORRUPT;
    }
    return VFS_ECORRUPT;
}

int vfs_read(vfs_t *v, const vfs_ent_t *e, uint8_t *out, int cap) {
    uint16_t blk[256];
    if (!v->mounted) return VFS_EIO;
    if (e->blocks < 1 || e->blocks > 255 || e->blocks * VFS_BLK > cap) return VFS_ECORRUPT;
    if (chain(v, e->first, e->blocks, blk)) return VFS_ECORRUPT;
    for (int i = 0; i < e->blocks; i++) if (bread(v, blk[i], out + i * VFS_BLK)) return VFS_EIO;
    return VFS_OK;
}

/* reach[b] = 1 for every block reachable from a directory entry. Returns 0 if every chain is valid, else -1
 * (then nothing may be treated as leaked: a damaged chain might still own blocks). */
static int reachable(const vfs_t *v, uint8_t *reach) {
    uint16_t blk[256];
    int ok = 0;
    memset(reach, 0, 256);
    for (int i = 0; i < ndirent(v); i++) {
        const uint8_t *d = cdirent(v, i);
        int n = vmu_rd16(d + 0x18);
        if (!d[0]) continue;
        if (n < 1 || n > 255 || chain(v, vmu_rd16(d + 2), n, blk)) { ok = -1; continue; }
        for (int k = 0; k < n; k++) reach[blk[k]] = 1;
    }
    return ok;
}

static int leaked_map(const vfs_t *v, uint8_t *leak) {
    uint8_t reach[256];
    int n = 0;
    memset(leak, 0, v->user_blocks);
    if (reachable(v, reach)) return 0;
    for (int b = 0; b < v->user_blocks; b++)
        if (v->fat[b] != FAT_FREE && !reach[b]) { leak[b] = 1; n++; }
    return n;
}

int vfs_leaked(const vfs_t *v) { uint8_t l[256]; return v->mounted ? leaked_map(v, l) : 0; }

int vfs_free_blocks(const vfs_t *v) {
    uint8_t l[256];
    int n = 0;
    if (!v->mounted) return 0;
    leaked_map(v, l);
    for (int b = 0; b < v->user_blocks; b++) n += v->fat[b] == FAT_FREE || l[b];
    return n;
}

static int write_fat(vfs_t *v, const uint16_t *fat) {
    uint8_t b[VFS_BLK];
    for (int i = 0; i < 256; i++) vmu_wr16(b + 2 * i, fat[i]);
    return bwrite(v, v->fat_loc, b);
}

int vfs_create(vfs_t *v, const char *name, const uint8_t *data, int nblocks, const uint8_t *time8) {
    uint8_t leak[256], ent[32], blkbuf[VFS_BLK];
    uint16_t fat[256], blk[256];
    int slot = -1, got = 0, rc;
    size_t l = strlen(name);
    if (!v->mounted) return VFS_EIO;
    if (l < 1 || l > 12 || nblocks < 1 || nblocks > v->user_blocks) return VFS_EFULL;
    if (vfs_find(v, name, 0) == VFS_OK) return VFS_EEXIST;
    for (int i = 0; i < ndirent(v); i++) if (!cdirent(v, i)[0]) { slot = i; break; }
    if (slot < 0) return VFS_EDIRFULL;
    leaked_map(v, leak);
    for (int b = v->user_blocks - 1; b >= 0 && got < nblocks; b--)   /* data files: top down (BIOS convention) */
        if (v->fat[b] == FAT_FREE || leak[b]) blk[got++] = (uint16_t)b;
    if (got < nblocks) return VFS_EFULL;
    /* 1. data into unreferenced blocks */
    for (int i = 0; i < nblocks; i++) if ((rc = bwrite(v, blk[i], data + i * VFS_BLK))) { v->mounted = 0; return rc; }
    /* 2. FAT: reclaim leaks, link the new chain (existing chains are unchanged in every 128-byte phase) */
    memcpy(fat, v->fat, sizeof fat);
    for (int b = 0; b < v->user_blocks; b++) if (leak[b]) fat[b] = FAT_FREE;
    for (int i = 0; i < nblocks; i++) fat[blk[i]] = i == nblocks - 1 ? FAT_END : blk[i + 1];
    if ((rc = write_fat(v, fat))) { v->mounted = 0; return rc; }
    memcpy(v->fat, fat, sizeof fat);
    /* 3. the single directory block holding the new entry: the commit point */
    memset(ent, 0, 32);
    ent[0] = 0x33; ent[1] = 0x00; vmu_wr16(ent + 2, blk[0]);
    memset(ent + 4, 0, 12); memcpy(ent + 4, name, l);
    if (time8) memcpy(ent + 0x10, time8, 8);
    vmu_wr16(ent + 0x18, (uint16_t)nblocks); vmu_wr16(ent + 0x1A, 0);
    memcpy(blkbuf, v->dir + (slot / VFS_ENT_PER_BLK) * VFS_BLK, VFS_BLK);
    memcpy(blkbuf + (slot % VFS_ENT_PER_BLK) * 32, ent, 32);
    if ((rc = bwrite(v, v->dir_loc - slot / VFS_ENT_PER_BLK, blkbuf))) { v->mounted = 0; return rc; }
    memcpy(dirent(v, slot), ent, 32);
    return VFS_OK;
}

int vfs_delete(vfs_t *v, const char *name) {
    vfs_ent_t e;
    uint8_t blkbuf[VFS_BLK];
    uint16_t fat[256], blk[256];
    int rc, valid;
    if (!v->mounted) return VFS_EIO;
    if (vfs_find(v, name, &e)) return VFS_ENOENT;
    valid = e.blocks >= 1 && e.blocks <= 255 && chain(v, e.first, e.blocks, blk) == VFS_OK;
    /* 1. directory entry cleared (the file is gone from here on) */
    memcpy(blkbuf, v->dir + (e.index / VFS_ENT_PER_BLK) * VFS_BLK, VFS_BLK);
    memset(blkbuf + (e.index % VFS_ENT_PER_BLK) * 32, 0, 32);
    if ((rc = bwrite(v, v->dir_loc - e.index / VFS_ENT_PER_BLK, blkbuf))) { v->mounted = 0; return rc; }
    memset(dirent(v, e.index), 0, 32);
    /* 2. free the chain. A damaged chain is left allocated (may share blocks with another file); a later create
     *    reclaims it once every remaining chain is valid. */
    if (!valid) return VFS_OK;
    memcpy(fat, v->fat, sizeof fat);
    for (int i = 0; i < e.blocks; i++) fat[blk[i]] = FAT_FREE;
    if ((rc = write_fat(v, fat))) { v->mounted = 0; return rc; }
    memcpy(v->fat, fat, sizeof fat);
    return VFS_OK;
}

int vfs_format(vfs_t *v, const uint8_t *time8) {
    uint8_t b[VFS_BLK];
    uint16_t fat[256];
    int rc;
    v->mounted = 0;
    memset(b, 0, VFS_BLK);
    for (int k = 0; k < 13; k++) if ((rc = bwrite(v, 253 - k, b))) return rc;
    for (int i = 0; i < 256; i++) fat[i] = FAT_FREE;
    for (int k = 0; k < 13; k++) fat[253 - k] = k == 12 ? FAT_END : (uint16_t)(252 - k);
    fat[254] = FAT_END; fat[255] = FAT_END;
    v->fat_loc = 254;
    if ((rc = write_fat(v, fat))) return rc;
    memset(b, 0, VFS_BLK);
    memset(b, 0x55, 16);
    if (time8) memcpy(b + 0x30, time8, 8);
    vmu_wr16(b + 0x46, 254); vmu_wr16(b + 0x48, 1); vmu_wr16(b + 0x4A, 253); vmu_wr16(b + 0x4C, 13);
    vmu_wr16(b + 0x4E, 0); vmu_wr16(b + 0x50, 200);
    if ((rc = bwrite(v, ROOT_BLK, b))) return rc;   /* root last: the card is "formatted" only when all is in place */
    return vfs_mount(v);
}
