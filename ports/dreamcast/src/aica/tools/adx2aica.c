/* adx2aica: build-time conversion of a CRI ADX/AIX stream (decoded to PCM16 WAV by vgmstream-cli -i) into an
 * AICA-native stream file "AST1" (4-bit AICA ADPCM, played by the AICA in long-stream mode PCMS=3: no SH-4 decode).
 *   cc -O2 -I src/aica src/aica/tools/adx2aica.c src/aica/vag_adpcm.c -lm -o adx2aica
 *   adx2aica [-l N0,N1,..] [-s SRC_RATE] IN.wav OUT.ast [LOOP_START LOOP_END]   (loop points in samples of IN.wav;
 *   -s: rate of the original file when IN.wav was resampled at build time (recorded for time queries);
 *   -l: channel count of each AIX layer, in source channel order; default one layer. Pan per layer: a stereo layer
 *   is left/right, any other channel centre; the player keeps per-layer volume control.)
 * Format (little-endian, header padded to 2048 bytes; see src/aica/aica_ast.h for the reader):
 *   main stream: samples [0, end) (end = LOOP_END when looping, else total), one continuous ADPCM state per channel,
 *   stored in blocks of AST_BLOCK samples, channel-interleaved per block (AST_BLOCK/2 bytes per channel and block).
 *   loop transition: the decoder reaches LOOP_END with a different ADPCM state than the main stream had at
 *   LOOP_START. The transition segment = samples [P, LOOP_END) ++ [LOOP_START, Q) encoded continuously from the main
 *   state at P (P = last block boundary <= LOOP_END), where Q is the first block boundary at which the re-encoded
 *   state equals the main stream's state (greedy encoders on the same input converge; MENU.ADX: ~10k samples). After
 *   the transition, main blocks from Q on decode bit-exactly as on the first pass: the loop is sample-exact and
 *   glitch-free. L = (LOOP_END-P)+(Q-LOOP_START) may be odd: the player then continues at a nibble offset.
 *   Channels that are bit-identical to channel 0 are dropped (flag AST_MONO; the player feeds both outputs).
 * Prints one CSV line: in,out,channels,stored_channels,rate,total,loop,loop_start,loop_end,trans_samples,converged,
 *   snr_db,bytes. Exit 1 on malformed input, 3 if a loop transition did not converge (file still written). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "vag_adpcm.h"
#define AST_TOOL
#include "aica_ast.h"

static uint32_t rd32(const uint8_t *p) { return p[0] | p[1] << 8 | p[2] << 16 | (uint32_t)p[3] << 24; }
static uint16_t rd16(const uint8_t *p) { return (uint16_t)(p[0] | p[1] << 8); }
static void put_nib(uint8_t *o, uint32_t i, int c) { if (i & 1) o[i >> 1] = (uint8_t)((o[i >> 1] & 0x0F) | c << 4); else o[i >> 1] = (uint8_t)((o[i >> 1] & 0xF0) | c); }

int main(int argc, char **argv) {
    int lay_n[AST_MAXCH], nlay = 0;
    uint32_t src_rate = 0;
    while (argc > 2 && argv[1][0] == '-') {
        if (!strcmp(argv[1], "-l"))
            for (char *t = argv[2]; *t && nlay < AST_MAXCH; t += strspn(t, ",")) lay_n[nlay++] = (int)strtol(t, &t, 10);
        else if (!strcmp(argv[1], "-s")) src_rate = (uint32_t)atol(argv[2]);
        else break;
        argv += 2; argc -= 2;
    }
    if (argc != 3 && argc != 5) { fprintf(stderr, "usage: adx2aica [-l N0,N1,..] [-s SRC_RATE] IN.wav OUT.ast [LOOP_START LOOP_END]\n"); return 2; }
    FILE *f = fopen(argv[1], "rb");
    if (!f) { perror(argv[1]); return 1; }
    fseek(f, 0, SEEK_END); long n = ftell(f); fseek(f, 0, SEEK_SET);
    uint8_t *w = malloc((size_t)n);
    if (!w || fread(w, 1, (size_t)n, f) != (size_t)n) { fprintf(stderr, "%s: read error\n", argv[1]); return 1; }
    fclose(f);
    if (n < 44 || memcmp(w, "RIFF", 4) || memcmp(w + 8, "WAVE", 4)) { fprintf(stderr, "%s: not a WAV\n", argv[1]); return 1; }
    uint32_t nch = 0, rate = 0, bits = 0, dlen = 0; const uint8_t *pcm = NULL;
    for (long o = 12; o + 8 <= n;) {                     /* chunks */
        uint32_t id = rd32(w + o), sz = rd32(w + o + 4);
        if (id == 0x20746D66u) { nch = rd16(w + o + 10); rate = rd32(w + o + 12); bits = rd16(w + o + 22); }
        if (id == 0x61746164u) { pcm = w + o + 8; dlen = sz; if ((long)(o + 8 + dlen) > n) dlen = (uint32_t)(n - o - 8); }
        o += 8 + sz + (sz & 1);
    }
    if (!pcm || bits != 16 || nch < 1 || nch > AST_MAXCH) { fprintf(stderr, "%s: need PCM16, 1..%d channels\n", argv[1], AST_MAXCH); return 1; }
    uint32_t total = dlen / (2 * nch), loop = argc == 5, ls = loop ? (uint32_t)atol(argv[3]) : 0, le = loop ? (uint32_t)atol(argv[4]) : 0;
    if (loop && (ls >= le || le > total)) { fprintf(stderr, "%s: bad loop %u..%u (total %u)\n", argv[1], ls, le, total); return 1; }
    uint32_t end = loop ? le : total;
    /* layers: source channel -> layer, pan */
    if (!nlay) { lay_n[0] = (int)nch; nlay = 1; }
    uint32_t layer_of[AST_MAXCH], pan_of[AST_MAXCH], first_of[AST_MAXCH];
    {
        uint32_t c = 0;
        for (int l = 0; l < nlay; l++)
            for (int k = 0; k < lay_n[l] && c < AST_MAXCH; k++, c++) {
                layer_of[c] = (uint32_t)l; first_of[c] = c - (uint32_t)k; pan_of[c] = lay_n[l] == 2 ? 1u + (uint32_t)k : 0u;
            }
        if (c != nch) { fprintf(stderr, "%s: layers (-l) cover %u channels, file has %u\n", argv[1], c, nch); return 1; }
    }
    /* a channel identical to the first channel of its layer is not stored (mono content in a stereo layer) */
    int keep[AST_MAXCH], nst = 0, sidx[AST_MAXCH];
    for (uint32_t c = 0; c < nch; c++) {
        uint32_t f0 = first_of[c];
        int same = c != f0;
        for (uint32_t i = 0; same && i < total; i++) same = rd16(pcm + 2 * (i * nch + c)) == rd16(pcm + 2 * (i * nch + f0));
        keep[c] = !same;
        sidx[c] = keep[c] ? nst : sidx[f0];
        nst += keep[c];
    }
    int16_t *x = malloc(sizeof(int16_t) * (total + 1));
    uint32_t nblk = (end + AST_BLOCK - 1) / AST_BLOCK, bb = AST_BLOCK / 2;
    uint8_t *main_d = calloc((size_t)nblk * bb * (size_t)nst, 1);
    aadpcm_t *bst = malloc(sizeof(aadpcm_t) * (nblk + 1) * (size_t)nst);   /* state at each block boundary */
    uint32_t P = loop ? le / AST_BLOCK * AST_BLOCK : 0, Q = 0, L = 0, tmax = 64 * AST_BLOCK;
    uint8_t *trans = calloc((size_t)nst * (tmax + AST_BLOCK) / 2 + 16, 1);
    int converged = 1;
    double es = 0, en = 0;
    for (uint32_t c = 0, s = 0; c < nch; c++) {
        if (!keep[c]) continue;
        for (uint32_t i = 0; i < total; i++) x[i] = (int16_t)rd16(pcm + 2 * (i * nch + c));
        aadpcm_t e, d; aadpcm_reset(&e); aadpcm_reset(&d);
        uint8_t code; int16_t y;
        for (uint32_t i = 0; i < end; i++) {
            if (i % AST_BLOCK == 0) bst[(i / AST_BLOCK) * nst + s] = e;
            aadpcm_encode(x + i, 1, &code, &e);
            put_nib(main_d + ((size_t)(i / AST_BLOCK) * nst + s) * bb, i % AST_BLOCK, code & 15);
            aadpcm_decode(&code, 1, &y, &d);
            es += (double)x[i] * x[i]; en += (double)(x[i] - y) * (x[i] - y);
        }
        bst[nblk * nst + s] = e;
        if (loop) {                                       /* transition: [P, le) ++ [ls, Q) from the main state at P */
            aadpcm_t t = bst[(P / AST_BLOCK) * nst + s];
            uint32_t k = 0, q = 0, found = 0;
            for (uint32_t i = P; i < le; i++, k++) { aadpcm_encode(x + i, 1, &code, &t); put_nib(trans + (size_t)s * (tmax + AST_BLOCK) / 2, k, code & 15); }
            for (uint32_t i = ls; i < le && k < tmax; i++, k++) {
                if (i % AST_BLOCK == 0 && i > ls && (s == 0 ? 1 : i >= Q)) {
                    aadpcm_t m = bst[(i / AST_BLOCK) * nst + s];
                    if (m.pred == t.pred && m.step == t.step && (s == 0 || i == Q)) { q = i; found = 1; break; }
                }
                aadpcm_encode(x + i, 1, &code, &t);
                put_nib(trans + (size_t)s * (tmax + AST_BLOCK) / 2, k, code & 15);
            }
            if (!found) converged = 0;
            if (s == 0) { Q = q; L = k; }
            else if (!found || q != Q) converged = 0;      /* all channels must resume at the same block */
        }
        s++;
    }
    /* channels > 0 that converged later than channel 0: redo with the common Q (max over channels) */
    if (loop && !converged && nst > 1) {
        uint32_t Qc = 0;
        converged = 1;
        for (uint32_t c = 0, s = 0; c < nch; c++) {
            if (!keep[c]) continue;
            for (uint32_t i = 0; i < total; i++) x[i] = (int16_t)rd16(pcm + 2 * (i * nch + c));
            aadpcm_t t = bst[(P / AST_BLOCK) * nst + s]; uint8_t code; uint32_t q = 0;
            for (uint32_t i = P; i < le; i++) aadpcm_encode(x + i, 1, &code, &t);
            for (uint32_t i = ls; i < le && (i - ls) < tmax; i++) {
                if (i % AST_BLOCK == 0 && i > ls) { aadpcm_t m = bst[(i / AST_BLOCK) * nst + s]; if (m.pred == t.pred && m.step == t.step) { q = i; break; } }
                aadpcm_encode(x + i, 1, &code, &t);
            }
            if (!q) converged = 0;
            if (q > Qc) Qc = q;
            s++;
        }
        /* converged states stay equal afterwards (same codes from the same state), so Qc works for every channel */
        if (converged) {
            Q = Qc; L = (le - P) + (Q - ls);
            for (uint32_t c = 0, s = 0; c < nch; c++) {
                if (!keep[c]) continue;
                for (uint32_t i = 0; i < total; i++) x[i] = (int16_t)rd16(pcm + 2 * (i * nch + c));
                aadpcm_t t = bst[(P / AST_BLOCK) * nst + s]; uint8_t code; uint32_t k = 0;
                for (uint32_t i = P; i < le; i++, k++) { aadpcm_encode(x + i, 1, &code, &t); put_nib(trans + (size_t)s * (tmax + AST_BLOCK) / 2, k, code & 15); }
                for (uint32_t i = ls; i < Q; i++, k++) { aadpcm_encode(x + i, 1, &code, &t); put_nib(trans + (size_t)s * (tmax + AST_BLOCK) / 2, k, code & 15); }
                aadpcm_t m = bst[(Q / AST_BLOCK) * nst + s];
                if (m.pred != t.pred || m.step != t.step) converged = 0;
                s++;
            }
        }
    }
    ast_hdr_t h; memset(&h, 0, sizeof h);
    memcpy(h.magic, "AST1", 4);
    h.channels = (uint16_t)nst; h.flags = (uint16_t)((loop ? AST_LOOP : 0) | (nst < (int)nch ? AST_MONO : 0));
    h.orig_channels = nch; h.rate = rate; h.end = end; h.loop_start = ls; h.loop_end = le; h.block = AST_BLOCK;
    h.main_off = 2048; h.nblocks = nblk; h.src_rate = src_rate ? src_rate : rate;
    for (uint32_t c = 0; c < nch; c++) {
        h.chmap |= (uint32_t)sidx[c] << (4 * c); h.layers |= layer_of[c] << (4 * c);
        /* a stereo layer stored once (identical channels) plays centred */
        uint32_t pan = pan_of[c];
        if (pan && (!keep[c] || (c + 1 < nch && first_of[c + 1] == c && !keep[c + 1]))) pan = 0;
        h.pans |= pan << (2 * c);
    }
    uint32_t tb = (L + 1) / 2;
    h.trans_off = (h.main_off + nblk * bb * (uint32_t)nst + 2047) & ~2047u; h.trans_start = P; h.trans_samples = L; h.resume = Q;
    h.trans_stride = (tb + 3) & ~3u;
    FILE *o = fopen(argv[2], "wb");
    if (!o) { perror(argv[2]); return 1; }
    uint8_t pad[2048] = { 0 };
    fwrite(&h, sizeof h, 1, o); fwrite(pad, 1, 2048 - sizeof h, o);
    fwrite(main_d, (size_t)nblk * bb * (size_t)nst, 1, o);
    long pos = ftell(o); fwrite(pad, 1, (size_t)(h.trans_off - pos), o);
    for (int s = 0; loop && s < nst; s++) { fwrite(trans + (size_t)s * (tmax + AST_BLOCK) / 2, h.trans_stride, 1, o); }
    long bytes = ftell(o);
    fclose(o);
    printf("%s,%s,%u,%d,%u,%u,%u,%u,%u,%u,%d,%.2f,%ld\n", argv[1], argv[2], nch, nst, rate, total, loop, ls, le, L,
           loop ? converged : 1, en > 0 ? 10 * log10(es / en) : 99.0, bytes);
    return loop && !converged ? 3 : 0;
}
