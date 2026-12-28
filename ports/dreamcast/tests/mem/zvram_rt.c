/* Host test of the compressed store's VRAM zframes (src/mem/dc_zvram.c + the dc_zram.c block store, x86, -DDC_ZV_HOST
 * -DDC_ZR_TEST; docs/MEMORY_FIT.md section 20). "VRAM" and pool frames are plain memory below 4 GiB (MAP_32BIT: the
 * store keeps 32-bit frame addresses).
 *   1. dc_zvram_write / dc_zvram_read against memcpy for every source / destination alignment 0..7 and lengths 0..300
 *      plus whole blocks; the bytes around the destination stay untouched.
 *   2. 200k random put / get / read / ptr / free / compact operations of 4 B .. 32 KiB entries against reference
 *      copies, with pool frames added only when dc_zr_fits fails (as dc_vmem does) and every free and compaction
 *      followed by the reap loop. Checked: data exact (every live entry again at the end); dc_zr_ptr never points into
 *      VRAM; dc_zr_reap never returns a VRAM zframe; a pool frame is only added when VRAM cannot hold the entry; an
 *      entry that VRAM can hold whole lands in VRAM; dc_zr_compact never takes blocks out of VRAM, keeps the blocks in
 *      use, and a compaction that reports an empty zframe gives one pool frame back.
 *   3. (before 2, on the empty store) A chain that runs from one pool zframe into another: VRAM full, the first pool
 *      zframe with 2 free blocks, the second with every other block free, so a 4-block entry takes 2 + 2. Then the
 *      first zframe is compacted: the entry wholly in it moves whole, the chain moves only its 2 blocks there, and the
 *      blocks after them must stay linked. Every entry reads back exactly (dc_zr_get and dc_zr_read).
 *   4. (i25) VRAM yield: dc_zvram_release through a dc_vm_zv_yield stand-in (src/mem/dc_vmem.c's loop: pool frames
 *      added while the other zframes lack room). Directed: VRAM full, all 16 zframes released (every block moves to
 *      pool frames), then dc_zvram_grow takes them back and compaction moves the copies into VRAM again. Random (in 2):
 *      releases and grows between the other operations. Released zframes are poisoned, so a handle left pointing into
 *      one reads garbage. Checked: blocks in use unchanged by a release; VRAM total down by the zframes released; a
 *      grow waits DC_ZV_CALM_MS; every entry reads back exactly.
 *   5. (plan item A) Lent VRAM: L2-head slots lent to the store (dc_zr_vlend) with the zvram zframes full and pool
 *      zframes in use. A texture release of every zvram zframe never takes a lent one. Compaction moves the pool
 *      zframes into the lent VRAM. dc_zr_vtake with less than a zframe free elsewhere and no pool frame fails with
 *      need > 0 and changes nothing (compaction is refused while it is pending: dc_zr_excl); with pool frames every lent
 *      zframe leaves. The lent memory is then poisoned and every entry reads back exactly.
 *   6. A large request (a 600 KiB screen capture buffer refused for fragmentation): dc_zvram_release_run yields the run of
 *      adjacent zframes with the fewest blocks in use (the highest of equals), exactly those; a run longer than the
 *      zframes held changes nothing; every entry reads back; the zframes grow back and compaction refills them.
 *   7. Faults injected with dc_zv_poke, and by hand: a damaged line is written again (any length and alignment, 28 B too), a
 *      block that stays wrong is left for another one, a misread is read again, damage is reported (dc_zr_data *bad), also
 *      when the entry moved to RAM since; each counted once, in its own counter. dc_lz_decompress_bad: the fast decoder's
 *      output on good input, no byte outside the destination on random damage.
 * Exit 0 = all checks passed. */
#include "platform/dc_hwwatch.h"
#include "mem/dc_zram.h"
#include "mem/dc_zvram.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>

#define NVF 16u                                  /* VRAM zframes of the test (the game: 13, gs_pvr.c DC_GS_PVR_ZVRAM) */
#define VSZ (4u << 20)
static uint8_t *vlo, *vhi;                       /* the "VRAM" range: 64 KiB chunks, bump + a free list */
static uint8_t *vfl[64];
static unsigned nvfl, vbump, vchunks, nalloc;
uint32_t zv_host_ms = 1;
void *zv_host_alloc(uint32_t n) {
    nalloc++;
    if (!vlo) {
        void *p = mmap(NULL, VSZ, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_32BIT, -1, 0);
        if (p == MAP_FAILED) return NULL;
        vlo = p; vhi = vlo + VSZ;
    }
    if (n != DC_ZV_FRAME) { printf("FAIL: zvram allocation of %u B\n", n); exit(1); }
    vchunks++;
    if (nvfl) return vfl[--nvfl];
    if (vbump + n > VSZ) { vchunks--; return NULL; }
    vbump += n;
    return vlo + vbump - n;
}
void zv_host_free(void *p) { memset(p, 0xDB, DC_ZV_FRAME); vfl[nvfl++] = p; vchunks--; }
static uint8_t *frame32(void) {                  /* a pool frame below 4 GiB */
    void *p = mmap(NULL, DC_ZR_PAGE, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_32BIT, -1, 0);
    if (p == MAP_FAILED) { printf("FAIL: mmap\n"); exit(1); }
    return p;
}
static unsigned long fails;
#define CHECK(c, ...) do { if (!(c)) { printf("FAIL: " __VA_ARGS__); printf("\n"); if (++fails > 20) exit(1); } } while (0)
static uint64_t rs = 88172645463325252ull;
static uint32_t rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (uint32_t)rs; }
static int in_vram(const void *p) { return (const uint8_t *)p >= vlo && (const uint8_t *)p < vhi; }

static void test_copies(void) {
    static uint8_t a[4096 + 64], b[4096 + 64], ref[4096 + 64];
    uint8_t *v = vlo;                            /* scratch area at the start of "VRAM" (before the store uses it) */
    static const uint32_t big[] = { 1023, 1024, 2047, 2048, 2052, 4093, 4096 };
    for (uint32_t so = 0; so < 8; so++) for (uint32_t d0 = 0; d0 < 8; d0++) {
        for (uint32_t i = 0; i < 301 + sizeof big / sizeof big[0]; i++) {
            uint32_t n = i <= 300 ? i : big[i - 301];
            for (uint32_t k = 0; k < sizeof a; k++) a[k] = (uint8_t)rnd();
            memset(v, 0xA5, 4096 + 64); memcpy(ref, v, 4096 + 64);
            dc_zvram_write(v + 8 + d0, a + so, n);
            memcpy(ref + 8 + d0, a + so, n);
            CHECK(!memcmp(v, ref, 4096 + 64), "zvram_write src+%u dst+%u n %u", so, d0, n);
            memset(b, 0x5A, sizeof b); memcpy(ref, b, sizeof b);
            dc_zvram_read(b + 8 + so, v + 8 + d0, n);
            memcpy(ref + 8 + so, a + so, n);
            CHECK(!memcmp(b, ref, sizeof b), "zvram_read dst+%u src+%u n %u", so, d0, n);
        }
    }
}

