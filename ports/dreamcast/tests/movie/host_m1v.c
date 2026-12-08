/* Host check of src/movie/m1v_dec.c: decode an .M1V to raw yuv420p (cropped to the coded size) for comparison
 * with a reference decoder (tests/movie/cmp_yuv.py). usage: host_m1v in.m1v out.yuv */
#include "m1v_dec.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(int argc, char **argv) {
    FILE *f = fopen(argv[1], "rb"), *o = fopen(argv[2], "wb");
    long n, pos, nx;
    uint8_t *b;
    m1v_dec d;
    int w, h, r, y, frames = 0;
    void *mem;
    clock_t t0;
    if (!f || !o) return 1;
    fseek(f, 0, SEEK_END); n = ftell(f); fseek(f, 0, SEEK_SET);
    b = malloc(n); if (fread(b, 1, n, f) != (size_t)n) return 1;
    if (m1v_probe(b, n, &w, &h, &r)) { fprintf(stderr, "no sequence header\n"); return 1; }
    mem = malloc(m1v_mem_size(w, h));
    m1v_init(&d, w, h, mem);
    t0 = clock();
    pos = 0;
    while (pos < n) {
        /* chunk: up to the picture start code after the first picture start code in [pos, n) */
        long q = pos, pic = -1;
        for (;;) {
            long o2 = m1v_find_sc(b + q, n - q);
            if (o2 < 0) { nx = n; break; }
            q += o2;
            if (b[q + 3] == 0) { if (pic < 0) pic = q; else { nx = q; break; } }
            q += 4;
        }
        if (m1v_decode(&d, b + pos, nx - pos, 0) == 1) {
            const m1v_frame *fr = m1v_last(&d);
            for (y = 0; y < h; y++) fwrite(fr->y + y * d.mbw * 16, 1, w, o);
            for (y = 0; y < h / 2; y++) fwrite(fr->cb + y * d.mbw * 8, 1, w / 2, o);
            for (y = 0; y < h / 2; y++) fwrite(fr->cr + y * d.mbw * 8, 1, w / 2, o);
            frames++;
        }
        pos = nx;
    }
    fprintf(stderr, "%dx%d rate %d frames %d (I %u P %u skipB %u) errors %u slices %u mbs %u skipped %u blocks %u dconly %u  %.1f ms\n",
            w, h, r, frames, d.st.ipics, d.st.ppics, d.st.skipped_b, d.st.errors, d.st.slices, d.st.mbs, d.st.skipped_mbs,
            d.st.blocks, d.st.dc_only, (clock() - t0) * 1000.0 / CLOCKS_PER_SEC);
    fclose(o);
    return d.st.errors ? 2 : 0;
}
