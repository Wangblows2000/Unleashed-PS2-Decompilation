/* Batches turned away: strips.c away() (the converter's direction bytes) and dc_face.h (the runtime's test) against the culling itself, on the host.
 * Random batches of strips, matrices and eyes: where the test leaves a batch out, no triangle of it may have the cross product the PVR draws, seen from the exact eye (double).
 * usage: cc -O2 -w -Isrc/platform tests/vu1/face_eq.c -lm -o T && T [CASES]; -DBREAK=1..4: a fault that must be found */
#include <stdio.h>
#include <math.h>
#include "../../assets/tools/sno/strips.c"
#include "dc_face.h"
static uint64_t s_ = 88172645463325252ull;
static double rn(void) { s_ ^= s_ << 13; s_ ^= s_ >> 7; s_ ^= s_ << 17; return (double)(s_ >> 11) / 9007199254740992.0; }
static double rsg(void) { return 2 * rn() - 1; }
int main(int c, char **v) {
    const long N = c > 1 ? atol(v[1]) : 200000; long out = 0, could = 0, wrong = 0, mirror = 0;
    for (long i = 0; i < N; i++) {
        static float P[26][3]; unsigned char first[26] = { 1 }; int n = 0;
        const double size = pow(10, 2 * rn() - .5), bend = rn() < .3 ? 0 : rn() * .8, far = pow(10, 4 * rn() - .5) * (rn() < .5 ? 1 : 0), O[3] = { rsg() * far, rsg() * far, rsg() * far };
        double X[3][3];                                   /* a frame: the batch lies about its first two axes, bent along the third */
        for (int k = 0; k < 3; k++) X[0][k] = rsg(), X[1][k] = rsg();
        for (int a = 0; a < 2; a++) { double d = 0, l = 0; for (int k = 0; k < 3; k++) d += a ? X[1][k] * X[0][k] : 0; for (int k = 0; k < 3; k++) { if (a) X[1][k] -= d * X[0][k]; l += X[a][k] * X[a][k]; } l = 1 / sqrt(l); for (int k = 0; k < 3; k++) X[a][k] *= l; }
        for (int k = 0; k < 3; k++) X[2][k] = X[0][(k + 1) % 3] * X[1][(k + 2) % 3] - X[0][(k + 2) % 3] * X[1][(k + 1) % 3];
        while (n < 24) {
            int l = 3 + (int)(rn() * 8); if (n + l > 26) l = 26 - n;
            if (l < 3) break;
            first[n] = 1; const double x = rsg(), y = rsg(), w = .1 + rn(), st = .05 + .3 * rn();
            for (int j = 0; j < l; j++, n++) { if (j) first[n] = 0; const double p = x + st * j, q = y + (j & 1 ? w : 0), z = bend * (p * p + q * q + .2 * rsg()); for (int k = 0; k < 3; k++) P[n][k] = (float)(O[k] + size * (p * X[0][k] + q * X[1][k] + z * X[2][k])); }
            if (rn() < .3) break;
        }
        /* the entry as packet() makes it */
        double lo[3] = { 1e30, 1e30, 1e30 }, hi[3] = { -1e30, -1e30, -1e30 }, ctr[3], r = 0; float g[4]; dc_nnmesh_pk_t t = { 0 }; int8_t dir[5];
        for (int j = 0; j < n; j++) for (int k = 0; k < 3; k++) { if (P[j][k] < lo[k]) lo[k] = P[j][k]; if (P[j][k] > hi[k]) hi[k] = P[j][k]; }
        g[3] = (float)(size * (.5 + 40 * rn()) / 65535);
        for (int k = 0; k < 3; k++) { g[k] = (float)((lo[k] + hi[k]) / 2 - rn() * 10000 * g[3]); t.q[k] = (uint16_t)(((lo[k] + hi[k]) / 2 - g[k]) / g[3] + .5); ctr[k] = g[k] + (double)t.q[k] * g[3]; }
        for (int j = 0; j < n; j++) { double l = 0; for (int k = 0; k < 3; k++) l += (P[j][k] - ctr[k]) * (P[j][k] - ctr[k]); if (l > r) r = l; }
        r = sqrt(r) / g[3] + 2; if (r > 65000) continue;
        t.r = (uint16_t)r; away(n, (const float (*)[3])P, first, ctr, t.r * (double)g[3], (signed char *)dir);
        /* the eye, and rows of a camera there: x = sx X + 2048 w, y, w */
        double E[3], F[3][3], M[3][4]; const double dist = size * pow(10, 3 * rn() - .5); double l = 0; float R[4][4];
        for (int k = 0; k < 3; k++) { E[k] = rsg(); l += E[k] * E[k]; }
        for (int k = 0; k < 3; k++) E[k] = ctr[k] + E[k] / sqrt(l) * dist;
        for (int k = 0; k < 9; k++) F[k / 3][k % 3] = rsg();
        const double sc[3] = { 200 + 400 * rn(), 200 + 200 * rn(), pow(10, 2 * rsg()) };
        for (int a = 0; a < 3; a++) { l = 0; for (int k = 0; k < 3; k++) l += F[a][k] * F[a][k]; for (int k = 0; k < 3; k++) M[a][k] = F[a][k] / sqrt(l) * (a < 2 ? sc[a] * sc[2] : sc[2]); M[a][3] = -(M[a][0] * E[0] + M[a][1] * E[1] + M[a][2] * E[2]); }
        const double det = M[0][0] * (M[1][1] * M[2][2] - M[1][2] * M[2][1]) - M[0][1] * (M[1][0] * M[2][2] - M[1][2] * M[2][0]) + M[0][2] * (M[1][0] * M[2][1] - M[1][1] * M[2][0]);
        if (fabs(det) < .05 * sc[0] * sc[1] * sc[2] * sc[2] * sc[2]) continue;
        for (int k = 0; k < 4; k++) { const float w = (float)M[2][k]; R[0][k] = (float)M[0][k] + 2048.0f * w; R[1][k] = (float)M[1][k] + 2048.0f * w; R[2][k] = 0; R[3][k] = w; }
        const int front = rn() < .5; dc_face_t f; float Ef[3];
        if (!dc_face_eye(Ef, (const float (*)[4])R, front, 2048.0f)) { mirror++; continue; }
        dc_face_grid(&f, Ef, g, 1.0f / g[3]);
#if BREAK == 1
        dir[3] = (int8_t)(dir[3] * .8);
#elif BREAK == 2
        dir[4] = 0;
#elif BREAK == 3
        f.x += .05f * (float)dist / g[3];
#elif BREAK == 4
        dir[0] = -dir[0]; dir[1] = -dir[1]; dir[2] = -dir[2];
#endif
        /* drawn: a triangle whose cross product on the screen has the other sign than the culling takes: det (M) x normal . (corner - eye), wound as the strip has it */
        int seen = 0;
        for (int a = 0, e; a < n; a = e) { for (e = a + 1; e < n && !first[e]; e++) {}
            for (int j = a; j + 2 < e; j++) { double u[3], w[3], q = 0, m = 0, z = 0; for (int k = 0; k < 3; k++) { u[k] = (double)P[j + 1][k] - P[j][k]; w[k] = (double)P[j + 2][k] - P[j][k]; }
                for (int k = 0; k < 3; k++) { const int x = (k + 1) % 3, y = (k + 2) % 3; const double h = u[x] * w[y] - u[y] * w[x]; q += h * (P[j][k] - E[k]); m += h * h; z += (P[j][k] - E[k]) * (P[j][k] - E[k]); }
                const double cross = ((j - a) & 1 ? -q : q) * det; if ((front ? cross < 0 : cross > 0) && fabs(q) > 1e-6 * sqrt(m * z)) seen = 1; } }
        dc_face_m(&f, dir, t.q, 1); const int o = f.m[0];
        out += o; could += !seen; if (o && seen && ++wrong <= 3) printf("case %ld: left out, but it shows a triangle (dir %d %d %d %d %d, distance %g sizes)\n", i, dir[0], dir[1], dir[2], dir[3], dir[4], dist / size);
    }
    printf("FACE_EQ: %ld cases, %ld with nothing to see, %ld left out, %ld mirrored; %ld wrong\n", N, could, out, mirror, wrong);
    return wrong != 0;
}
