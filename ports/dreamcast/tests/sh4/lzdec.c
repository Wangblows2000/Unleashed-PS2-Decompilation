/* lz_dec_sh4 (src/mem/dc_zram.c, SH-4 assembly) against lz_decompress (C) on sh4run -m: random streams with every offset 1-40 and far ones, matches and
 * literals of every length class (long ones over the 96 bytes of the line loops), every position in a line, 4 KiB and 64 KiB outputs; no byte
 * past the output changes. Then pages of runs through the compressor: the instructions a page takes. */
#include <stdio.h>
#include "bare.c"
#include "mem/dc_zram.c"
static uint32_t rs = 0x2545F491u;
static uint32_t rnd(void) { rs ^= rs << 13; rs ^= rs >> 17; rs ^= rs << 5; return rs; }
static uint32_t insns(void) { register uint32_t r0 __asm__("r0"); __asm__ __volatile__("trapa #2" : "=r"(r0) : : "memory"); return r0; }
#define NW 16384u
static uint32_t lit[NW + 64], ref[NW + 16] __attribute__((aligned(32))), out[NW + 16] __attribute__((aligned(32))), pg[NW] __attribute__((aligned(32)));
static uint8_t ctl[NW * 4], blk[NW * 12] __attribute__((aligned(32)));
static uint32_t nc, nl;
static void put(uint32_t b) { ctl[nc++] = (uint8_t)b; }
static void ext(uint32_t n) { while (n >= 255) { put(255); n -= 255; } put(n); }
static uint32_t len(void) { const uint32_t r = rnd(); return r % 8 < 3 ? r >> 8 & 7 : r % 8 < 5 ? r >> 8 & 31 : r % 8 < 7 ? r >> 8 & 127 : r >> 8 & 4095; }
static uint32_t stream(uint32_t words) {                 /* a random stream that gives `words` words; returns its bytes in blk */
    uint32_t at = 0; nc = nl = 0;
    for (;;) {
        uint32_t l = len(); if (!at && !l) l = 1;
        if (l > words - at) l = words - at;
        uint32_t m = 0, o = 0;
        if (at + l + 2 <= words) { m = 2 + len(); if (m > words - at - l) m = words - at - l; const uint32_t r = rnd(); o = r & 7 ? 1 + (r >> 8) % (r & 8 ? 40 : 4) : 1 + (r >> 8) % 16000; if (o > at + l) o = 1 + o % (at + l); }
        else l = words - at;
        put((l < 15 ? l : 15) << 4 | (m ? m - 2 < 15 ? m - 2 : 15 : 0)); if (l >= 15) ext(l - 15);
        for (uint32_t i = 0; i < l; i++) lit[nl++] = rnd();
        at += l; if (at == words) break;
        if (o < 128) put(o); else { put(0x80 | o >> 8); put(o & 255); }
        if (m - 2 >= 15) ext(m - 17);
        at += m;
    }
    const uint32_t n = nl * 4 + ((nc + 3) & ~3u);
    memset(blk, 0, n); memcpy(blk, lit, nl * 4);
    for (uint32_t i = 0; i < nc; i++) blk[n - 1 - i] = ctl[i];
    return n;
}
static int run(uint32_t n, uint32_t words) {
    for (uint32_t i = 0; i < words + 16; i++) ref[i] = out[i] = 0xC0DE0000u + i;
    lz_decompress(blk, n, (uint8_t *)ref, words * 4);
    lz_dec_sh4(blk, n, (uint8_t *)out, words * 4);
    return !memcmp(ref, out, (words + 16) * 4);
}
#ifndef SMALL
#define SMALL 1500
#endif
int main(int c, char **v) {
    unsigned bad = 0, k = 0; (void)c; (void)v;
    for (; k < SMALL; k++) bad += !run(stream(1024), 1024);
    for (; k < SMALL + SMALL / 8; k++) bad += !run(stream(NW), NW);
    printf("LZDEC %s: %u streams, %u wrong\n", bad ? "FAIL" : "PASS", k, bad);
    static uint16_t h0[1u << HB], h1[1u << HB]; static uint8_t z2[NW * 5] __attribute__((aligned(32)));
    unsigned cb = 0, cn = 0; uint32_t ia = 0, ic = 0;      /* the compressor: bytes, length and hash table of its C twin, from the same table on */
    for (; cn < SMALL / 8 + 64; cn++) {
        const uint32_t one = cn >= SMALL / 8, w = cn % 5 || one ? 1024 : NW, cap = cn % 7 == 3 ? w * 2 : w * 4 + 256;
        if (one) { for (uint32_t i = 0; i < w; i++) pg[i] = i % 9; pg[200 + cn - SMALL / 8] ^= 1u << rnd() % 32; }      /* one wrong word at every place of the 8 */
        else lz_decompress(blk, stream(w), (uint8_t *)pg, w * 4);
        for (uint32_t i = one ? 0 : rnd() % 64; i--; ) pg[rnd() % w] ^= 1u << rnd() % 32;
        memset(blk, 0, sizeof blk); memset(z2, 0, sizeof z2);      /* the 0-3 bytes between the literals and the control bytes stay as they were */
        memcpy(h0, ht, sizeof ht); uint32_t t = insns(); const uint32_t a = lz_compress_n((const uint8_t *)pg, w, blk, cap); ia += insns() - t; memcpy(h1, ht, sizeof ht);
        memcpy(ht, h0, sizeof ht); t = insns(); const uint32_t b = lz_compress_n_c((const uint8_t *)pg, w, z2, cap); ic += insns() - t;
        const unsigned x = (a != b) | (memcmp(blk, z2, a) != 0) << 1 | (memcmp(ht, h1, sizeof ht) != 0) << 2;
        if (x) { cb++; printf("  page %u: %u words, cap %u, lengths %u %u, differs %u (1 length, 2 bytes, 4 table)\n", cn, w, cap, a, b, x); }
        if (a) { lz_dec_sh4(blk, a, (uint8_t *)out, w * 4); cb += memcmp(out, pg, w * 4) != 0; }
    }
    printf("LZCMP %s: %u pages, %u wrong; %u instructions, the C twin %u\n", cb ? "WRONG" : "PASS", cn, cb, ia, ic);
    for (uint32_t per = 1; per <= 9; per += per < 4 ? 1 : 5) {
        for (uint32_t i = 0; i < NW; i++) pg[i] = 0x3F800000u + i % per;
        const uint32_t n = lz_compress_n((const uint8_t *)pg, NW, blk, sizeof pg), t = insns(); lz_dec_sh4(blk, n, (uint8_t *)out, sizeof pg);
        const uint32_t d = insns() - t; bad += memcmp(out, pg, sizeof pg) != 0;
        printf("LZDEC period %u: %u bytes, %u instructions a page%s\n", per, n, d, bad ? " WRONG" : "");
    }
    return 0;
}
