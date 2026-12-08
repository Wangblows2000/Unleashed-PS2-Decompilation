/* vag2aica: build-time conversion of an SE bank (ps2_DTPK) SPU part to AICA ADPCM blocks, same file size/layout.
 *   cc -O2 -DAADPCM_BEAM -I src/aica src/aica/tools/vag2aica.c src/aica/vag_adpcm.c -lm -o vag2aica
 *   vag2aica [-k K] IN.dat OUT.dat        (K = beam width, default 16; 1 = greedy, identical to the runtime path)
 * Every 16-byte SPU2 ADPCM block of the SPU part ([hdr+0x1C], [hdr+0x18] bytes) becomes
 * {AICA_BLK_MARK, original flag byte, 14 bytes AICA ADPCM of the same 28 samples}. Waves (block after an end flag,
 * or the part start) start from the AICA key-on decoder state, exactly like the runtime converter in aica_sd.c, so
 * the SPU2 -> AICA address mapping (7/8, block-linear), wave/loop records and all IOP-side data are unchanged.
 * Prints per-file SNR of the AICA decode against the exact SPU2 decode. Exit 1 on malformed input. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "vag_adpcm.h"

static uint32_t rd32(const uint8_t *p) { return p[0] | p[1] << 8 | p[2] << 16 | (uint32_t)p[3] << 24; }

int main(int argc, char **argv) {
    int K = 16, a = 1;
    if (argc > 2 && !strcmp(argv[1], "-k")) { K = atoi(argv[2]); a = 3; }
    if (argc - a != 2 || K < 1 || K > 64) { fprintf(stderr, "usage: vag2aica [-k K(1..64)] IN.dat OUT.dat\n"); return 2; }
    FILE *f = fopen(argv[a], "rb");
    if (!f) { perror(argv[a]); return 1; }
    fseek(f, 0, SEEK_END); long n = ftell(f); fseek(f, 0, SEEK_SET);
    uint8_t *d = malloc((size_t)n);
    if (!d || fread(d, 1, (size_t)n, f) != (size_t)n) { fprintf(stderr, "%s: read error\n", argv[a]); return 1; }
    fclose(f);
    if (n < 0x20 || memcmp(d, "ps2_DTPK", 8)) { fprintf(stderr, "%s: not a ps2_DTPK bank\n", argv[a]); return 1; }
    uint32_t spu = rd32(d + 0x18), off = rd32(d + 0x1C);
    if ((spu & 15) || off + spu > (uint32_t)n) { fprintf(stderr, "%s: SPU part %#x+%#x outside the file\n", argv[a], off, spu); return 1; }
    uint32_t nb = spu / 16, conv = 0, already = 0, odd = 0;
    int16_t *pcm = malloc(sizeof(int16_t) * 28 * (nb + 1)), *chk = malloc(sizeof(int16_t) * 28 * (nb + 1));
    uint8_t *enc = malloc(14 * (size_t)(nb + 1));
    double es = 0, en = 0;
    for (uint32_t b = 0; b < nb;) {
        uint8_t *blk = d + off + b * 16;
        if ((blk[0] & 0xF0) == AICA_BLK_MARK) { already++; b++; continue; }
        /* one wave: blocks b .. e (end flag or part end) */
        uint32_t e = b;
        while (e < nb - 1 && !(d[off + e * 16 + 1] & 1)) e++;
        vag_dec_t vd = { 0, 0 };
        for (uint32_t k = b; k <= e; k++) {
            if ((d[off + k * 16] >> 4) > 4) odd++;
            vag_decode_block(d + off + k * 16, pcm + (k - b) * 28, &vd);
        }
        int ns = (int)(e - b + 1) * 28;
        aadpcm_t st; aadpcm_reset(&st);
        if (K == 1) aadpcm_encode(pcm, ns, enc, &st); else aadpcm_encode_beam(pcm, ns, enc, &st, K);
        aadpcm_reset(&st);
        aadpcm_decode(enc, ns, chk, &st);
        for (int i = 0; i < ns; i++) { double x = pcm[i], y = x - chk[i]; es += x * x; en += y * y; }
        for (uint32_t k = b; k <= e; k++) {
            uint8_t *o = d + off + k * 16, fl = o[1];
            o[0] = AICA_BLK_MARK; o[1] = fl;
            memcpy(o + 2, enc + (k - b) * 14, 14);
        }
        conv += e - b + 1;
        b = e + 1;
    }
    f = fopen(argv[a + 1], "wb");
    if (!f || fwrite(d, 1, (size_t)n, f) != (size_t)n || fclose(f)) { perror(argv[a + 1]); return 1; }
    printf("%s: %u blocks converted, %u already converted, %u blocks with filter > 4, SNR %.2f dB (K=%d)\n", argv[a], conv,
           already, odd, en > 0 ? 10 * log10(es / en) : 99.0, K);
    return 0;
}
