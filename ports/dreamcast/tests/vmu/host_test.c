/* Host tests for the VMU save backend (src/vmu): LZ codec, crash-safe VMU filesystem, virtual PS2 memory card.
 * RAM block device with power-loss injection at every block write and 128-byte write phase.
 * Build/run: tests/vmu/run_host.sh */
#include "../../src/vmu/vmu_card.h"
#include "../../src/vmu/vmu_util.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int fails;
#define CHECK(c) do { if (!(c)) { fails++; printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #c); } } while (0)

/* ---------------- RAM VMU with power-loss injection */
typedef struct { uint8_t m[256][512]; long writes; long cut; int cut_phase; int dead; long reads; } ram_t;
static int r_read(void *ctx, int b, uint8_t *buf) { ram_t *r = ctx; if (r->dead) return -1; r->reads++; memcpy(buf, r->m[b], 512); return 0; }
static int r_write(void *ctx, int b, const uint8_t *buf) {
    ram_t *r = ctx;
    if (r->dead) return -1;
    if (r->cut >= 0 && r->writes == r->cut) {   /* power loss inside this block write: cut_phase phases land */
        memcpy(r->m[b], buf, (size_t)r->cut_phase * 128);
        r->dead = 1;
        return -1;
    }
    r->writes++;
    memcpy(r->m[b], buf, 512);
    return 0;
}

static ram_t *fresh_vmu(void) {   /* formatted 200-block VMU */
    ram_t *r = calloc(1, sizeof *r); vfs_t v; memset(&v, 0, sizeof v);
    r->cut = -1;
    v.bread = r_read; v.bwrite = r_write; v.ctx = r;
    if (vfs_format(&v, 0)) { printf("format failed\n"); exit(1); }
    r->writes = 0;
    return r;
}

static void bcd_now(uint8_t *t) { static const uint8_t x[8] = { 0x20, 0x26, 0x12, 0x07, 0x10, 0x30, 0x00, 0x00 }; memcpy(t, x, 8); }
static mcc_t *card_on(ram_t *r) {
    mcc_t *c = malloc(sizeof *c);
    mcc_init(c, r_read, r_write, r);
    c->now_bcd = bcd_now;
    return c;
}
static void card_free(mcc_t *c) { mcc_reset(c); free(c); }

/* ---------------- game-shaped data */
#define DATSZ 0x5490
#define ICOSZ 61888
#define SYSSZ 0x10
static void make_data(uint8_t *p, size_t n, unsigned seed, int random) {
    uint32_t x = seed * 2654435761u + 1;
    memset(p, 0, n);
    for (size_t i = 0; i < n; i++) {
        x = x * 1103515245u + 12345u;
        if (random) p[i] = (uint8_t)(x >> 16);
        else if (i < 2048) p[i] = (uint8_t)((i % 97 == 0) ? (x >> 16) : (i < 512 ? i * seed : 0));   /* sparse header */
        else if ((i & 63) < 6) p[i] = (uint8_t)(x >> 24);                                             /* records */
    }
}
static const char *dat_name(int slot, char *buf) { if (slot == 6) strcpy(buf, "BASLUS-21846SYS"); else sprintf(buf, "BASLUS-21846DAT%d", slot); return buf; }

