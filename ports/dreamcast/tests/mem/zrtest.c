/* zrtest: DC-side check of the SH-4 zram codec paths against the C reference (src/mem/dc_zram.c included).
 * Pages: synthetic patterns (zero runs, fills, offsets 1-3, short and long matches, sparse words in noise) plus real
 * game data embedded at build time (ZT_DATA: a file whose 64 KiB pages are used, e.g. PSDATA.BIN or COLD.BIN).
 * Per page: compress -> C decode and asm decode must both give the page back; the compressor (lz_seg_sh4 inside) must
 * give the same bytes, refusals and hash table as its all-C twin (lz_compress_n_c) from the same starting table, also on
 * 160 more pages at 4 caps (compress_same). Prints TEST lines and the time per page of each path. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <malloc.h>
#include <arch/timer.h>
#include "../../src/mem/dc_zram.c"

#ifdef ZT_DATA
__asm__("    .section .rodata.ztdata,\"a\"\n    .align 5\n    .global _zt_data\n_zt_data:\n    .incbin \"" ZT_DATA "\"\n"
        "    .global _zt_data_end\n_zt_data_end:\n    .previous\n");
extern const uint8_t zt_data[], zt_data_end[];
#endif
static int fails;
#define CHECK(name, cond, ...) do { if (cond) printf("TEST %s PASS\n", name); else { fails++; printf("TEST %s FAIL ", name); printf(__VA_ARGS__); printf("\n"); } } while (0)
static uint32_t rnd = 2463534242u;
static uint32_t xr(void) { rnd ^= rnd << 13; rnd ^= rnd >> 17; rnd ^= rnd << 5; return rnd; }

static void synth(uint32_t *w, unsigned kind) {   /* kind >= 5: records */
    unsigned i = 0;
    switch (kind) {
    case 0: memset(w, 0, DC_ZR_PAGE); w[16383] = 1; break;                       /* zero page + 1 word at the end */
    case 1: for (i = 0; i < 16384; i++) w[i] = i * 3u; break;                       /* ramp: incompressible to LZ */
    case 2: for (i = 0; i < 16384; i++) w[i] = (i >> 3) * 3u; break;                /* runs of 8 */
    case 3: for (i = 0; i < 16384; i++) w[i] = (i % 2) ? 0x11111111u : 0x22222222u; break;   /* offset 2 */
    case 4: for (i = 0; i < 16384; i++) w[i] = 0xA0000000u + i % 3; break;          /* offset 3 */
    default: {                                                                       /* game-like records: struct copies with a few fields changed */
        uint32_t lit = 2 + kind % 7, rec = 8 + (kind * 5) % 24;   /* noise words per record, record length */
        while (i < 16384) {
            uint32_t r = xr();
            if (i >= 4 * rec && (r & 3)) {                       /* a record like an earlier one (offset = whole records) */
                uint32_t o = rec * (1 + (xr() % (i / rec < 64 ? i / rec : 64)));
                for (uint32_t k = 0; k < rec && i < 16384; k++, i++) w[i] = (k < lit && (xr() & 1)) ? xr() & 0x00FFFFFCu : w[i - o];
            } else for (uint32_t k = 0; k < rec && i < 16384; k++, i++)
                w[i] = (r >> 8) & 1 ? 0 : k < lit ? xr() : (k & 1) ? 0x3F800000u + (xr() & 0xF00) : 0x0C100000u + (xr() & 0xFC);
        }
    }
    }
}
#include <arch/mmu.h>
int main(int argc, char **argv) {
    (void)argc; (void)argv;
    mmu_init_basic();   /* MMU on, as in the game: Flycast charges memory accesses 5 cycles with it (2 without) */
    uint32_t *pg = memalign(32, DC_ZR_PAGE), *a = memalign(32, DC_ZR_PAGE + 64), *b = memalign(32, DC_ZR_PAGE + 64);
    uint8_t *z = memalign(32, DC_ZR_MAXLEN), *z2 = memalign(32, DC_ZR_MAXLEN), *z3 = memalign(32, DC_ZR_MAXLEN);
    uint64_t tc_ref = 0;
    unsigned nsame = 0, ndiff = 0, nrefc = 0;
    static uint16_t ht0[1u << HB], ht1[1u << HB];   /* the hash table is carried between pages: both runs start from the same one */
    uint64_t tc = 0, td_c = 0, td_a = 0, zbytes = 0, tsub_c = 0, tsub_d = 0, sub_bytes = 0;
    unsigned nsub = 0, nsub_ref = 0, oks = 1;
    unsigned npg = 0, nz = 0, okd = 1, oka = 1, guard = 1;
#ifdef ZT_DATA
    unsigned nreal = (unsigned)((zt_data_end - zt_data) / DC_ZR_PAGE);
#else
    unsigned nreal = 0;
#endif
    for (unsigned t = 0; t < 40 + nreal; t++) {
        if (t < 40) synth(pg, t);
#ifdef ZT_DATA
        else memcpy(pg, zt_data + (t - 40) * DC_ZR_PAGE, DC_ZR_PAGE);
#endif
        memcpy(ht0, ht, sizeof ht);
        memset(z, 0x5A, DC_ZR_MAXLEN); memset(z3, 0x5A, DC_ZR_MAXLEN);   /* compaction keeps the 0-3 bytes below the first control byte */
        uint64_t t0 = timer_ns_gettime64();
        uint32_t n = lz_compress((const uint8_t *)pg, z, DC_ZR_MAXLEN);
        uint64_t t1 = timer_ns_gettime64();
        npg++;
        if (probe_ok(pg)) {   /* the compressor with the C search, same starting table: the same bytes, refusals and table */
            memcpy(ht1, ht, sizeof ht); memcpy(ht, ht0, sizeof ht);
            uint64_t t2 = timer_ns_gettime64();
            uint32_t n3 = lz_compress_n_c((const uint8_t *)pg, N_W, z3, DC_ZR_MAXLEN);
            uint64_t t3 = timer_ns_gettime64();
            if (n3 == n && !memcmp(z3, z, n) && !memcmp(ht, ht1, sizeof ht)) nsame++;
            else { if (!ndiff) printf("INFO page %u: C-search output %lu B, SH-4 search %lu B\n", t, (unsigned long)n3, (unsigned long)n); ndiff++; }
            if (n) tc_ref += t3 - t2;
        }
        if (!n) continue;
        nz++; tc += t1 - t0; zbytes += n;
        printf("INFO page %u: %lu B\n", t, (unsigned long)n);
        for (unsigned k = 0; k < 16; k++) { a[16384 + k] = 0xDEAD0000u + k; b[16384 + k] = 0xBEEF0000u + k; }
        t0 = timer_ns_gettime64(); lz_decompress(z, n, (uint8_t *)a, DC_ZR_PAGE); t1 = timer_ns_gettime64(); td_c += t1 - t0;
        t0 = timer_ns_gettime64(); lz_dec_sh4(z, n, (uint8_t *)b, DC_ZR_PAGE); t1 = timer_ns_gettime64(); td_a += t1 - t0;
        if (memcmp(a, pg, DC_ZR_PAGE)) { if (okd) printf("INFO page %u: C decode differs\n", t); okd = 0; }
        if (memcmp(b, pg, DC_ZR_PAGE)) {
            if (oka) for (unsigned k = 0; k < 16384; k++) if (b[k] != pg[k]) { printf("INFO page %u (len %lu): asm decode word %u %08lx != %08lx\n", t, (unsigned long)n, k, (unsigned long)b[k], (unsigned long)pg[k]); break; }
            oka = 0;
        }
        for (unsigned k = 0; k < 16; k++) if (b[16384 + k] != 0xBEEF0000u + k) guard = 0;
        /* page patch sub-blocks (dc_lz_compress_n / _decompress_n): 4 KiB at a time into the restored page, neighbours untouched */
        for (unsigned sb = t % 3; sb < 16; sb += 5) {
            const uint8_t *sp = (const uint8_t *)(pg + sb * 1024);
            memcpy(ht0, ht, sizeof ht);
            memset(z2, 0x5A, 8192); memset(z3, 0x5A, 8192);
            t0 = timer_ns_gettime64(); uint32_t m = dc_lz_compress_n(sp, 4096, z2, 8192); t1 = timer_ns_gettime64();
            memcpy(ht1, ht, sizeof ht); memcpy(ht, ht0, sizeof ht);
            { uint32_t m3 = lz_compress_n_c(sp, 1024, z3, 8192); if (m3 == m && !memcmp(z3, z2, m) && !memcmp(ht, ht1, sizeof ht)) nsame++; else ndiff++; }
            if (!m) { nsub_ref++; continue; }
            nsub++; tsub_c += t1 - t0; sub_bytes += m;
            memcpy(a, pg, DC_ZR_PAGE); memset(a + sb * 1024, 0x5A, 4096);
            memcpy(b, pg, DC_ZR_PAGE); memset(b + sb * 1024, 0xA5, 4096);
            lz_decompress(z2, m, (uint8_t *)(a + sb * 1024), 4096);
            t0 = timer_ns_gettime64(); dc_lz_decompress_n(z2, m, (uint8_t *)(b + sb * 1024), 4096); t1 = timer_ns_gettime64(); tsub_d += t1 - t0;
            if (memcmp(a, pg, DC_ZR_PAGE)) { if (oks) printf("INFO page %u sub %u: C sub decode differs\n", t, sb); oks = 0; }
            if (memcmp(b, pg, DC_ZR_PAGE)) { if (oks) printf("INFO page %u sub %u: asm sub decode differs\n", t, sb); oks = 0; }
        }
    }
    printf("INFO sub-blocks %u (refused %u): %lu B avg, compress %lu us, asm decode %lu us\n", nsub, nsub_ref, (unsigned long)(nsub ? sub_bytes / nsub : 0),
           (unsigned long)(nsub ? tsub_c / 1000u / nsub : 0), (unsigned long)(nsub ? tsub_d / 1000u / nsub : 0));
    CHECK("sub_block", oks && nsub > 0, "nsub %u", nsub);
    printf("INFO compressed bytes total %lu\n", (unsigned long)zbytes);
    printf("INFO pages %u compressed %u (real %u); per page: compress %lu us (all-C twin %lu us), decode C %lu us, asm %lu us\n", npg, nz, nreal,
           (unsigned long)(nz ? tc / 1000u / nz : 0), (unsigned long)(nz ? tc_ref / 1000u / nz : 0), (unsigned long)(nz ? td_c / 1000u / nz : 0),
           (unsigned long)(nz ? td_a / 1000u / nz : 0));
    {   /* more pages for the comparison only: records of other shapes, long literal runs and long matches (extension
         * bytes), every cap path (refusal at an output check, no room for a token), carried tables */
        static const uint32_t caps[4] = { DC_ZR_MAXLEN, 16384, 6144, 2048 };
        for (unsigned v = 0; v < 160; v++) {
            if (v < 120) synth(pg, 40 + v);
            else for (unsigned i = 0; i < 16384;) {   /* random / zero / repeat runs of up to 600 words */
                uint32_t r = xr(), len = 1 + (xr() % 600), kind = r & 3;
                for (uint32_t k = 0; k < len && i < 16384; k++, i++)
                    pg[i] = kind == 0 ? xr() : kind == 1 ? 0 : kind == 2 && i >= 300 ? pg[i - 300] : (r & 0xFFFF0000u) + k;
            }
            for (unsigned c = 0; c < 4; c++) {
                memcpy(ht0, ht, sizeof ht);
                memset(z, 0x5A, DC_ZR_MAXLEN); memset(z3, 0x5A, DC_ZR_MAXLEN);
                uint32_t n = lz_compress_n((const uint8_t *)pg, N_W, z, caps[c]);
                unsigned why = dc_lz_why, est = dc_lz_est;
                memcpy(ht1, ht, sizeof ht); memcpy(ht, ht0, sizeof ht);
                uint32_t n3 = lz_compress_n_c((const uint8_t *)pg, N_W, z3, caps[c]);
                if (n3 == n && !memcmp(z3, z, n) && !memcmp(ht, ht1, sizeof ht) && (n || (why == dc_lz_why && est == dc_lz_est))) nsame++;
                else { if (ndiff < 8) printf("INFO var %u cap %lu: C %lu B, SH-4 %lu B\n", v, (unsigned long)caps[c], (unsigned long)n3, (unsigned long)n); ndiff++; }
                if (!n) nrefc++;
            }
        }
    }
    printf("INFO SH-4 vs C compressor: %u outputs the same, %u differ (%u refused)\n", nsame, ndiff, nrefc);
    CHECK("compress_same", nsame > 0 && !ndiff, "same %u differ %u", nsame, ndiff);
    CHECK("decode_c", okd, "-");
    CHECK("decode_asm", oka, "-");
    CHECK("decode_asm_no_overrun", guard, "-");
    {   /* block store: consecutive puts are contiguous (dc_zr_ptr), fragmented ones chain, both read back exactly */
        uint8_t *meta = memalign(32, 16384), *fr = memalign(32, 4 * 65536), *src = memalign(32, 40000), *got = memalign(32, 40000);
        uint16_t h[24];
        int ok = dc_zr_init(meta, 16384) == 0, cont = 0, chained = 0;
        for (unsigned k = 0; k < 4; k++) dc_zr_addframe((uint32_t)(uintptr_t)(fr + k * 65536));
        for (unsigned k = 0; k < 40000; k++) src[k] = (uint8_t)(xr() >> 7);
        for (unsigned k = 0; k < 12; k++) { h[k] = dc_zr_put(src + k * 97, 3000 + k * 1500); ok &= h[k] != 0; }
        for (unsigned k = 0; k < 12; k += 2) dc_zr_free(h[k]);   /* holes */
        for (unsigned k = 12; k < 18; k++) { h[k] = dc_zr_put(src + k * 31, 9000 + k * 700); ok &= h[k] != 0; }
        for (unsigned k = 1; k < 18; k += (k < 12 ? 2 : 1)) {
            uint32_t n = dc_zr_len(h[k]), want = k < 12 ? 3000 + k * 1500 : 9000 + k * 700;
            const uint8_t *s0 = src + (k < 12 ? k * 97 : k * 31), *p = dc_zr_ptr(h[k]);
            dc_zr_get(h[k], got);
            ok &= n == want && !memcmp(got, s0, n);
            if (p) { cont++; ok &= !memcmp(p, s0, n); } else chained++;
        }
        {   /* fill every block left, free every other one: a 5-block put must chain */
            uint16_t f1[200]; unsigned nf = 0;
            while (nf < 200 && (f1[nf] = dc_zr_put(src + nf, 1000))) nf++;
            for (unsigned k = 0; k < nf; k += 2) dc_zr_free(f1[k]);
            uint16_t hc = dc_zr_put(src + 5, 9000);
            ok &= hc != 0 && !dc_zr_ptr(hc);
            if (hc) { dc_zr_get(hc, got); ok &= !memcmp(got, src + 5, 9000); chained += !dc_zr_ptr(hc); }
            for (unsigned k = 1; k < nf; k += 2) { dc_zr_get(f1[k], got); ok &= !memcmp(got, src + k, 1000); }
            /* compaction: the emptiest zframe's handles move into the holes of the others, it empties and is reaped */
            for (unsigned k = 12; k < 18; k++) dc_zr_free(h[k]);   /* room in the other zframes */
            uint32_t z0 = dc_zr_frames(), fb0 = dc_zr_free_blocks(), reaped = 0, okc = 1;
            while (dc_zr_compact()) while (dc_zr_reap()) reaped++;
            for (unsigned k = 1; k < nf; k += 2) { dc_zr_get(f1[k], got); okc &= !memcmp(got, src + k, 1000); }
            if (hc) { dc_zr_get(hc, got); okc &= !memcmp(got, src + 5, 9000); }
            for (unsigned k = 1; k < 12; k += 2) {
                uint32_t n = dc_zr_len(h[k]);
                dc_zr_get(h[k], got);
                okc &= n == 3000 + k * 1500 && !memcmp(got, src + k * 97, n);
            }
            printf("INFO compaction: zframes %lu -> %lu (reaped %lu), free blocks %lu -> %lu\n", (unsigned long)z0, (unsigned long)dc_zr_frames(),
                   (unsigned long)reaped, (unsigned long)fb0, (unsigned long)dc_zr_free_blocks());
            CHECK("compaction", okc && reaped >= 1 && dc_zr_frames() == z0 - reaped, "okc %d reaped %lu", (int)okc, (unsigned long)reaped);
        }
        printf("INFO block store: contiguous %d chained %d\n", cont, chained);
        CHECK("block_store", ok && cont > 0 && chained > 0, "ok %d cont %d chained %d", ok, cont, chained);
    }
    printf("ZRTEST DONE %d\n", fails);
    printf("UNLEASHED-DC: exit\n");
    return 0;
}