#define NH 512
static uint8_t *refd[NH];
static uint32_t refn[NH];
static uint8_t *pool[256];
static unsigned npool, added, reaped;
static uint8_t src[DC_ZR_MAXLEN + 64], got[DC_ZR_MAXLEN + 64];
static void reap_all(void) {
    for (uint32_t f; (f = dc_zr_reap()); ) {
        CHECK(!in_vram((void *)(uintptr_t)f), "reap returned a VRAM zframe %08x", f);
        pool[npool++] = (uint8_t *)(uintptr_t)f; reaped++;
    }
}
static uint16_t put_ref(uint32_t len) {   /* len <= DC_ZR_MAXLEN (src) */
    for (uint32_t i = 0; i < len; i++) src[i] = (uint8_t)rnd();
    uint16_t e = dc_zr_put(src, len);
    CHECK(e && !refd[e], "put of %u B failed", len);
    if (!e || refd[e]) return 0;
    refd[e] = malloc(len); memcpy(refd[e], src, len); refn[e] = len;
    return e;
}
static void free_ref(uint16_t h) { if (h) { dc_zr_free(h); free(refd[h]); refd[h] = 0; } }
static int check_ref(uint16_t h) {
    uint32_t off = refn[h] / 3;
    memset(got, 0xEE, sizeof got);
    int ok = h && dc_zr_get(h, got) == refn[h] && !memcmp(got, refd[h], refn[h]);
    memset(got, 0xEE, sizeof got);
    if (h) dc_zr_read(h, off, got, refn[h] - off);
    return ok && !memcmp(got, refd[h] + off, refn[h] - off);
}
/* src/mem/dc_vmem.c dc_vm_zv_yield's loop over the test's pool frames */
static unsigned yields, yield_frames;
uint32_t dc_vm_zv_yield(void) {
    uint32_t need = 0, a = 0;
    for (int k = 0; k < 4 && !(a = dc_zr_vyield(&need)) && need; k++) {
        if (!npool) break;
        dc_zr_addframe((uint32_t)(uintptr_t)pool[--npool]); added++; yield_frames++;
    }
    if (!a) dc_zr_vabort();
    reap_all();
    yields += a != 0;
    return a;
}
static uint32_t inuse(void) { uint32_t vt; dc_zr_vblocks(&vt); return dc_zr_frames() * 32 + vt - dc_zr_free_blocks(); }
static uint16_t put_fit(uint32_t len);
static uint16_t put_ref(uint32_t len);
static void test_yield(void) {
    uint16_t v[32];
    uint32_t vt, vu;
    for (unsigned k = 0; k < 32; k++) v[k] = put_ref(16 * 2048 - 4 * k);   /* 32 x 16 blocks: VRAM full */
    vu = dc_zr_vblocks(&vt);
    CHECK(vu == vt && vt == NVF * 32 && dc_zr_frames() == 0, "yield: VRAM not full (%u of %u)", vu, vt);
    {   /* no pool frame: the release fails and leaves the store as it was (the zframe it picked takes blocks again) */
        unsigned np = npool;
        npool = 0;
        CHECK(dc_zvram_release(DC_ZV_FRAME) == 0 && vchunks == NVF, "yield: release without a pool frame");
        npool = np;
        free_ref(v[0]);
        v[0] = put_ref(16 * 2048);
        vu = dc_zr_vblocks(&vt);
        CHECK(v[0] && vu == vt && dc_zr_frames() == 0, "yield: after a failed release VRAM refused blocks (%u of %u)", vu, vt);
    }
    uint32_t u0 = inuse(), got = dc_zvram_release(NVF * DC_ZV_FRAME);
    vu = dc_zr_vblocks(&vt);
    CHECK(got == NVF * DC_ZV_FRAME && vt == 0 && vchunks == 0, "yield: released %u B, VRAM left %u blocks, chunks %u", got, vt, vchunks);
    CHECK(inuse() == u0 && dc_zr_frames() == NVF, "yield: blocks in use %u -> %u, pool frames %u", u0, inuse(), dc_zr_frames());
    for (unsigned k = 0; k < 32; k++) CHECK(check_ref(v[k]), "yield: entry %u after the release", k);
    CHECK(dc_zvram_release(DC_ZV_FRAME) == 0, "yield: a release with no zframe held freed VRAM");
    CHECK(dc_zvram_grow(8u << 20) == 0, "yield: grow inside the calm time");
    unsigned g = 0;
    for (int k = 0; k < 8; k++) { zv_host_ms += DC_ZV_CALM_MS; g += dc_zvram_grow(8u << 20); }
    vu = dc_zr_vblocks(&vt);
    CHECK(g == NVF && vt == NVF * 32 && vu == 0, "yield: grow took %u zframes back (VRAM %u of %u)", g, vu, vt);
    CHECK(dc_zvram_grow(DC_ZV_FRAME) == 0, "yield: grow with everything held");
    for (int k = 0; k < 64 && dc_zr_compact(); k++) reap_all();
    vu = dc_zr_vblocks(&vt);
    CHECK(vu == vt && dc_zr_frames() == 0 && inuse() == u0, "yield: compaction back into VRAM (%u of %u, %u pool frames)", vu, vt, dc_zr_frames());
    for (unsigned k = 0; k < 32; k++) { CHECK(check_ref(v[k]), "yield: entry %u back in VRAM", k); free_ref(v[k]); }
    reap_all();
    CHECK(inuse() == 0 && dc_zr_frames() == 0, "yield: store not empty after");
    /* empty zframes to the code slots: down to 4 empty ones, none back before fewer than 3 are, then all as the store fills */
    unsigned t = 0;
    while (t < 99 && dc_zvram_trim()) t++;
    dc_zr_vblocks(&vt);
    CHECK(t == NVF - 4 && vt == 4 * 32, "trim: %u zframes went, %u blocks left", t, vt);
    zv_host_ms += DC_ZV_CALM_MS;
    for (int k = 0; k < 80; k++) CHECK(!dc_zvram_grow(8u << 20), "trim: taken back at once");
    static uint16_t w[64]; unsigned nw = 0, back = 0;
    for (; nw < 64 && back < NVF - 4; nw++) {
        w[nw] = put_fit(30000);
        CHECK(!dc_zr_frames(), "trim: a pool frame although VRAM is free (entry %u)", nw);
        back += dc_zvram_grow(8u << 20);
    }
    dc_zr_vblocks(&vt);
    CHECK(back == NVF - 4 && vt == NVF * 32, "trim: %u zframes back", back);
    for (unsigned k = 0; k < nw; k++) { CHECK(check_ref(w[k]), "trim: entry %u", k); free_ref(w[k]); }
    reap_all();
}
/* the textures hold three zframes and VRAM is free again: the one given to the code slots must not come back on the next flip and go again */
static void test_trim_textures(void) {
    uint32_t vt; unsigned went = 0, back = 0, nw = 0, y0;
    static uint16_t w[96];
    for (; nw < 8; nw++) w[nw] = put_fit(30000);
    CHECK(dc_zvram_release(3 * DC_ZV_FRAME) == 3 * DC_ZV_FRAME, "trim textures: release");
    zv_host_ms += DC_ZV_CALM_MS; y0 = yields;
    for (int k = 0; k < 80; k++) { went += dc_zvram_trim(); back += dc_zvram_grow(8u << 20); }   /* as gs_pvr.c, once a flip */
    CHECK(went && !back && yields - y0 == went, "trim textures: %u went, %u back, %u moves", went, back, yields - y0);
    for (unsigned k = 0; k < nw; k++) CHECK(check_ref(w[k]), "trim textures: entry %u", k);
    for (dc_zr_vblocks(&vt); nw < 96 && vt < NVF * 32; nw++) { w[nw] = put_fit(30000); dc_zvram_grow(8u << 20); dc_zr_vblocks(&vt); }
    CHECK(vt == NVF * 32, "trim textures: %u blocks once the store is full", vt);
    for (unsigned k = 0; k < nw; k++) { CHECK(check_ref(w[k]), "trim textures: entry %u at the end", k); free_ref(w[k]); }
    reap_all();
}
/* plan item A: lent VRAM zframes (src/mem/dc_cold.c head slots; here plain 64 KiB frames) */
static uint16_t put_fit(uint32_t len) {          /* as dc_vmem: a pool frame only when the store cannot hold the entry */
    if (!dc_zr_fits(len)) { if (!npool) return 0; dc_zr_addframe((uint32_t)(uintptr_t)pool[--npool]); added++; }
    return put_ref(len);
}
static void test_lend(void) {
    enum { NL = 6, NE = 40 };
    uint8_t *lent[NL];
    uint16_t v[NE + 64];
    unsigned nv = 0, needs = 0;
    uint32_t vt, vu;
    for (unsigned k = 0; k < NE; k++) v[nv++] = put_fit(16 * 2048 - 4 * k);   /* VRAM full (32 x 16 blocks), then pool */
    uint32_t f0 = dc_zr_frames(), u0 = inuse();
    CHECK(f0 >= 4, "lend: no pool zframes in use (%u)", f0);
    for (unsigned k = 0; k < NL; k++) { lent[k] = frame32(); CHECK(dc_zr_vlend((uint32_t)(uintptr_t)lent[k]), "lend: vlend %u", k); }
    vu = dc_zr_vblocks(&vt);
    CHECK(dc_zr_vlent() == NL && vt == (NVF + NL) * 32 && inuse() == u0, "lend: %u lent, VRAM %u of %u", dc_zr_vlent(), vu, vt);
    zv_host_ms += DC_ZV_CALM_MS;
    uint32_t got = dc_zvram_release((NVF + NL) * DC_ZV_FRAME);   /* texture pressure: every zvram zframe, never a lent one */
    vu = dc_zr_vblocks(&vt);
    CHECK(got == NVF * DC_ZV_FRAME && dc_zr_vlent() == NL && vt == NL * 32 && inuse() == u0, "lend: release took %u B, lent %u, VRAM %u blocks",
          got, dc_zr_vlent(), vt);
    for (unsigned k = 0; k < nv; k++) CHECK(check_ref(v[k]), "lend: entry %u after the texture release", k);
    unsigned g = 0;
    for (int k = 0; k < 8; k++) { zv_host_ms += DC_ZV_CALM_MS; g += dc_zvram_grow(8u << 20); }
    CHECK(g == NVF, "lend: zvram grew back %u", g);
    uint32_t fm = dc_zr_frames();
    for (int k = 0; k < 64 && dc_zr_compact(); k++) reap_all();   /* migrate: pool zframes into the free (lent) VRAM */
    vu = dc_zr_vblocks(&vt);
    CHECK(dc_zr_frames() < fm && inuse() == u0, "lend: migration left %u of %u pool zframes (VRAM %u of %u)", dc_zr_frames(), fm, vu, vt);
    for (unsigned k = 0; k < nv; k++) CHECK(check_ref(v[k]), "lend: entry %u after the migration", k);
    while (dc_zr_free_blocks() >= 32 && nv < NE + 64) { uint16_t h = dc_zr_fits(8 * 2048) ? put_ref(8 * 2048 - 8) : 0; if (!h) break; v[nv++] = h; }
    unsigned np = npool;
    npool = 0;                                   /* no pool frame: every take needs one (fewer than 32 blocks free elsewhere) */
    for (unsigned k = 0; k < NL; k++) {
        uint32_t need = 0, u1 = inuse(), a = dc_zr_vtake((uint32_t)(uintptr_t)lent[k], &need);
        needs += !a && need;
        if (!a) {
            CHECK(dc_zr_excl() && !dc_zr_compact(), "lend: compaction ran while a take was pending");
            dc_zr_vabort();
        }
        CHECK(!a && need && !dc_zr_excl() && inuse() == u1 && dc_zr_vlent() == NL, "lend: take %u without room: a %08x need %u lent %u", k, a, need, dc_zr_vlent());
    }
    npool = np;
    for (unsigned k = 0; k < NL; k++) {          /* with pool frames: each lent zframe leaves */
        uint32_t need = 0, a = 0;
        for (int j = 0; j < 4 && !(a = dc_zr_vtake((uint32_t)(uintptr_t)lent[k], &need)) && need && npool; j++) { dc_zr_addframe((uint32_t)(uintptr_t)pool[--npool]); added++; }
        if (!a) dc_zr_vabort();
        reap_all();
        CHECK(a == (uint32_t)(uintptr_t)lent[k], "lend: take %u with pool frames: a %08x need %u", k, a, need);
        memset(lent[k], 0xDB, DC_ZV_FRAME);      /* the slot is the L2's again */
    }
    vu = dc_zr_vblocks(&vt);
    CHECK(dc_zr_vlent() == 0 && vt == NVF * 32, "lend: %u still lent, VRAM %u blocks", dc_zr_vlent(), vt);
    for (unsigned k = 0; k < nv; k++) { CHECK(check_ref(v[k]), "lend: entry %u after the takes", k); free_ref(v[k]); }
    reap_all();
    for (int k = 0; k < 64 && dc_zr_compact(); k++) reap_all();
    printf("zvram_rt: lent VRAM: %u zframes lent, %u pool zframes migrated, %u takes refused for room, %u entries\n", NL, fm - (fm > dc_zr_frames() ? dc_zr_frames() : fm), needs, nv);
    CHECK(needs == NL && inuse() == 0 && dc_zr_frames() == 0, "lend: refused takes %u, store after: %u blocks in use, %u pool frames", needs, inuse(), dc_zr_frames());
}
/* zframes given to the code slots while head slots are lent (a play), then the store fills at once and the lent ones go home (an area change, the play's
 * end) with nothing free but pool frames: nothing lost, never more than one step a call, and all back in VRAM later */