static int io_open(mcc_t *c, const char *p, uint32_t fl) { return mcc_open(c, 1, p, fl); }
static int put(mcc_t *c, const char *p, uint32_t fl, const uint8_t *d, uint32_t n) {
    int fd = io_open(c, p, fl), rc;
    if (fd < 0) return fd;
    /* libmc writes in pieces (head/tail); emulate 2 KiB chunks */
    for (uint32_t o = 0; o < n; o += 2048) { uint32_t k = n - o < 2048 ? n - o : 2048; if ((rc = mcc_write(c, fd, d + o, k)) != (int)k) { mcc_close(c, 1, fd); return rc < 0 ? rc : -99; } }
    return mcc_close(c, 1, fd);
}
static int g_isys_random;   /* icon.sys bytes incompressible (worst-case size tests) */
/* New save: state machine 0x4F8020 order (mkdir, chdir, data, vew.ico, icon.sys last) */
static int game_save_new(mcc_t *c, int slot, const uint8_t *data, uint32_t n) {
    char dn[32], path[64]; static uint8_t ico[ICOSZ], isys[964]; int rc, t, f, fm;
    dat_name(slot, dn);
    if ((rc = mcc_getinfo(c, 1, &t, &f, &fm))) return rc;
    sprintf(path, "/%s", dn);
    if ((rc = mcc_open(c, 1, path, 0x40))) return rc;
    if ((rc = mcc_chdir(c, 1, path, 0))) return rc;
    if ((rc = put(c, dn, 0x202, data, n))) return rc;
    memset(ico, 0x5A, sizeof ico);
    if ((rc = put(c, "vew.ico", 0x202, ico, ICOSZ))) return rc;
    memset(isys, 0, sizeof isys); memcpy(isys, "PS2D", 4); isys[6] = (uint8_t)slot;
    if (g_isys_random) make_data(isys + 8, sizeof isys - 8, (unsigned)slot + 99, 1);
    return put(c, "icon.sys", 0x202, isys, 964);
}
/* Overwrite: state machine 0x4F7B10 (delete icon.sys, rewrite data WRONLY, icon.sys last) */
static int game_save_over(mcc_t *c, int slot, const uint8_t *data, uint32_t n) {
    char dn[32], path[64]; static uint8_t isys[964]; int rc, t, f, fm;
    dat_name(slot, dn);
    if ((rc = mcc_getinfo(c, 1, &t, &f, &fm))) return rc;
    sprintf(path, "/%s", dn);
    if ((rc = mcc_chdir(c, 1, path, 0))) return rc;
    if ((rc = mcc_delete(c, 1, "icon.sys"))) return rc;
    if ((rc = put(c, dn, 0x2, data, n))) return rc;
    memset(isys, 0, sizeof isys); memcpy(isys, "PS2D", 4); isys[6] = (uint8_t)slot;
    return put(c, "icon.sys", 0x202, isys, 964);
}
/* Load: t124 check (GetDir dir, chdir, GetDir icon.sys == 964) then read the data file. Returns 0 ok, 1 damaged,
 * 2 no save, <0 error. */
static int game_load(mcc_t *c, int slot, uint8_t *out, uint32_t n) {
    char dn[32], path[64]; uint8_t tab[64 * 10]; int rc, t, f, fm, fd, cnt;
    dat_name(slot, dn);
    if ((rc = mcc_getinfo(c, 1, &t, &f, &fm)) < 0) return rc;
    sprintf(path, "/%s", dn);
    if ((cnt = mcc_getdir(c, 1, path, 0, -1, 0)) < 0) return cnt;
    if (cnt == 0) return 2;
    if ((rc = mcc_chdir(c, 1, path, 0))) return rc;
    if ((cnt = mcc_getdir(c, 1, "icon.sys", 0, 10, tab)) < 0) return cnt;
    if (cnt != 1 || vmu_rd32(tab + 0x10) != 964) return 1;
    if ((fd = mcc_open(c, 1, dn, 1)) < 0) return fd;
    rc = mcc_read(c, fd, out, n);
    mcc_close(c, 1, fd);
    return rc == (int)n ? 0 : -98;
}

static void fs_consistent(ram_t *r, const char *what) {   /* every chain valid, no block in two chains */
    vfs_t v; vfs_ent_t e[208]; uint8_t own[256]; int n;
    memset(&v, 0, sizeof v); v.bread = r_read; v.bwrite = r_write; v.ctx = r;
    int dead = r->dead; r->dead = 0;
    CHECK(vfs_mount(&v) == 0);
    n = vfs_list(&v, e, 208);
    memset(own, 0, sizeof own);
    for (int i = 0; i < n; i++) {
        int b = e[i].first;
        for (int k = 0; k < e[i].blocks; k++) {
            if (b < 0 || b >= 200 || own[b]) { fails++; printf("FAIL fs (%s): %s chain bad at %d\n", what, e[i].name, b); break; }
            own[b] = 1;
            b = v.fat[b];
        }
    }
    r->dead = dead;
}

