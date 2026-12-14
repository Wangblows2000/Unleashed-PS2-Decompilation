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
static int g_isys_random;   /* icon.sys bytes incompressible (not what the game writes: over-budget size tests) */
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
    mcc_isys_template(dn, isys);   /* the game's icon.sys for this directory */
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
    mcc_isys_template(dn, isys);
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
    for (int lng = 0; lng < 2; lng++) for (int mode = 0; mode < 5; mode++) for (size_t n = 0; n < 70000; n = n * 3 + 17) {
        size_t zl;
        if (mode == 0) memset(in, 0, n); else if (mode == 1) make_data(in, n, 7, 0); else if (mode == 2) make_data(in, n, 3, 1);
        else if (mode == 3) for (size_t i = 0; i < n; i++) in[i] = (uint8_t)("abcab"[i % 5] + (i / 1000));
        else for (size_t i = 0; i < n; i++) in[i] = (uint8_t)(i % 20000 < 18000 ? 0 : i * 7);   /* long zero runs */
        zl = vmu_lz_compress(in, n, z, sizeof z, lng);
        if (n >= 256 && mode != 2) CHECK(zl > 0 && zl < n);
        if (zl) { memset(out, 0xEE, n); CHECK(vmu_lz_decompress(z, zl, out, n, lng) == 0); CHECK(!memcmp(in, out, n)); }
        if (lng && mode == 0 && n > 50000) CHECK(zl < 16);   /* a 55 KB run: one literal + one 5-byte match */
    }
    {   /* match lengths around the v1/long boundaries round-trip in both stream kinds */
        for (size_t run = 15; run < 600; run++) for (int lng = 0; lng < 2; lng++) {
            size_t n = run + 40, zl;
            for (size_t i = 0; i < n; i++) in[i] = (uint8_t)(i < 20 ? i * 37 + 1 : i < 20 + run ? 0x55 : i);
            zl = vmu_lz_compress(in, n, z, sizeof z, lng);
            if (zl) { CHECK(vmu_lz_decompress(z, zl, out, n, lng) == 0 && !memcmp(in, out, n)); }
        }
    }
    /* malformed streams never write out of bounds and fail cleanly */
    for (int t = 0; t < 4000; t++) {
        uint8_t g[64]; for (int i = 0; i < 64; i++) g[i] = (uint8_t)(rand() >> 3);
        (void)vmu_lz_decompress(g, (size_t)(t % 64), out, 300, t & 1);
        g[1] |= 15; g[2] = 255; g[0] = 1;   /* a long match header with a truncated / oversized length */
        (void)vmu_lz_decompress(g, (size_t)(t % 6), out, 300, 1);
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
    while (vfs_free_blocks(v) > 2 * MCC_SLOT_BLOCKS - 1) {   /* one block short of the game's DAT threshold */
        char n[16]; int nb = vfs_free_blocks(v) - (2 * MCC_SLOT_BLOCKS - 1);
        snprintf(n, sizeof n, "OTHER%07d", k++ % 10000000); CHECK(vfs_create(v, n, junk, nb < 10 ? nb : 10, 0) == 0);
    }
    CHECK(mcc_getinfo(c, 1, &t, &f, &fm) == 0 && f < MCC_PS2_SLOT_CLUSTERS);   /* game refuses a new save itself */
    CHECK(game_save_over(c, 0, b, DATSZ) == MC_FULL);                            /* no room for the second copy */
    card_free(c); c = card_on(r);
    CHECK(game_load(c, 0, o, DATSZ) == 0 && !memcmp(o, a, DATSZ));              /* previous save intact */
    fs_consistent(r, "full");
    card_free(c); free(r);
    /* the budgets are for real saves (test_real), not incompressible data: such a copy is larger, still stored when
     * it fits, read back exactly */
    r = fresh_vmu(); c = card_on(r);
    CHECK(game_save_new(c, 0, a, DATSZ) == 0);
    printf("  incompressible DAT directory: %u blocks (budget MCC_SLOT_BLOCKS %d)\n", (unsigned)c->commit_blocks, MCC_SLOT_BLOCKS);
    CHECK(c->commit_blocks > MCC_SLOT_BLOCKS);
    card_free(c); c = card_on(r);
    CHECK(game_load(c, 0, o, DATSZ) == 0 && !memcmp(o, a, DATSZ));
    card_free(c); free(r);
    {   /* SYS as the game writes it (16 B + its icon.sys) is within MCC_SYS_BLOCKS whatever the 16 bytes are */
        static uint8_t sy[SYSSZ], so[SYSSZ];
        make_data(sy, SYSSZ, 7, 1);
        r = fresh_vmu(); c = card_on(r);
        CHECK(game_save_new(c, 6, sy, SYSSZ) == 0);
        printf("  SYS directory (random 16 B): %u blocks (MCC_SYS_BLOCKS %d)\n", (unsigned)c->commit_blocks, MCC_SYS_BLOCKS);
        CHECK(c->commit_blocks <= MCC_SYS_BLOCKS);
        card_free(c); free(r);
        r = fresh_vmu(); c = card_on(r);   /* an icon.sys unlike the game's still round-trips (XOR is lossless) */
        g_isys_random = 1; CHECK(game_save_new(c, 6, sy, SYSSZ) == 0); g_isys_random = 0;
        printf("  SYS with an incompressible icon.sys: %u blocks\n", (unsigned)c->commit_blocks);
        card_free(c); c = card_on(r);
        {
            static uint8_t want[964], got[964];
            int fd = mcc_open(c, 1, "/BASLUS-21846SYS/icon.sys", 1);
            mcc_isys_template("BASLUS-21846SYS", want); make_data(want + 8, sizeof want - 8, 6 + 99, 1);
            CHECK(fd >= 0 && mcc_read(c, fd, got, 964) == 964 && !memcmp(got, want, 964));
            if (fd >= 0) mcc_close(c, 1, fd);
        }
        card_free(c); free(r);
        /* the mapping: each per-directory check of the game (0x4F9100) passes exactly at its block threshold */
        CHECK(mcc_free_clusters(MCC_SLOT_BLOCKS + MCC_SYS_BLOCKS - 1) < MCC_PS2_SYS_CLUSTERS);
        CHECK(mcc_free_clusters(MCC_SLOT_BLOCKS + MCC_SYS_BLOCKS) >= MCC_PS2_SYS_CLUSTERS);
        CHECK(mcc_free_clusters(2 * MCC_SLOT_BLOCKS - 1) < MCC_PS2_SLOT_CLUSTERS);
        CHECK(mcc_free_clusters(2 * MCC_SLOT_BLOCKS) >= MCC_PS2_SLOT_CLUSTERS);
        for (int b = 1; b <= 200; b++) CHECK(mcc_free_clusters(b) >= mcc_free_clusters(b - 1));
        /* every check against SYS + n DAT (the boot decision 0x50BE30 tests DAT0 + SYS = 155 on a card with neither)
         * passes exactly when those budget copies plus one rewrite reserve fit: SYS + DAT at 2 * DAT + SYS blocks */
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
        CHECK(mcc_free_clusters(2 * MCC_SLOT_BLOCKS + MCC_SYS_BLOCKS - 1) < MCC_PS2_SYS_CLUSTERS + MCC_PS2_SLOT_CLUSTERS);
        CHECK(mcc_free_clusters(2 * MCC_SLOT_BLOCKS + MCC_SYS_BLOCKS) >= MCC_PS2_SYS_CLUSTERS + MCC_PS2_SLOT_CLUSTERS);
        printf("  mapping: SYS %d, DAT %d, SYS + DAT %d free blocks; empty VMU (200) reports %d\n", MCC_SLOT_BLOCKS + MCC_SYS_BLOCKS,
               2 * MCC_SLOT_BLOCKS, 2 * MCC_SLOT_BLOCKS + MCC_SYS_BLOCKS, mcc_free_clusters(200));
        /* nearly full VMU (other games' files): exactly the SYS threshold free -> the game's SYS check passes and the
         * game's SYS save fits; a DAT slot is refused by the game's own check, before and after */
        r = fresh_vmu(); c = card_on(r); v = &c->vfs; k = 0;
        CHECK(mcc_getinfo(c, 1, &t, &f, &fm) == 0);
        while (vfs_free_blocks(v) > MCC_SLOT_BLOCKS + MCC_SYS_BLOCKS) { char n[16]; snprintf(n, sizeof n, "OTHER%07d", k++ % 10000000); CHECK(vfs_create(v, n, junk, 1, 0) == 0); }
        CHECK(mcc_getinfo(c, 1, &t, &f, &fm) == 0 && f >= MCC_PS2_SYS_CLUSTERS && f < MCC_PS2_SLOT_CLUSTERS);
        CHECK(game_save_new(c, 6, sy, SYSSZ) == 0);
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
    {   /* a truncated copy (one block short: the container runs past the file end) and a one-block garbage file under
         * a game name: both slots report damaged data, nothing else changes */
        static uint8_t img[512 * 64]; vfs_ent_t e2;
        card_free(c); c = card_on(r);
        CHECK(game_save_new(c, 5, a, DATSZ) == 0);
        card_free(c); c = card_on(r);
        CHECK(vfs_mount(&c->vfs) == 0);
        CHECK(vfs_find(&c->vfs, "SONICULDAT5A", &e2) == 0 && e2.blocks > 1);
        CHECK(vfs_read(&c->vfs, &e2, img, sizeof img) == 0);
        CHECK(vfs_delete(&c->vfs, "SONICULDAT5A") == 0);
        CHECK(vfs_create(&c->vfs, "SONICULDAT5A", img, e2.blocks - 1, 0) == 0);
        memset(img, 0xA5, 512);
        CHECK(vfs_create(&c->vfs, "SONICULDAT4B", img, 1, 0) == 0);
        vfs_unmount(&c->vfs);
        CHECK(game_load(c, 5, o, DATSZ) == 1);
        CHECK(game_load(c, 4, o, DATSZ) == 1);
        CHECK(game_load(c, 1, o, DATSZ) == 0 && !memcmp(o, b, DATSZ));
    }
    fs_consistent(r, "corrupt");
    card_free(c); free(r);
}

/* ---------------- real save contents (tests/vmu/run_host.sh: VMU_REAL_IMAGE = a VMU image the game wrote) */
#define PO 0x20   /* the progress object P (0x546C B, func_00420340) in the data file: checksum, u32, slot header 0x18 */
static uint32_t xs;
static uint32_t rnd32(void) { xs ^= xs << 13; xs ^= xs >> 17; xs ^= xs << 5; return xs; }
static uint32_t rndn(uint32_t n) { return rnd32() % n; }
static void w32(uint8_t *b, unsigned o, uint32_t v) { vmu_wr32(b + PO + o, v); }
/* A completed late-game slot on top of base: every field of P that the game writes, filled (docs/VMU.md "Sizing"):
 * the 109 real stage records (P+4 + area * 0x5A0 + stage * 0x30, {u8 flags; s32 w[11]}: plausible = scores up to
 * 999,999, times up to 360,000, rings, ranks, small counters; extreme = every byte random), the {96,48,36,36} tables
 * (0..3) at P+0x2D50, the bit arrays at P+0x30B0, sub-object A (P+0x30CC) and B (P+0x369C) flags, tables and record
 * states, the u8 counters at P+0, the checksum. */
static const uint8_t area_n[8] = { 26, 1, 13, 12, 13, 14, 15, 15 };
static void synth_late(uint8_t *b, const uint8_t *base, unsigned seed, int extreme) {
    const unsigned A = 0x30CC, B = 0x369C;
    memcpy(b, base, DATSZ); xs = seed * 2654435761u | 1;
    b[PO] = (uint8_t)rnd32(); b[PO + 1] = (uint8_t)rnd32();
    for (unsigned a = 0; a < 8; a++) for (unsigned s = 0; s < area_n[a]; s++) {
        unsigned o = 4 + a * 0x5A0 + s * 0x30;
        if (extreme) {
            b[PO + o] = (uint8_t)rnd32();
            for (unsigned k = 0; k < 11; k++) w32(b, o + 4 + 4 * k, rnd32());
            continue;
        }
        b[PO + o] = (uint8_t)(1 | 2 * rndn(4));
        w32(b, o + 4, rndn(1000000)); w32(b, o + 8, rndn(360000)); w32(b, o + 12, rndn(1000)); w32(b, o + 16, rndn(6));
        b[PO + o + 0x12] = (uint8_t)rndn(8);
        for (unsigned k = 5; k < 11; k++) {
            uint32_t p = rndn(5);
            w32(b, o + 4 + 4 * k, p < 2 ? 0 : p == 2 ? 1 : p == 3 ? rndn(100) : rndn(100000));
        }
        b[PO + o + 0x2E] = (uint8_t)rndn(4);
    }
    w32(b, 0x2D04, rndn(1000));
    for (unsigned i = 0; i < 96 + 48 + 36 + 36; i++) w32(b, 0x2D50 + 4 * i, rndn(4));
    w32(b, 0x30B0, rnd32()); w32(b, 0x30B4, rnd32());
    for (unsigned k = 0; k < 4; k++) w32(b, A + 4 * k, extreme ? rnd32() : rndn(100));
    for (unsigned k = 0; k < 110; k++) w32(b, A + 0x10 + 4 * k, rndn(2));
    for (unsigned k = 0; k < 24; k++) { static const uint16_t v[4] = { 0, 1, 2, 0xFFFF }; vmu_wr16(b + PO + A + 0x1C8 + 2 * k, v[rndn(4)]); }
    for (unsigned k = 0; k < 22; k++) vmu_wr16(b + PO + A + 0x3C4 + 2 * k, (uint16_t)(extreme ? rnd32() : rndn(1000)));
    for (unsigned k = 0; k < 56; k++) w32(b, A + 0x3F8 + 4 * k, rndn(16));
    for (unsigned k = 0; k < 8; k++) w32(b, A + 0x4DC + 4 * k, rndn(8));
    for (unsigned k = 0; k < 63; k++) b[PO + 0x365D + k] = (uint8_t)rndn(2);
    for (unsigned k = 0; k < 7; k++) w32(b, B + 0x5F8 + 4 * k, rndn(2));
    for (unsigned k = 0; k < 77; k++) w32(b, B + 0x80C + 4 * k, rndn(4));
    for (unsigned a = 0; a < 8; a++) for (unsigned s = 0; s < area_n[a]; s++) w32(b, B + 0xB00 + (a * 30 + s) * 20, rndn(3));
    vmu_wr32(b, rnd32());
}
static int read_file(mcc_t *c, const char *dir, const char *name, uint8_t *out, uint32_t n) {
    char p[80]; int fd, rc;
    sprintf(p, "/%s/%s", dir, name);
    if ((fd = mcc_open(c, 1, p, 1)) < 0) return fd;
    rc = mcc_read(c, fd, out, n);
    mcc_close(c, 1, fd);
    return rc;
}
static int copy_blocks(mcc_t *c, const char *vname) {
    vfs_ent_t e;
    return vfs_find(&c->vfs, vname, &e) ? 0 : e.blocks;
}

static void test_real(void) {
    static uint8_t dat[DATSZ], sys[SYSSZ], isys[964], tpl[964], o[DATSZ], late[DATSZ], late2[DATSZ], junk[512];
    const char *path = getenv("VMU_REAL_IMAGE"), *DN0 = "BASLUS-21846DAT0", *DNS = "BASLUS-21846SYS";
    ram_t *r; mcc_t *c; int real = 0;
    if (path && *path) {
        FILE *f = fopen(path, "rb");
        r = fresh_vmu();
        real = f && fread(r->m, 1, sizeof r->m, f) == sizeof r->m;
        if (f) fclose(f);
        if (!real) { fails++; printf("FAIL cannot read VMU_REAL_IMAGE %s\n", path); free(r); return; }
        /* the game's own save (any container version; earlier builds: 1) loads; its icon.sys = the template */
        c = card_on(r);
        CHECK(game_load(c, 6, sys, SYSSZ) == 0);
        CHECK(game_load(c, 0, dat, DATSZ) == 0);
        CHECK(read_file(c, DNS, "icon.sys", isys, 964) == 964); mcc_isys_template(DNS, tpl); CHECK(!memcmp(isys, tpl, 964));
        CHECK(read_file(c, DN0, "icon.sys", isys, 964) == 964); mcc_isys_template(DN0, tpl); CHECK(!memcmp(isys, tpl, 964));
        printf("  real save %s: as stored SYS %d + DAT0 %d blocks\n", path, copy_blocks(c, "SONICULSYS_A") + copy_blocks(c, "SONICULSYS_B"),
               copy_blocks(c, "SONICULDAT0A") + copy_blocks(c, "SONICULDAT0B"));
        /* rewritten by the game's own overwrite (a version 1 save becomes version 2): same bytes back, one copy left */
        CHECK(game_save_over(c, 0, dat, DATSZ) == 0);
        CHECK(game_save_over(c, 6, sys, SYSSZ) == 0);
        card_free(c); c = card_on(r);
        CHECK(game_load(c, 0, o, DATSZ) == 0 && !memcmp(o, dat, DATSZ));
        CHECK(game_load(c, 6, o, SYSSZ) == 0 && !memcmp(o, sys, SYSSZ));
        CHECK(read_file(c, DN0, "icon.sys", isys, 964) == 964 && !memcmp(isys, tpl, 964));
        printf("  rewritten (version 2): SYS %d + DAT0 %d blocks\n", copy_blocks(c, "SONICULSYS_A") + copy_blocks(c, "SONICULSYS_B"),
               copy_blocks(c, "SONICULDAT0A") + copy_blocks(c, "SONICULDAT0B"));
        CHECK(!(copy_blocks(c, "SONICULDAT0A") && copy_blocks(c, "SONICULDAT0B")));
        fs_consistent(r, "real upgrade");
        card_free(c); free(r);
    } else {
        printf("  VMU_REAL_IMAGE not set: real-save checks skipped, synthesized saves on a zero base\n");
        memset(dat, 0, sizeof dat); memset(sys, 0, sizeof sys);
    }
    /* fresh card per content: real early slot, two completed late-game slots, one with random stage records */
    for (int v = 0; v < 4; v++) {
        const char *what[4] = { real ? "real" : "zero", "complete (seed 1)", "complete (seed 2)", "random records" };
        const uint8_t *src = dat; int sb, db, t, f, fm;
        if (v) { synth_late(late, dat, (unsigned)v, v == 3); src = late; }
        r = fresh_vmu(); c = card_on(r);
        CHECK(game_save_new(c, 6, sys, SYSSZ) == 0); sb = (int)c->commit_blocks;
        CHECK(game_save_new(c, 0, src, DATSZ) == 0); db = (int)c->commit_blocks - sb;
        card_free(c); c = card_on(r);
        CHECK(game_load(c, 0, o, DATSZ) == 0 && !memcmp(o, src, DATSZ));
        CHECK(game_load(c, 6, o, SYSSZ) == 0 && !memcmp(o, sys, SYSSZ));
        mcc_isys_template(DN0, tpl); CHECK(read_file(c, DN0, "icon.sys", isys, 964) == 964 && !memcmp(isys, tpl, 964));
        printf("  %-18s SYS %d blocks (budget %d), DAT0 %d blocks (budget %d)\n", what[v], sb, MCC_SYS_BLOCKS, db, MCC_SLOT_BLOCKS);
        CHECK(sb <= MCC_SYS_BLOCKS);
        if (v < 3) CHECK(db <= MCC_SLOT_BLOCKS);
        card_free(c); free(r);
        if (v != 3) continue;
        /* over budget: at exactly the game's DAT threshold the check passes and the copy still fits; the next
         * overwrite does not (the reserve is gone): MC_FULL, previous save intact, card consistent */
        synth_late(late2, dat, 9, 1);
        r = fresh_vmu(); c = card_on(r);
        CHECK(mcc_getinfo(c, 1, &t, &f, &fm) == 0);
        { int k = 0; while (vfs_free_blocks(&c->vfs) > 2 * MCC_SLOT_BLOCKS) { char n[16]; snprintf(n, sizeof n, "OTHER%07d", k++ % 10000000); CHECK(vfs_create(&c->vfs, n, junk, 1, 0) == 0); } }
        CHECK(mcc_getinfo(c, 1, &t, &f, &fm) == 0 && f >= MCC_PS2_SLOT_CLUSTERS);
        CHECK(game_save_new(c, 0, late, DATSZ) == 0);
        CHECK(game_save_over(c, 0, late2, DATSZ) == MC_FULL);
        card_free(c); c = card_on(r);
        CHECK(game_load(c, 0, o, DATSZ) == 0 && !memcmp(o, late, DATSZ));
        fs_consistent(r, "over budget");
        card_free(c); free(r);
    }
}

/* Saves of earlier builds (container version 1, icon.sys stored as is; also raw incompressible ones of 46 blocks)
 * load unchanged; the game's next overwrite replaces them with a version 2 copy. */
static void put_v1(ram_t *r, const char *vname, const char *dir, const uint8_t *data, uint32_t n, const uint8_t *isys, int lz) {
    static uint8_t body[DATSZ + 2048], img[512 * 64]; size_t q = 0, sl; vfs_t v; uint32_t nb;
    const char *fn[3] = { dir, "vew.ico", "icon.sys" }; uint32_t sz[3] = { n, ICOSZ, 964 };
    body[q++] = (uint8_t)strlen(dir); memcpy(body + q, dir, strlen(dir)); q += strlen(dir);
    vmu_wr16(body + q, 3); q += 2;
    for (int i = 0; i < 3; i++) {
        body[q++] = (uint8_t)strlen(fn[i]); memcpy(body + q, fn[i], strlen(fn[i])); q += strlen(fn[i]);
        vmu_wr32(body + q, sz[i]); q += 4; vmu_wr16(body + q, 0x8497); q += 2; body[q++] = i == 1;
        memset(body + q, 0, 8); body[q + 7] = 0x07; q += 8;
    }
    memcpy(body + q, data, n); q += n; memcpy(body + q, isys, 964); q += 964;
    memset(img, 0, sizeof img);
    vmu_wr16(img + 0x40, 1);
    sl = lz ? vmu_lz_compress(body, q, img + 640 + 0x1C, sizeof img - 640 - 0x1C, 0) : 0;
    if (!sl) { memcpy(img + 640 + 0x1C, body, q); sl = q; lz = 0; }
    vmu_wr32(img + 640, 0x4D565553u); vmu_wr16(img + 644, 1); vmu_wr16(img + 646, (uint16_t)lz); vmu_wr32(img + 648, 7);
    vmu_wr32(img + 652, (uint32_t)q); vmu_wr32(img + 656, (uint32_t)sl); vmu_wr32(img + 660, vmu_crc32(0, body, q));
    vmu_wr32(img + 664, vmu_crc32(0, img + 640, 0x18));
    nb = (uint32_t)(640 + 0x1C + sl + 511) / 512;
    memset(&v, 0, sizeof v); v.bread = r_read; v.bwrite = r_write; v.ctx = r;
    CHECK(vfs_mount(&v) == 0 && vfs_create(&v, vname, img, (int)nb, 0) == 0);
}
static void test_oldformat(void) {
    static uint8_t a[DATSZ], b[DATSZ], o[DATSZ], isys[964], got[964];
    ram_t *r = fresh_vmu(); mcc_t *c;
    make_data(a, DATSZ, 21, 1); make_data(b, DATSZ, 22, 0);
    memset(isys, 0, sizeof isys); memcpy(isys, "PS2D", 4);     /* not the template: stored as is in version 1 */
    put_v1(r, "SONICULDAT2B", "BASLUS-21846DAT2", a, DATSZ, isys, 0);   /* raw, incompressible: the old worst case */
    put_v1(r, "SONICULDAT3A", "BASLUS-21846DAT3", b, DATSZ, isys, 1);
    c = card_on(r);
    CHECK(vfs_mount(&c->vfs) == 0);
    printf("  version 1 copies: DAT2 %d blocks (raw), DAT3 %d blocks (LZ)\n", copy_blocks(c, "SONICULDAT2B"), copy_blocks(c, "SONICULDAT3A"));
    vfs_unmount(&c->vfs);
    CHECK(game_load(c, 2, o, DATSZ) == 0 && !memcmp(o, a, DATSZ));
    CHECK(game_load(c, 3, o, DATSZ) == 0 && !memcmp(o, b, DATSZ));
    CHECK(read_file(c, "BASLUS-21846DAT2", "icon.sys", got, 964) == 964 && !memcmp(got, isys, 964));
    CHECK(game_save_over(c, 2, b, DATSZ) == 0);
    card_free(c); c = card_on(r);
    CHECK(game_load(c, 2, o, DATSZ) == 0 && !memcmp(o, b, DATSZ));
    CHECK(game_load(c, 3, o, DATSZ) == 0 && !memcmp(o, b, DATSZ));
    printf("  DAT2 after the overwrite: %d blocks (version 2), old copy %s\n", copy_blocks(c, "SONICULDAT2A"),
           copy_blocks(c, "SONICULDAT2B") ? "LEFT" : "deleted");
    CHECK(copy_blocks(c, "SONICULDAT2A") > 0 && copy_blocks(c, "SONICULDAT2B") == 0);
    fs_consistent(r, "old format");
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
    printf("real saves\n"); test_real();
    printf("old format\n"); test_oldformat();
    printf("unformatted\n"); test_unformatted();
    printf("nonblocking\n"); test_nonblocking();
    printf("power loss\n"); test_power_loss();
    printf(fails ? "HOST TESTS: %d FAILURES\n" : "HOST TESTS: ALL PASS\n", fails);
    return fails != 0;
}