static void test_trim_lent(void) {
    enum { NL = 14, NE = 60 };
    uint8_t *lent[NL]; uint16_t v[NE]; uint32_t vt; unsigned t = 0, most = 0, g = 0;
    for (unsigned k = 0; k < NL; k++) { lent[k] = frame32(); CHECK(dc_zr_vlend((uint32_t)(uintptr_t)lent[k]), "trim lent: vlend %u", k); }
    while (t < 99 && dc_zvram_trim()) t++;
    dc_zr_vblocks(&vt);
    CHECK(t == NVF - 4 && vt == (NL + 4) * 32, "trim lent: %u went, %u blocks (4 own ones stay)", t, vt);
    zv_host_ms += DC_ZV_CALM_MS;
    for (unsigned k = 0; k < NE; k++) {          /* more than all the VRAM holds, no flip in between */
        v[k] = put_fit(16 * 2048 - 4 * k);
        CHECK(v[k], "trim lent: entry %u refused", k);
    }
    const uint32_t u0 = inuse();
    for (unsigned k = 0; k < NL; k++) {
        uint32_t need = 0, a = 0;
        for (int j = 0; j < 4 && !(a = dc_zr_vtake((uint32_t)(uintptr_t)lent[k], &need)) && need && npool; j++) { dc_zr_addframe((uint32_t)(uintptr_t)pool[--npool]); added++; }
        if (!a) dc_zr_vabort();
        reap_all();
        CHECK(a == (uint32_t)(uintptr_t)lent[k], "trim lent: take %u", k);
        memset(lent[k], 0xDB, DC_ZV_FRAME);
    }
    CHECK(inuse() == u0, "trim lent: %u blocks -> %u", u0, inuse());
    for (unsigned k = 0; k < NE; k++) CHECK(check_ref(v[k]), "trim lent: entry %u after the takes", k);
    const uint32_t f0 = dc_zr_frames();
    for (int k = 0; k < 80; k++) { const unsigned n = dc_zvram_grow(8u << 20); g += n; if (n > most) most = n; while (dc_zr_compact()) reap_all(); }
    dc_zr_vblocks(&vt);
    CHECK(g == t && most <= DC_ZV_STEP && vt == NVF * 32 && dc_zr_frames() < f0, "trim lent: %u back, %u at once, pool frames %u -> %u", g, most, f0, dc_zr_frames());
    for (unsigned k = 0; k < NE; k++) { CHECK(check_ref(v[k]), "trim lent: entry %u at the end", k); free_ref(v[k]); }
    reap_all();
    printf("zvram_rt: given to the code slots: %u zframes, back %u, at most %u a call; pool frames %u -> 0 at the end\n", t, g, most, f0);
}
/* empty zframes all over the range, some given to the code slots: the rest is still one run, and a 600 KiB request finds it */
static void test_trim_run(void) {
    uint16_t v[2 * NVF]; uint32_t vt; unsigned t = 0, g = 0, n = 0;
    for (unsigned k = 0; k < 2 * NVF; k++) v[k] = put_ref(16 * 2048 - 4 * k);   /* two a zframe */
    for (unsigned k = 0; k < NVF; k++) if (k % 3 == 1 || k == 8 || k == 11) { free_ref(v[2 * k]); free_ref(v[2 * k + 1]); v[2 * k] = v[2 * k + 1] = 0; }
    while (t < 99 && dc_zvram_trim()) t++;
    dc_zr_vblocks(&vt);
    CHECK(t == 3 && vt == (NVF - t) * 32 && NVF - t >= 10, "trim run: %u went, %u blocks", t, vt);
    {   uint32_t a[DC_ZV_MAX], lo = ~0u, hi = 0; const uint32_t m = dc_zvram_frames(a);
        for (uint32_t k = 0; k < m; k++) { if (a[k] < lo) lo = a[k]; if (a[k] > hi) hi = a[k]; }
        CHECK(m == NVF - t && hi - lo <= (m - 1) * DC_ZV_BLK, "trim run: the %u held lie over %u KiB", m, (hi - lo) >> 10);
    }
    CHECK(dc_zvram_release_run(600u << 10) >= 600u << 10, "trim run: no run of 600 KiB after %u trims", t);
    for (unsigned k = 0; k < 2 * NVF; k++) CHECK(!v[k] || check_ref(v[k]), "trim run: entry %u", k);
    zv_host_ms += DC_ZV_CALM_MS;
    for (int k = 0; k < 80; k++) { g += dc_zvram_grow(8u << 20); while (dc_zr_compact()) reap_all(); zv_host_ms += DC_ZV_CALM_MS; }
    dc_zr_vblocks(&vt);
    CHECK(dc_zr_frames() == 0 && g >= 9 /* 3 empty ones are enough while any is given away */, "trim run: %u back, %u pool frames", g, dc_zr_frames());
    for (; n < 64 && vt < NVF * 32; n++) {               /* all back for the tests below: the store has to fill */
        static uint16_t w[64];
        w[n] = put_fit(30000); dc_zvram_grow(8u << 20); dc_zr_vblocks(&vt);
        if (vt == NVF * 32 || n == 63) for (unsigned k = 0; k <= n; k++) { CHECK(check_ref(w[k]), "trim run: filler %u", k); free_ref(w[k]); }
    }
    CHECK(vt == NVF * 32, "trim run: %u blocks at the end", vt);
    for (unsigned k = 0; k < 2 * NVF; k++) free_ref(v[k]);
    reap_all();
    printf("zvram_rt: %u zframes given from one end: 600 KiB in one run beside them\n", t);
}
/* a large VRAM request refused for fragmentation (gs_pvr.c: a 600 KiB screen capture buffer): dc_zvram_release_run
 * through a dc_vm_zv_yield_at stand-in (src/mem/dc_vmem.c's loop over the test's pool frames) */