/* ---------------- tests */
static void test_lz(void) {
    static uint8_t in[70000], z[VMU_LZ_BOUND(70000)], out[70000];
    for (int mode = 0; mode < 4; mode++) for (size_t n = 0; n < 70000; n = n * 3 + 17) {
        size_t zl;
        if (mode == 0) memset(in, 0, n); else if (mode == 1) make_data(in, n, 7, 0); else if (mode == 2) make_data(in, n, 3, 1);
        else for (size_t i = 0; i < n; i++) in[i] = (uint8_t)("abcab"[i % 5] + (i / 1000));
        zl = vmu_lz_compress(in, n, z, sizeof z);
        if (n >= 256 && mode != 2) CHECK(zl > 0 && zl < n);
        if (zl) { memset(out, 0xEE, n); CHECK(vmu_lz_decompress(z, zl, out, n) == 0); CHECK(!memcmp(in, out, n)); }
    }
    /* malformed streams never write out of bounds and fail cleanly */
    for (int t = 0; t < 2000; t++) {
        uint8_t g[64]; for (int i = 0; i < 64; i++) g[i] = (uint8_t)(rand() >> 3);
        (void)vmu_lz_decompress(g, (size_t)(t % 64), out, 300);
    }
    CHECK(vmu_crc32(0, "123456789", 9) == 0xCBF43926u);
    CHECK(vmu_crc16(0, "123456789", 9) == 0x31C3u);
}

static void test_roundtrip(void) {
    ram_t *r = fresh_vmu(); mcc_t *c = card_on(r);
    static uint8_t a[DATSZ], b[DATSZ], o[DATSZ];
    int t, f, fm;
    make_data(a, DATSZ, 1, 0); make_data(b, DATSZ, 2, 0);
    CHECK(mcc_getinfo(c, 1, &t, &f, &fm) == 0 && t == 2 && fm == 1);
    CHECK(f >= MCC_PS2_SLOT_CLUSTERS);
    CHECK(game_load(c, 0, o, DATSZ) == 2);
    CHECK(game_save_new(c, 0, a, DATSZ) == 0);
    CHECK(c->commits == 1);   /* one VMU commit per save (icon.sys close), not one per file */
    card_free(c);
    /* restart: new card object on the same VMU */
    c = card_on(r);
    CHECK(game_load(c, 0, o, DATSZ) == 0 && !memcmp(o, a, DATSZ));
    {   /* the directory holds data, vew.ico (virtual, size kept), icon.sys */
        uint8_t tab[64 * 10]; int n = mcc_getdir(c, 1, "*", 0, 10, tab);
        CHECK(n == 5);
        for (int i = 0; i < n; i++) if (!strcmp((char *)tab + i * 64 + 0x20, "vew.ico")) CHECK(vmu_rd32(tab + i * 64 + 0x10) == ICOSZ);
    }
    CHECK(game_save_over(c, 0, b, DATSZ) == 0);
    card_free(c);
    c = card_on(r);
    CHECK(game_load(c, 0, o, DATSZ) == 0 && !memcmp(o, b, DATSZ));
    {   /* exactly one VMU copy remains */
        vfs_ent_t e[208]; int n = vfs_list(&c->vfs, e, 208), k = 0;
        for (int i = 0; i < n; i++) k += !strncmp(e[i].name, "SONICULDAT0", 11);
        CHECK(k == 1);
        CHECK(vfs_leaked(&c->vfs) == 0);
    }
    fs_consistent(r, "roundtrip");
    card_free(c); free(r);
}

