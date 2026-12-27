/* Host test of src/pvr/ta_fog.h: the coefficient the PVR takes from the table (KOS pvr_fog.c, Flycast fog_mode2) against the vertices' fog word, over all 1 / w and many lines.
 * gcc -O2 -Isrc/pvr -o t tests/pvr/ta_fog_host.c -lm && ./t */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include "ta_fog.h"
static double look(const uint16_t *t, uint32_t dens, double q) {
    double x = (dens >> 8 & 255) / 128.0 * exp2((int8_t)(dens & 255)) * q;
    x = x < 1 ? 1 : x > 255.9999 ? 255.9999 : x;
    const int e = (int)floor(log2(x)); const double m = x * 16 / exp2(e) - 16; const int i = (int)m + 16 * e;
    return (t[i] >> 8) + ((t[i] & 255) - (t[i] >> 8)) * (m - floor(m));
}
static double vert(float fa, float fb, double q) {      /* dc_strip.c: FTRC, XOR, top byte */
    double x = fa + (float)(fb * (float)q); int32_t i = x >= 2147483647.0 ? 2147483647 : x <= -2147483648.0 ? (-2147483647 - 1) : (int32_t)x;
    return ((uint32_t)i ^ 0x80000000u) >> 24;
}
int main(void) {
    static const struct { const char *n; float h, s; } L[] = { { "0x06", 115.2f, 4590 }, { "0x18", 88.0f, 7879 }, { "255", 255.9f, 3000 }, { "over", 300, 4000 }, { "top", 510.9f, 9000 }, { "low", 1.5f, 100 }, { "thin", 60, 5 }, { "thick", 200, 1e6f } };
    double all = 0; int bad = 0; unsigned n = 0;
    srand(1);
    for (int c = 0; c < 4008; c++) {
        const float h = c < 8 ? L[c].h : 1.0f + 509.0f * rand() / RAND_MAX, s = c < 8 ? L[c].s : (float)exp(log(5) + log(2e5) * rand() / RAND_MAX);
        const float f24 = 256 - h, fa = (128.0f - f24) * 16777216.0f - 4096.0f, fb = s * -16777216.0f;
        uint16_t t[128];
        if (!TA_FOG_OK(fa, fb)) { printf("line %g %g refused\n", h, s); bad++; continue; }
        const uint32_t d = ta_fog_make(t, fa, fb);
        const double D = (d >> 8) / 128.0 * exp2((int8_t)(d & 255)), q0 = h / s;
        double w = 0, wq = 0, wv = 0;
        for (int i = 0; i < 128; i++) if (i && (t[i] >> 8) != (t[i - 1] & 255)) bad++;
        for (int i = 0; i < 6000; i++) {               /* 1 / w: 0 .. 4 q0, evenly and by ratio */
            const double q = i < 3000 ? 1.5 * q0 * i / 3000 : 4 * q0 * exp2(-(i - 3000) / 150.0);
            double y = 256 - f24 - s * q; y = y < 0 ? 0 : y > 255 ? 255 : y;
            const double g = look(t, d, q), e = fabs(g - y), v = fabs(g - vert(fa, fb, q)); n++;
            if (e > w) w = e, wq = q;
            if (v > wv) wv = v;
        }
        const double lim = 1.01 + h / 256 + (h > 255 ? (h - 255) / 64 : 0);   /* the bytes are cut down; beyond the table's far end; the bend at 255 */
        if (w > lim || D * q0 > 256 || D * q0 < 256 * 127.0 / 128) { printf("line %g %g: worst %.2f at 1/w %g, scale end %.3f\n", h, s, w, wq, D * q0); bad++; }
        if (w > all) all = w;
        if (c < 8) printf("%-5s F = %.1f - %g / w: scale %.0f (word %04x), end at w %.1f (zero %.1f); from the line %.2f at w %.0f, from the vertices' word %.2f\n", L[c].n, h, s, D, d, D / 256, 1 / q0, w, 1 / wq, wv);
    }
    printf("%u values, worst %.2f of 255, %d bad: %s\n", n, all, bad, bad ? "FAIL" : "PASS");
    return bad != 0;
}