uint32_t dc_vm_zv_yield_at(uint32_t a) {
    uint32_t need = 0, r = 0;
    for (int k = 0; k < 4 && !(r = dc_zr_vyield_at(a, &need)) && need; k++) {
        if (!npool) break;
        dc_zr_addframe((uint32_t)(uintptr_t)pool[--npool]); added++; yield_frames++;
    }
    if (!r) dc_zr_vabort();
    reap_all();
    yields += r != 0;
    return r;
}
static void test_run(void) {
    uint16_t v[32];
    uint32_t vt, vu, a[DC_ZV_MAX], s[DC_ZV_MAX];
    for (unsigned k = 0; k < 32; k++) v[k] = put_ref(16 * 2048 - 4 * k);   /* VRAM full */
    for (unsigned k = 1; k < 32; k += 3) { free_ref(v[k]); v[k] = 0; }    /* zframes with fewer blocks in use */
    unsigned n = dc_zvram_frames(a), m = 0;
    CHECK(n == NVF, "run: %u zframes held", n);
    for (unsigned k = 0; k < n; k++) { unsigned j = m++; while (j && s[j - 1] > a[k]) { s[j] = s[j - 1]; j--; } s[j] = a[k]; }
    unsigned best = 0, bu = ~0u, nr = (614400u + 64u + DC_ZV_FRAME - 1u) / DC_ZV_FRAME;   /* 10 */
    for (unsigned i = 0; i + nr <= m; i++) {     /* the expected run: fewest blocks in use, the highest of equals */
        unsigned u = 0;
        for (unsigned k = 0; k < nr; k++) u += dc_zr_vused(s[i + k]);
        if (u <= bu) { bu = u; best = i; }
    }
    CHECK(s[m - 1] - s[0] == (m - 1) * DC_ZV_FRAME, "run: the zframes are not one range");
    uint32_t u0 = inuse(), y0 = yields;
    CHECK(dc_zvram_release_run(NVF * DC_ZV_FRAME + 1) == 0 && vchunks == NVF && yields == y0, "run: a run longer than the zframes held");
    uint32_t got = dc_zvram_release_run(614400);
    vu = dc_zr_vblocks(&vt);
    CHECK(got == nr * DC_ZV_FRAME && vchunks == NVF - nr && vt == (NVF - nr) * 32 && inuse() == u0,
          "run: released %u B (want %u), chunks %u, VRAM %u blocks, in use %u -> %u", got, nr * DC_ZV_FRAME, vchunks, vt, u0, inuse());
    {   /* the zframes still held: exactly those outside the expected run */
        uint32_t h[DC_ZV_MAX]; unsigned nh = dc_zvram_frames(h), bad = 0;
        for (unsigned k = 0; k < nh; k++) bad += h[k] >= s[best] && h[k] <= s[best + nr - 1];
        CHECK(nh == NVF - nr && !bad, "run: %u held, %u inside the run [%u, %u)", nh, bad, best, best + nr);
    }
    for (unsigned k = 0; k < 32; k++) if (v[k]) CHECK(check_ref(v[k]), "run: entry %u after the run", k);
    unsigned g = 0;
    for (int k = 0; k < 8; k++) { zv_host_ms += DC_ZV_CALM_MS; g += dc_zvram_grow(8u << 20); }
    for (int k = 0; k < 64 && dc_zr_compact(); k++) reap_all();
    vu = dc_zr_vblocks(&vt);
    CHECK(g == nr && vt == NVF * 32 && inuse() == u0 && dc_zr_frames() == 0, "run: grew back %u, VRAM %u of %u, pool zframes %u", g, vu, vt, dc_zr_frames());
    for (unsigned k = 0; k < 32; k++) if (v[k]) { CHECK(check_ref(v[k]), "run: entry %u back in VRAM", k); free_ref(v[k]); }
    reap_all();
    printf("zvram_rt: large request: %u adjacent zframes from #%u of %u (%u blocks moved)\n", nr, best, m, bu);
    CHECK(inuse() == 0 && dc_zr_frames() == 0, "run: store not empty after");
}
/* i30 grow probes: VRAM comes back only inside the boot zframes' range (other tenants took part of it: a block KOS
 * places elsewhere goes straight back), and after a failed probe the next one waits for DC_ZV_BLK more free VRAM than the
 * lowest value seen since, or 64 grow calls */