static void test_slots_and_delete(void) {
    ram_t *r = fresh_vmu(); mcc_t *c = card_on(r);
    static uint8_t d[7][DATSZ], o[DATSZ];
    int t, f0, f, fm, freeb0;
    vfs_mount(&c->vfs); freeb0 = vfs_free_blocks(&c->vfs); vfs_unmount(&c->vfs);
    for (int s = 0; s < 7; s++) make_data(d[s], s == 6 ? SYSSZ : DATSZ, (unsigned)s + 10, 0);
    CHECK(mcc_getinfo(c, 1, &t, &f0, &fm) == 0);
    for (int s = 0; s < 7; s++) CHECK(game_save_new(c, s, d[s], s == 6 ? SYSSZ : DATSZ) == 0);
    CHECK(mcc_getinfo(c, 1, &t, &f, &fm) == 0);
    printf("  7 directories saved: %d VMU blocks used (of %d), PS2 free clusters %d -> %d\n",
           freeb0 - vfs_free_blocks(&c->vfs), freeb0, f0, f);
    card_free(c); c = card_on(r);
    for (int s = 0; s < 6; s++) { CHECK(game_load(c, s, o, DATSZ) == 0); CHECK(!memcmp(o, d[s], DATSZ)); }
    /* list the root: 7 directories */
    CHECK(mcc_getdir(c, 1, "/*", 0, -1, 0) == 7);
    {   /* GetDir continuation: 3 + 3 + 1 */
        uint8_t tab[64 * 3]; int a = mcc_getdir(c, 1, "/*", 0, 3, tab), b = mcc_getdir(c, 1, "/*", 1, 3, tab), e = mcc_getdir(c, 1, "/*", 1, 3, tab);
        CHECK(a == 3 && b == 3 && e == 1);
    }
    /* delete slot 3: t126 order (icon.sys first, every file, then the directory) */
    {
        uint8_t tab[64 * 10]; int n;
        CHECK(mcc_chdir(c, 1, "/BASLUS-21846DAT3", 0) == 0);
        CHECK(mcc_delete(c, 1, "icon.sys") == 0);
        n = mcc_getdir(c, 1, "*", 0, 10, tab);
        for (int i = 0; i < n; i++) { const char *nm = (char *)tab + i * 64 + 0x20; if (strcmp(nm, ".") && strcmp(nm, "..")) CHECK(mcc_delete(c, 1, nm) == 0); }
        CHECK(mcc_delete(c, 1, "/BASLUS-21846DAT3") == 0);
    }
    card_free(c); c = card_on(r);
    CHECK(game_load(c, 3, o, DATSZ) == 2);
    CHECK(game_load(c, 4, o, DATSZ) == 0 && !memcmp(o, d[4], DATSZ));
    CHECK(mcc_delete(c, 1, "/BASLUS-21846DAT4") == MC_NOTEMPTY);
    fs_consistent(r, "slots");
    card_free(c); free(r);
}

