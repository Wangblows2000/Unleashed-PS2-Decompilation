/* Host test: decode a whole ADX with dc_adx_decode_frame, write raw s16le PCM. usage: test_adx IN.ADX OUT.pcm */
#include "dc_adx.h"
#include <stdio.h>
#include <stdlib.h>
int main(int c, char **v) {
    FILE *f = fopen(v[1], "rb"), *o = fopen(v[2], "wb");
    long n; uint8_t *b; dc_adx_info in; int32_t hist[2][2] = {{0}}; int16_t pcm[64]; uint32_t s, fb;
    fseek(f, 0, 2); n = ftell(f); fseek(f, 0, 0); b = malloc(n); if (fread(b, 1, n, f) != (size_t)n) return 3;
    if (dc_adx_parse(b, n, &in)) { puts("parse fail"); return 1; }
    fb = 18 * in.channels;
    for (s = 0; s < in.samples; s += 32) {
        uint32_t off = in.data_start + (s / 32) * fb, k = in.samples - s < 32 ? in.samples - s : 32;
        if (off + fb > (uint32_t)n) break;
        dc_adx_decode_frame(&in, b + off, pcm, hist);
        fwrite(pcm, 2 * in.channels, k, o);
    }
    printf("ch %u rate %u samples %u loop %u %u-%u coef %d %d\n", in.channels, in.rate, in.samples, in.loop_on, in.loop_start, in.loop_end, in.coef1, in.coef2);
    fclose(o); return 0;
}