/* bench29b: textures took every zvram zframe, code slots grew into the whole boot range during the calm time. The heap has no block of the
 * range any more: the code slots (here a list) give one a call, while the store holds zframes in main RAM and its VRAM is full */
static void *code[NVF];
static unsigned ncode, ngive;
uint32_t dc_cold_l2_give(uint32_t lo, uint32_t hi) {
    ngive++;
    for (unsigned k = 0; k < ncode; k++) {
        const uint32_t a = (uint32_t)(uintptr_t)code[k];
        if (a >= lo && a < hi) { code[k] = code[--ncode]; return a; }
    }
    return 0;
}
static void test_code_slots(void) {
    uint16_t v[8];
    uint32_t vt, vu;
    for (unsigned k = 0; k < 8; k++) v[k] = put_ref(16 * 2048 - 4 * k);      /* 4 zframes' worth */
    const uint32_t u0 = inuse();
    CHECK(dc_zvram_release(NVF * DC_ZV_FRAME) == NVF * DC_ZV_FRAME && vchunks == 0, "code: release of all (chunks %u)", vchunks);
    for (ncode = 0; ncode < NVF; ) code[ncode++] = zv_host_alloc(DC_ZV_FRAME);
    const unsigned f0 = dc_zr_frames();
    CHECK(f0 >= 4, "code: %u zframes in main RAM (want 4)", f0);
    CHECK(dc_zvram_grow(0) == 0 && ngive == 0, "code: taken inside the calm time");
    zv_host_ms += DC_ZV_CALM_MS;
    for (unsigned c = 0; c < 200; c++) {
        CHECK(dc_zvram_grow(c & 1 ? 8u << 20 : 0) <= 1, "code: more than one a call");
        while (dc_zr_compact()) reap_all();
    }
    vu = dc_zr_vblocks(&vt);
    CHECK(dc_zr_frames() == 0 && vt == 4 * 32 && ncode == NVF - 4 && vu == u0 && inuse() == u0, "code: %u zframes in main RAM (want 0), VRAM %u of %u blocks (want 4 zframes), %u code slots", dc_zr_frames(), vu, vt, ncode);
    for (unsigned k = 0; k < 8; k++) { CHECK(check_ref(v[k]), "code: entry %u damaged", k); free_ref(v[k]); }
    const unsigned nc = ncode;                           /* nothing in the range to give: asked once in 64 calls */
    uint16_t w[14];
    ncode = 0;
    for (unsigned k = 0; k < 14; k++) { if (!dc_zr_fits(32000)) { dc_zr_addframe((uint32_t)(uintptr_t)pool[--npool]); added++; } w[k] = put_ref(32000); }
    CHECK(dc_zr_frames() > 0, "code: setup, no zframe in main RAM");
    ngive = 0;
    for (unsigned c = 0; c < 640; c++) dc_zvram_grow(0);
    CHECK(ngive == 10, "code: asked %u times in 640 calls (want 10)", ngive);
    for (unsigned k = 0; k < 14; k++) { CHECK(check_ref(w[k]), "code: entry %u damaged", k); free_ref(w[k]); }
    for (unsigned k = 0; k < nc; k++) zv_host_free(code[k]);
    for (unsigned c = 0; c < 80; c++) dc_zvram_grow(8u << 20);
    dc_zr_vblocks(&vt);
    CHECK(vt == NVF * 32, "code: %u VRAM blocks after the slots left (want all)", vt);
    reap_all();
    printf("zvram_rt: code slots in the boot range: %u of %u zframes in main RAM left it\n", f0, f0);
}
static int in_boot(const void *p) { return (const uint8_t *)p >= vlo && (const uint8_t *)p + DC_ZV_FRAME <= vlo + NVF * DC_ZV_FRAME; }
static void test_probe(void) {
    uint16_t v[32];
    uint32_t vt, vu;
    for (unsigned k = 0; k < 32; k++) v[k] = put_ref(16 * 2048 - 4 * k);   /* VRAM full */
    uint32_t u0 = inuse();
    CHECK(dc_zvram_release(4 * DC_ZV_FRAME) == 4 * DC_ZV_FRAME && vchunks == NVF - 4, "probe: release of 4 zframes (chunks %u)", vchunks);
    void *tex[2] = { zv_host_alloc(DC_ZV_FRAME), zv_host_alloc(DC_ZV_FRAME) };   /* textures take 2 of the 4 holes */
    CHECK(in_boot(tex[0]) && in_boot(tex[1]), "probe: setup (texture blocks outside the boot range)");
    zv_host_ms += DC_ZV_CALM_MS;
    const uint32_t F = 8u << 20;
    unsigned a0 = nalloc, g = dc_zvram_grow(F);
    CHECK(g == 2 && nalloc == a0 + 3 && vchunks == NVF, "probe: grow took %u holes (want 2) in %u allocations (want 3: the "
          "third outside the range goes back), chunks %u", g, nalloc - a0, vchunks);
    const uint32_t fr = F - 2 * DC_ZV_BLK, lo = fr - (1u << 20);   /* the caller's next snapshot: 2 zframes less free */
    a0 = nalloc;
    CHECK(dc_zvram_grow(fr) == 0 && dc_zvram_grow(fr + DC_ZV_BLK - 1) == 0 && nalloc == a0, "probe: retried without more free VRAM");
    CHECK(dc_zvram_grow(lo) == 0 && dc_zvram_grow(lo + DC_ZV_BLK - 1) == 0 && nalloc == a0,
          "probe: retried below the lowest free VRAM + one zframe");
    CHECK(dc_zvram_grow(lo + DC_ZV_BLK) == 0 && nalloc == a0 + 1, "probe: no retry with one zframe more free VRAM than the low");
    a0 = nalloc;
    unsigned k = 0;
    while (k < 200 && nalloc == a0) { dc_zvram_grow(lo); k++; }
    CHECK(k == 64, "probe: retry after %u grow calls at the same free VRAM (want 64)", k);
    zv_host_free(tex[1]); zv_host_free(tex[0]);                              /* the textures leave: the holes come back */
    a0 = nalloc; g = dc_zvram_grow(F);
    CHECK(g == 2 && nalloc == a0 + 2 && vchunks == NVF, "probe: grow after the textures left took %u (want 2), chunks %u", g, vchunks);
    CHECK(dc_zvram_grow(F) == 0, "probe: grow with every zframe held");
    for (int j = 0; j < 64 && dc_zr_compact(); j++) reap_all();
    vu = dc_zr_vblocks(&vt);
    CHECK(vt == NVF * 32 && inuse() == u0, "probe: VRAM %u blocks, in use %u -> %u", vt, u0, inuse());
    { uint32_t a[DC_ZV_MAX]; unsigned na = dc_zvram_frames(a), bad = 0;
      for (unsigned j = 0; j < na; j++) bad += !in_boot((void *)(uintptr_t)a[j]);
      CHECK(na == NVF && !bad, "probe: %u zframes, %u outside the boot range", na, bad); }
    for (unsigned j = 0; j < 32; j++) { CHECK(check_ref(v[j]), "probe: entry %u", j); free_ref(v[j]); }
    reap_all();
    CHECK(inuse() == 0 && dc_zr_frames() == 0, "probe: store not empty after");
}
static void test_compact_chain(void) {
    uint16_t v[32], sg[32];
    uint32_t vt, vu;
    for (unsigned k = 0; k < 32; k++) v[k] = put_ref(16 * 2048);            /* 32 x 16 blocks: VRAM full */
    vu = dc_zr_vblocks(&vt);
    CHECK(vu == vt && dc_zr_frames() == 0, "chain: VRAM not full (%u of %u)", vu, vt);
    dc_zr_addframe((uint32_t)(uintptr_t)pool[--npool]);                     /* A: 8 + 16 + 6 + 2 blocks */
    uint16_t x = put_ref(8 * 2048), y = put_ref(16 * 2048), y2 = put_ref(6 * 2048), z = put_ref(2 * 2048);
    dc_zr_addframe((uint32_t)(uintptr_t)pool[--npool]);                     /* B: 32 one-block entries */
    for (unsigned k = 0; k < 32; k++) sg[k] = put_ref(1000);
    for (unsigned k = 0; k < 32; k += 2) free_ref(sg[k]);                   /* B: every other block free */
    free_ref(z);                                                           /* A: its last 2 blocks free */
    uint16_t c = put_ref(4 * 2048 - 100);              /* no 4-block run anywhere: A's 2 blocks, then 2 of B's */
    free_ref(y); free_ref(y2);                         /* A: 10 blocks in use, the emptiest pool zframe */
    uint32_t f0 = dc_zr_frames(), r0 = reaped;
    int done = dc_zr_compact();
    reap_all();
    CHECK(done && reaped == r0 + 1 && dc_zr_frames() == f0 - 1, "chain: compaction done %d, reaped %u, frames %u -> %u",
          done, reaped - r0, f0, dc_zr_frames());
    CHECK(check_ref(c), "chain: the entry across two pool zframes after compaction");
    CHECK(check_ref(x), "chain: the entry moved whole");
    for (unsigned k = 1; k < 32; k += 2) CHECK(check_ref(sg[k]), "chain: one-block entry %u", k);
    for (unsigned k = 0; k < 32; k++) CHECK(check_ref(v[k]), "chain: VRAM entry %u", k);
    vu = dc_zr_vblocks(&vt);
    CHECK(vu == vt, "chain: compaction changed VRAM (%u of %u)", vu, vt);
    for (unsigned k = 1; k < 32; k += 2) free_ref(sg[k]);
    for (unsigned k = 0; k < 32; k++) free_ref(v[k]);
    free_ref(x); free_ref(c);
    reap_all();
    vu = dc_zr_vblocks(&vt);
    CHECK(vu == 0 && dc_zr_frames() == 0, "chain: store not empty after (VRAM %u, frames %u)", vu, dc_zr_frames());
}
extern volatile uint32_t dc_zv_poke;
static int counts(uint32_t rewr, uint32_t bad, uint32_t rd, uint32_t stuck) {   /* since the last call */
    static uint32_t l[4];
    const uint32_t c[4] = { dc_perf_vf[DCV_ANON], dc_perf_vf[DCV_ANBAD], dc_perf_vf[DCV_ANRD], dc_perf_vf[DCV_ANSTUCK] };
    const int ok = c[0] - l[0] == rewr && c[1] - l[1] == bad && c[2] - l[2] == rd && c[3] - l[3] == stuck && !dc_zv_poke;
    if (!ok) printf("counts +%u +%u +%u +%u poke %u\n", c[0] - l[0], c[1] - l[1], c[2] - l[2], c[3] - l[3], dc_zv_poke);
    memcpy(l, c, sizeof l); dc_zv_poke = 0;
    return ok;
}
static int data_ok(uint16_t h, int want_bad) {
    int bad = -1;
    const uint8_t *p = dc_zr_data(h, got, &bad);
    return bad == want_bad && !memcmp(p, refd[h], refn[h]) == !want_bad;
}
static uint8_t *vfind(const uint8_t *d, uint32_t n) { for (uint8_t *p = vlo; p + n <= vhi; p += 32) if (!memcmp(p, d, n)) return p; return NULL; }
static void test_faults(void) {
    static const uint32_t ln[] = { 28, 32, 60, 2048, 5000, 16 * 2048 - 4 };
    uint32_t vt, vu0 = dc_zr_vblocks(&vt);
    counts(0, 0, 0, 0);
    for (unsigned k = 0; k < sizeof ln / sizeof ln[0]; k++) {
        dc_zv_poke = 1;
        uint16_t h = put_ref(ln[k]);
        CHECK(counts(1, 0, 0, 0) && data_ok(h, 0) && counts(0, 0, 0, 0), "faults: damaged line, %u B", ln[k]);
        dc_zv_poke = 2;
        uint16_t g = put_ref(ln[k]);
        CHECK(counts(1, 0, 0, 1) && data_ok(g, 0) && data_ok(h, 0) && dc_zr_vblocks(&vt) == vu0 + 2 * ((ln[k] + 2047) / 2048),
              "faults: block that stays wrong, %u B", ln[k]);
        if (ln[k] >= 32) { dc_zv_poke = 3; CHECK(data_ok(h, 0) && counts(0, 0, 1, 0), "faults: misread, %u B", ln[k]); }
        uint8_t *v = vfind(refd[h], ln[k] < 2048 ? ln[k] : 2048);
        CHECK(v != NULL, "faults: entry not found in VRAM");
        if (v) { v[ln[k] < 2048 ? ln[k] / 2 : 1500] ^= 4; CHECK(data_ok(h, 1) && counts(0, 1, 0, 0), "faults: damage after the write, %u B", ln[k]); }
        CHECK(dc_zvram_release(NVF * DC_ZV_FRAME) == NVF * DC_ZV_FRAME, "faults: release");   /* both now in RAM */
        CHECK(data_ok(g, 0) && counts(0, 0, 0, 0) && data_ok(h, 1) && counts(0, 1, 0, 0), "faults: damage after a move to RAM, %u B", ln[k]);
        for (int j = 0; j < 8; j++) { zv_host_ms += DC_ZV_CALM_MS; dc_zvram_grow(8u << 20); }
        dc_zv_poke = 1;
        for (int j = 0; j < 64 && dc_zr_compact(); j++) reap_all();                          /* and in VRAM again */
        CHECK(data_ok(g, 0) && counts(1, 0, 0, 0), "faults: damaged line in a move, %u B", ln[k]);
        dc_zv_poke = 3;
        if (ln[k] >= 32) { dc_zvram_release(NVF * DC_ZV_FRAME); CHECK(data_ok(g, 0) && counts(0, 0, 1, 0), "faults: misread in a move, %u B", ln[k]);
            for (int j = 0; j < 8; j++) { zv_host_ms += DC_ZV_CALM_MS; dc_zvram_grow(8u << 20); }
            for (int j = 0; j < 64 && dc_zr_compact(); j++) reap_all(); }
        dc_zv_poke = 0;
        free_ref(h); free_ref(g); reap_all();
    }
    static uint32_t pg[16384 + 2], o1[16384 + 16], o2[16384 + 16];
    static uint8_t z[DC_ZR_MAXLEN + 64], zb[DC_ZR_MAXLEN + 64];
    for (uint32_t i = 0; i < 16384; ) {              /* runs copied from before, new words between them */
        uint32_t c = 1 + rnd() % 40, off = 1 + rnd() % 900;
        if (off <= i && rnd() % 4) while (c-- && i < 16384) { pg[i] = pg[i - off]; i++; } else pg[i++] = rnd();
    }
    uint32_t n = dc_lz_compress((const uint8_t *)pg, z, DC_ZR_MAXLEN), bad = 0;
    CHECK(n, "bad decoder: test page not compressed");
    if (!n) return;
    memset(o2, 0xC3, sizeof o2);
    dc_lz_decompress(z, n, (uint8_t *)o1); dc_lz_decompress_bad(z, n, (uint8_t *)(o2 + 8), DC_ZR_PAGE);
    CHECK(!memcmp(o1, pg, DC_ZR_PAGE) && !memcmp(o2 + 8, pg, DC_ZR_PAGE), "bad decoder: good input");
    for (int t = 0; t < 3000; t++) {
        memcpy(zb, z, n);
        for (uint32_t k = 1 + rnd() % 40; k; k--) zb[t & 1 ? n - 1 - rnd() % (n / 8) : rnd() % n] = (uint8_t)rnd();
        memset(o2, 0xC3, sizeof o2);
        dc_lz_decompress_bad(zb, n - (t % 5) * 4, (uint8_t *)(o2 + 8), DC_ZR_PAGE);
        for (int k = 0; k < 8; k++) bad += o2[k] != 0xC3C3C3C3u || o2[8 + 16384 + k] != 0xC3C3C3C3u;
    }
    CHECK(!bad, "bad decoder: wrote outside its destination");
    CHECK(inuse() == 0, "faults: store not empty after");
}
int main(void) {
    if (dc_zvram_init(NVF * DC_ZV_FRAME) != NVF) { printf("FAIL: dc_zvram_init\n"); return 1; }
    CHECK(dc_perf_vtest == 1 && !dc_perf_vf[DCV_ANON], "boot self-test");
    test_copies();
    static uint8_t meta[DC_ZR_PAGE - DC_ZR_MAXLEN];
    if (dc_zr_init(meta, sizeof meta)) { printf("FAIL: dc_zr_init\n"); return 1; }
    uint32_t vt, vu = dc_zr_vblocks(&vt);
    CHECK(vt == NVF * 32 && vu == 0 && dc_zr_frames() == 0, "VRAM zframes not registered (%u/%u)", vu, vt);
    for (unsigned k = 0; k < 64; k++) pool[npool++] = frame32();
    test_compact_chain();
    unsigned long chain_fails = fails;
    test_faults();
    printf("zvram_rt: injected faults: %s\n", fails == chain_fails ? "ok" : "FAIL");
    test_yield();
    test_lend();
    test_trim_textures();
    test_trim_lent();
    test_trim_run();
    test_run();
    test_probe();
    test_code_slots();
    unsigned long yield_fails = fails - chain_fails, rel = 0, relb = 0, grown = 0;
    unsigned long puts = 0, gets = 0, reads = 0, vput = 0, ptrs = 0, compacts = 0, emptied = 0, tovram = 0;
    static uint16_t live[NH];
    unsigned nlive = 0;
    for (long op = 0; op < 200000; op++) {
        uint32_t r = rnd() % 100;
        unsigned li = nlive ? rnd() % nlive : 0;
        uint32_t h = nlive ? live[li] : 0;
        unsigned lim = op & 0x4000 ? 200u : 60u;      /* live entries above / below the VRAM capacity (~90 of ~11 KB):
                                                        * pool frames are added, then reaped */
        if (r < 30) {                                /* put (sizes skewed small, as compressed pages: ~15 KB) */
            if (nlive >= lim) r = 99;                /* -> free */
        }
        if (r < 30) {
            uint32_t len = (rnd() % 4 == 0 ? 4 + rnd() % 64 : 4 + rnd() % DC_ZR_MAXLEN) & ~3u;
            for (uint32_t i = 0; i < len; i++) src[i] = (uint8_t)rnd();
            uint32_t used_before = dc_zr_vblocks(&vt), vfree_before = vt - used_before, nb = (len + 2047) / 2048;
            if (!dc_zr_fits(len)) {
                CHECK(vfree_before < nb, "pool frame added while VRAM could hold the entry");
                if (!npool) continue;
                dc_zr_addframe((uint32_t)(uintptr_t)pool[--npool]); added++;
            }
            uint16_t e = dc_zr_put(src, len);
            if (!e) { reap_all(); continue; }        /* handles exhausted */
            CHECK(!refd[e], "handle %u handed out twice", e);
            refd[e] = malloc(len); memcpy(refd[e], src, len); refn[e] = len; puts++; live[nlive++] = e;
            if (nb <= vfree_before) { vput++; CHECK(dc_zr_vblocks(&vt) == used_before + nb, "entry %u (%u blocks) not in VRAM with %u free", e, nb, vfree_before); }
        } else if (r < 55) {                         /* get / ptr */
            if (!h) continue;
            CHECK(dc_zr_len(h) == refn[h], "len %u != %u", dc_zr_len(h), refn[h]);
            const uint8_t *p = dc_zr_ptr(h);
            if (p) { ptrs++; CHECK(!in_vram(p), "dc_zr_ptr into VRAM"); CHECK(!memcmp(p, refd[h], refn[h]), "ptr data"); }
            memset(got, 0xEE, sizeof got);
            CHECK(dc_zr_get(h, got) == refn[h] && !memcmp(got, refd[h], refn[h]), "get data h %u len %u", h, refn[h]);
            gets++;
        } else if (r < 70) {                         /* partial read (sub-page restores: 32 B, a stream, 8 B) */
            if (!h) continue;
            uint32_t off = rnd() % refn[h], n = rnd() % (refn[h] - off + 1);
            if (rnd() & 1) { off &= ~3u; n &= ~3u; }
            memset(got, 0xEE, sizeof got);
            dc_zr_read(h, off, got + 3, n);
            CHECK(!memcmp(got + 3, refd[h] + off, n) && got[2] == 0xEE && got[3 + n] == 0xEE, "read h %u off %u n %u", h, off, n);
            reads++;
        } else if (r == 72 || r == 73) {             /* i25: texture pressure (1-2 zframes), later a flip with free VRAM */
            uint32_t u0 = inuse(), vt0, vt1;
            dc_zr_vblocks(&vt0);
            if (r == 72) {
                uint32_t got = dc_zvram_release((1 + rnd() % 2) * DC_ZV_FRAME - 100);
                dc_zr_vblocks(&vt1);
                rel += got != 0; relb += got;
                CHECK(vt0 - vt1 == got / DC_ZV_FRAME * 32 && vchunks * 32 == vt1, "release of %u B: VRAM %u -> %u blocks, chunks %u", got, vt0, vt1, vchunks);
            } else {
                zv_host_ms += 700;
                grown += dc_zvram_grow(rnd() % (2u << 20));
                dc_zr_vblocks(&vt1);
                CHECK(vt1 >= vt0 && vchunks * 32 == vt1, "grow: VRAM %u -> %u blocks, chunks %u", vt0, vt1, vchunks);
            }
            CHECK(inuse() == u0, "VRAM %s changed the blocks in use (%u -> %u)", r == 72 ? "release" : "grow", u0, inuse());
            if (h) CHECK(check_ref(h), "entry %u after a VRAM %s", h, r == 72 ? "release" : "grow");
        } else if (r < 72) {                         /* compaction (anon_evict in idle time), then the reap loop */
            uint32_t vu0 = dc_zr_vblocks(&vt), f0 = dc_zr_frames(), fb0 = dc_zr_free_blocks(), r0 = reaped;
            uint32_t inuse0 = f0 * 32 + vt - fb0;
            int done = dc_zr_compact();
            reap_all();
            uint32_t vu1 = dc_zr_vblocks(&vt), f1 = dc_zr_frames(), fb1 = dc_zr_free_blocks();
            compacts++; emptied += (unsigned long)done; tovram += vu1 - vu0;
            CHECK(vu1 >= vu0, "compaction took blocks out of VRAM (%u -> %u)", vu0, vu1);
            CHECK(f1 * 32 + vt - fb1 == inuse0, "compaction changed the blocks in use (%u -> %u)", inuse0, f1 * 32 + vt - fb1);
            CHECK(!done || (reaped > r0 && f1 < f0), "compaction emptied a zframe but no pool frame came back");
        } else {                                     /* free */
            if (!h) continue;
            dc_zr_free(h); free(refd[h]); refd[h] = 0; live[li] = live[--nlive];
            reap_all();
        }
    }
    for (unsigned k = 0; k < nlive; k++) {
        uint32_t h = live[k];
        memset(got, 0xEE, sizeof got);
        CHECK(dc_zr_get(h, got) == refn[h] && !memcmp(got, refd[h], refn[h]), "final get h %u len %u", h, refn[h]);
    }
    CHECK(emptied > 0 && tovram > 0, "compaction not exercised (emptied %lu, blocks to VRAM %lu)", emptied, tovram);
    vu = dc_zr_vblocks(&vt);
    printf("zvram_rt: puts %lu (%lu whole in VRAM) gets %lu (%lu direct, RAM) reads %lu; compactions %lu (%lu emptied, "
           "%lu blocks to VRAM); pool frames added %u reaped %u, in use %u; VRAM %u of %u blocks; %lu failures\n",
           puts, vput, gets, ptrs, reads, compacts, emptied, tovram, added, reaped, (unsigned)dc_zr_frames(), vu, vt, fails);
    printf("zvram_rt: chain across pool zframes + compaction: %s\n", chain_fails ? "FAIL" : "ok");
    printf("zvram_rt: VRAM yield: directed %s; random %lu releases (%lu KiB), %lu zframes grown back, %u yields took %u "
           "pool frames\n", yield_fails ? "FAIL" : "ok", rel, relb >> 10, grown, yields, yield_frames);
    CHECK(rel > 50 && grown > 50, "yield not exercised (%lu releases, %lu grown)", rel, grown);
    return fails != 0;
}