static void test_full(void) {
    ram_t *r = fresh_vmu(); mcc_t *c = card_on(r); vfs_t *v = &c->vfs;
    static uint8_t a[DATSZ], b[DATSZ], o[DATSZ], junk[512 * 200];
    int t, f, fm, k = 0;
    make_data(a, DATSZ, 5, 1); make_data(b, DATSZ, 6, 1);   /* incompressible: worst case */
    CHECK(game_save_new(c, 0, a, DATSZ) == 0);
    /* other games' files fill the card */
    while (vfs_free_blocks(v) > 30) { char n[13]; sprintf(n, "OTHER%07d", k++); CHECK(vfs_create(v, n, junk, 10, 0) == 0); }
    CHECK(mcc_getinfo(c, 1, &t, &f, &fm) == 0 && f < MCC_PS2_SLOT_CLUSTERS);   /* game refuses a new save itself */
    CHECK(game_save_over(c, 0, b, DATSZ) == MC_FULL);                            /* no room for the second copy */
    card_free(c); c = card_on(r);
    CHECK(game_load(c, 0, o, DATSZ) == 0 && !memcmp(o, a, DATSZ));              /* previous save intact */
    fs_consistent(r, "full");
    card_free(c); free(r);
    /* worst-case directory size is within the capacity constant */
    r = fresh_vmu(); c = card_on(r);
    CHECK(game_save_new(c, 0, a, DATSZ) == 0);
    printf("  incompressible DAT directory: %u blocks (MCC_SLOT_BLOCKS %d)\n", (unsigned)c->commit_blocks, MCC_SLOT_BLOCKS);
    CHECK(c->commit_blocks <= MCC_SLOT_BLOCKS);
    card_free(c); free(r);
    {   /* SYS worst case (data and icon.sys incompressible) is within MCC_SYS_BLOCKS */
        static uint8_t sy[SYSSZ], so[SYSSZ];
        make_data(sy, SYSSZ, 7, 1);
        r = fresh_vmu(); c = card_on(r);
        g_isys_random = 1; CHECK(game_save_new(c, 6, sy, SYSSZ) == 0); g_isys_random = 0;
        printf("  incompressible SYS directory: %u blocks (MCC_SYS_BLOCKS %d)\n", (unsigned)c->commit_blocks, MCC_SYS_BLOCKS);
        CHECK(c->commit_blocks <= MCC_SYS_BLOCKS);
        card_free(c); free(r);
        /* the mapping: each per-directory check of the game (0x4F9100) passes exactly at its block threshold */
        CHECK(mcc_free_clusters(MCC_SLOT_BLOCKS + MCC_SYS_BLOCKS - 1) < MCC_PS2_SYS_CLUSTERS);
        CHECK(mcc_free_clusters(MCC_SLOT_BLOCKS + MCC_SYS_BLOCKS) >= MCC_PS2_SYS_CLUSTERS);
        CHECK(mcc_free_clusters(2 * MCC_SLOT_BLOCKS - 1) < MCC_PS2_SLOT_CLUSTERS);
        CHECK(mcc_free_clusters(2 * MCC_SLOT_BLOCKS) >= MCC_PS2_SLOT_CLUSTERS);
        for (int b = 1; b <= 200; b++) CHECK(mcc_free_clusters(b) >= mcc_free_clusters(b - 1));
        /* every check against SYS + n DAT (the boot decision 0x50BE30 tests DAT0 + SYS = 155 on a card with neither)
         * passes exactly when those worst-case copies plus one rewrite reserve fit: SYS + DAT at 96 blocks, not 128 */
        for (int b = 0; b <= 255; b++)
            for (int s = 0; s <= 1; s++)
                for (int n = 0; n <= 4; n++) {
                    int need = s * MCC_PS2_SYS_CLUSTERS + n * MCC_PS2_SLOT_CLUSTERS;
                    int fits = b >= MCC_SLOT_BLOCKS + s * MCC_SYS_BLOCKS + n * MCC_SLOT_BLOCKS;
                    if (need && (mcc_free_clusters(b) >= need) != fits) {
                        printf("  mapping: %d free blocks, SYS %d + %d DAT: reported %d, fits %d\n", b, s, n, mcc_free_clusters(b), fits);
                        CHECK(0);
                    }
                }
        CHECK(mcc_free_clusters(95) < MCC_PS2_SYS_CLUSTERS + MCC_PS2_SLOT_CLUSTERS);
        CHECK(mcc_free_clusters(96) >= MCC_PS2_SYS_CLUSTERS + MCC_PS2_SLOT_CLUSTERS);
        printf("  mapping: SYS %d, DAT %d, SYS + DAT %d free blocks; empty VMU (200) reports %d\n", MCC_SLOT_BLOCKS + MCC_SYS_BLOCKS,
               2 * MCC_SLOT_BLOCKS, 2 * MCC_SLOT_BLOCKS + MCC_SYS_BLOCKS, mcc_free_clusters(200));
        /* nearly full VMU (other games' files): exactly the SYS threshold free -> the game's SYS check passes and the
         * worst-case SYS save fits; a DAT slot is refused by the game's own check, before and after */
        r = fresh_vmu(); c = card_on(r); v = &c->vfs; k = 0;
        CHECK(mcc_getinfo(c, 1, &t, &f, &fm) == 0);
        while (vfs_free_blocks(v) > MCC_SLOT_BLOCKS + MCC_SYS_BLOCKS) { char n[13]; sprintf(n, "OTHER%07d", k++); CHECK(vfs_create(v, n, junk, 1, 0) == 0); }
        CHECK(mcc_getinfo(c, 1, &t, &f, &fm) == 0 && f >= MCC_PS2_SYS_CLUSTERS && f < MCC_PS2_SLOT_CLUSTERS);
        g_isys_random = 1; CHECK(game_save_new(c, 6, sy, SYSSZ) == 0); g_isys_random = 0;
        CHECK(mcc_getinfo(c, 1, &t, &f, &fm) == 0 && f < MCC_PS2_SLOT_CLUSTERS);
        card_free(c); c = card_on(r);
        CHECK(game_load(c, 6, so, SYSSZ) == 0 && !memcmp(so, sy, SYSSZ));
        fs_consistent(r, "full-sys");
        card_free(c); free(r);
    }
}

static void test_corrupt(void) {
    ram_t *r = fresh_vmu(); mcc_t *c = card_on(r);
    static uint8_t a[DATSZ], b[DATSZ], o[DATSZ];
    vfs_ent_t e;
    make_data(a, DATSZ, 8, 0); make_data(b, DATSZ, 9, 0);
    CHECK(game_save_new(c, 1, a, DATSZ) == 0);
    card_free(c); c = card_on(r);
    vfs_mount(&c->vfs);
    CHECK(vfs_find(&c->vfs, "SONICULDAT1A", &e) == 0);
    r->m[c->vfs.fat[e.first]][300] ^= 0x40;   /* bit rot in the container (file offset 812) of the only copy */
    vfs_unmount(&c->vfs);
    CHECK(game_load(c, 1, o, DATSZ) == 1);   /* directory present, icon.sys missing -> game: damaged data */
    CHECK(game_save_over(c, 1, b, DATSZ) == MC_NOENTRY);   /* the game's overwrite deletes icon.sys first */
    card_free(c); c = card_on(r);
    {   /* recovery as the game does it: write the files again (CREAT) */
        static uint8_t isys[964];
        CHECK(mcc_chdir(c, 1, "/BASLUS-21846DAT1", 0) == 0);
        CHECK(put(c, "BASLUS-21846DAT1", 0x202, b, DATSZ) == 0);
        CHECK(put(c, "icon.sys", 0x202, isys, 964) == 0);
    }
    card_free(c); c = card_on(r);
    CHECK(game_load(c, 1, o, DATSZ) == 0 && !memcmp(o, b, DATSZ));
    fs_consistent(r, "corrupt");
    card_free(c); free(r);
}

/* Power loss at every block write / phase during an overwrite: the save afterwards is exactly old or new. */
static void test_power_loss(void) {
    static uint8_t a[DATSZ], b[DATSZ], o[DATSZ], snap[256][512];
    ram_t *base = fresh_vmu(), *r; mcc_t *c;
    long total; int olds = 0, news = 0;
    make_data(a, DATSZ, 11, 0); make_data(b, DATSZ, 12, 0);
    c = card_on(base);
    CHECK(game_save_new(c, 2, a, DATSZ) == 0);
    card_free(c);
    memcpy(snap, base->m, sizeof snap);
    /* reference run: number of block writes of one overwrite */
    r = calloc(1, sizeof *r); memcpy(r->m, snap, sizeof snap); r->cut = -1;
    c = card_on(r); CHECK(game_save_over(c, 2, b, DATSZ) == 0); total = r->writes; card_free(c); free(r);
    printf("  overwrite = %ld block writes; injecting power loss at each write x 4 phases\n", total);
    for (long k = 0; k <= total; k++) for (int ph = 0; ph < 4; ph++) {
        int res;
        r = calloc(1, sizeof *r); memcpy(r->m, snap, sizeof snap); r->cut = k; r->cut_phase = ph;
        c = card_on(r); (void)game_save_over(c, 2, b, DATSZ); card_free(c);
        r->dead = 0; r->cut = -1;   /* reboot */
        fs_consistent(r, "power loss");
        c = card_on(r);
        res = game_load(c, 2, o, DATSZ);
        if (res == 0 && !memcmp(o, a, DATSZ)) olds++;
        else if (res == 0 && !memcmp(o, b, DATSZ)) news++;
        else { fails++; printf("FAIL power loss at write %ld phase %d: load %d, neither old nor new\n", k, ph, res); }
        /* the card stays usable and leaks are reclaimed by the next save */
        CHECK(game_save_over(c, 2, a, DATSZ) == 0);
        CHECK(vfs_leaked(&c->vfs) == 0);
        card_free(c); free(r);
    }
    printf("  power-loss runs: %d recovered the old save, %d the new one, 0 lost\n", olds, news);
    free(base);
}

static void test_unformatted(void) {
    ram_t *r = calloc(1, sizeof *r); mcc_t *c; int t, f, fm;
    static uint8_t a[DATSZ], o[DATSZ];
    r->cut = -1;
    c = card_on(r);
    CHECK(mcc_getinfo(c, 1, &t, &f, &fm) == MC_NOFORMAT && fm == 0);
    CHECK(mcc_open(c, 1, "/X", 1) == MC_NOFORMAT);
    CHECK(mcc_format(c, 1) == 0);
    CHECK(mcc_getinfo(c, 1, &t, &f, &fm) == 0 && fm == 1);
    make_data(a, DATSZ, 13, 0);
    CHECK(game_save_new(c, 5, a, DATSZ) == 0);
    card_free(c); c = card_on(r);
    CHECK(game_load(c, 5, o, DATSZ) == 0 && !memcmp(o, a, DATSZ));
    card_free(c); free(r);
}

static void test_nonblocking(void) {
    ram_t *r = fresh_vmu(); mcc_t *c = card_on(r); int t, f, fm; long w;
    static uint8_t a[DATSZ];
    make_data(a, DATSZ, 14, 0);
    CHECK(mcc_getinfo(c, 0, &t, &f, &fm) == MC_WOULDBLOCK);   /* first access needs the VMU */
    CHECK(mcc_getinfo(c, 1, &t, &f, &fm) == 0);
    CHECK(mcc_getinfo(c, 0, &t, &f, &fm) == 0);                /* then served from the cache */
    CHECK(mcc_open(c, 0, "/BASLUS-21846DAT0", 0x40) == 0);     /* mkdir: RAM only */
    CHECK(mcc_chdir(c, 0, "/BASLUS-21846DAT0", 0) == 0);
    {
        int fd = mcc_open(c, 0, "BASLUS-21846DAT0", 0x202);
        CHECK(fd >= 0 && mcc_write(c, fd, a, DATSZ) == DATSZ && mcc_close(c, 0, fd) == 0);
        fd = mcc_open(c, 0, "icon.sys", 0x202);
        CHECK(fd >= 0 && mcc_write(c, fd, a, 964) == 964);
        w = r->writes;
        CHECK(mcc_close(c, 0, fd) == MC_WOULDBLOCK);           /* the commit point needs I/O: nothing changed */
        CHECK(r->writes == w);
        CHECK(mcc_close(c, 1, fd) == 0 && r->writes > w);
    }
    /* idle commit of an abandoned change */
    CHECK(mcc_delete(c, 0, "icon.sys") == 0 && mcc_dirty(c));
    CHECK(mcc_idle_commit(c, 0, 0, 3000) == 0);                /* dirty_ms 0, now 0: not idle yet */
    CHECK(mcc_idle_commit(c, 0, 5000, 3000) == MC_WOULDBLOCK);
    CHECK(mcc_idle_commit(c, 1, 5000, 3000) == 0 && !mcc_dirty(c));
    card_free(c); free(r);
}

int main(void) {
    printf("lz/crc\n"); test_lz();
    printf("roundtrip\n"); test_roundtrip();
    printf("slots/delete\n"); test_slots_and_delete();
    printf("full\n"); test_full();
    printf("corrupt\n"); test_corrupt();
    printf("unformatted\n"); test_unformatted();
    printf("nonblocking\n"); test_nonblocking();
    printf("power loss\n"); test_power_loss();
    printf(fails ? "HOST TESTS: %d FAILURES\n" : "HOST TESTS: ALL PASS\n", fails);
    return fails != 0;
}
