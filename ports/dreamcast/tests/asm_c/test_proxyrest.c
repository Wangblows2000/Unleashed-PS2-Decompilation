/* Host check of src/platform/dc_proxyrest.c (test_proxyrest.sh): when a step may be left out, how far a resting enemy can be off, and that everything
 * else runs the original at once and with its own result. The original is a stand-in: floor at y 0, noise on what rests, the way otherwise. */
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#define P(p) ((uint32_t)(uintptr_t)(p))
int from_ov = 1; uint32_t player; static float man[32]; static float wall = 1e9f; static int ran;
void __wrap_func_0020F470(uint32_t self, float dt);
typedef struct { uint32_t w[0x1B0 / 4]; } proxy; typedef struct { uint32_t w[0x160 / 4]; } phantom;
static uint32_t cap[16] __attribute__((aligned(16))), box[16];
typedef struct { uint32_t col[8]; float m[16]; } body;
static float noise(float k) { return k * ((float)rand() / (float)RAND_MAX - 0.5f); }
void __real_func_0020F470(uint32_t self, float dt) {
    float *f = (float *)(uintptr_t)self, *p = f + 64, *v = f + 68; uint32_t *w = (uint32_t *)(uintptr_t)self;
    ran++;
    for (int i = 0; i < 3; i++) p[i] += v[i] * dt;
    if (p[0] > wall) p[0] = wall;
    w[0xD4 / 4] = 0;
    if (p[1] < 0.05f) { p[1] = 0.05f + noise(1e-6f); v[1] = noise(1e-6f); w[0xD4 / 4] = 1; }
    v[3] += 1.0f;
}
typedef struct { proxy p __attribute__((aligned(16))); phantom h __attribute__((aligned(16))); uint32_t list[32]; body b[12]; } enemy;
static enemy E[12], G;
static void make(enemy *e, float x) {
    memset(e, 0, sizeof *e); float *f = (float *)e->p.w;
    e->p.w[9] = P(&e->h); f[64] = x; f[65] = 0.05f; f[0xF4 / 4] = 0.1f; f[0x130 / 4] = f[0x144 / 4] = f[0x158 / 4] = 1.0f;
    e->h.w[4] = P(cap); e->h.w[0x150 / 4] = P(e->list); e->h.w[0x154 / 4] = 3;
    for (int i = 0; i < 12; i++) { e->list[2 * i + 1] = P(e->b[i].col); e->b[i].col[2] = P(e->b[i].m); e->b[i].m[0] = e->b[i].m[5] = e->b[i].m[10] = 1.0f; }
}
/* one update as the enemies' code does it: lifted a little, velocity (gravity) in, step, place out */
#define LIFT 0.002178f
#define DT (1.0f / 30.0f)
static float own;   /* what the enemy's code itself adds to the place */
static int step(enemy *e, float vx, float dt) {
    float *f = (float *)e->p.w; const int r = ran;
    f[68] = vx; f[69] = -9.8f * DT; f[70] = 0.0f; f[71] = 0.0f;
    f[65] += LIFT; f[64] += own;
    __wrap_func_0020F470(P(&e->p), dt);
    return ran - r;
}
static int bad;
#define CHECK(c, ...) do { if (!(c)) { printf("FAIL line %d: ", __LINE__); printf(__VA_ARGS__); puts(""); bad++; } } while (0)
static void rest(enemy *e, float x) { make(e, x); for (int i = 0; i < 40; i++) step(e, 0.0f, DT); for (int i = 0; i < 9 && !step(e, 0.0f, DT); i++) ; }   /* the last one ran in full */
int main(void) {
    player = P(man);
    float *c = (float *)cap; cap[0] = 0x0085F7D0u; box[0] = 0x0085FC70u; c[4] = 0.6f; c[9] = 0.6f; c[13] = 0.9f;
    /* at rest: 1 of 8 runs, never more than 8 updates apart, the place stays */
    rest(&G, 3.0f); { int n = 0, gap = 0, most = 0; float *f = (float *)G.p.w;
        for (int i = 0; i < 600; i++) { if (step(&G, 0.0f, DT)) { n++; gap = 0; } else if (++gap > most) most = gap;
            CHECK(fabsf(f[64] - 3.0f) < 1e-5f && fabsf(f[65] - 0.05f) < 1e-5f && fabsf(f[66]) < 1e-5f && fabsf(f[69]) < 1e-5f, "rest %d: %g %g", i, f[64], f[65]); }
        CHECK(n == 75 && most == 7, "%d of 600 ran, %d apart", n, most); }
    /* a creeping one (0.05 mm an update) runs in full; far below that it may lose 7 of 8 parts of the way: 0.02 mm an update at most */
    make(&G, 0.0f); { float *f = (float *)G.p.w; for (int i = 1; i <= 600; i++) CHECK(step(&G, 0.0015f, DT) == 1, "creep %d", i); CHECK(fabsf(f[64] - 600 * 0.0015f * DT) < 1e-4f, "crept %g", f[64]); }
    make(&G, 0.0f); { float *f = (float *)G.p.w; for (int i = 1; i <= 600; i++) step(&G, 0.0003f, DT); CHECK(f[64] > 6e-4f && f[64] <= 6.1e-3f, "slow creep %g", f[64]); }
    /* what moves: every step runs, the result is the original's */
    make(&G, 0.0f); { float *f = (float *)G.p.w; for (int i = 1; i <= 100; i++) CHECK(step(&G, 0.5f, DT) == 1, "walk %d", i); CHECK(fabsf(f[64] - 100 * 0.5f * DT) < 1e-4f, "walked %g", f[64]); }
    /* falling, not on the ground: always in full */
    make(&G, 0.0f); { float *f = (float *)G.p.w; for (int i = 0; i < 30; i++) { f[65] = 5.0f; CHECK(step(&G, 0.0f, DT) == 1, "in the air %d", i); } }
    make(&G, 0.0f); { float *f = (float *)G.p.w; f[65] = 5.0f; for (int i = 0; i < 30; i++) { f[68] = f[69] = 0.0f; const int r = ran; __wrap_func_0020F470(P(&G.p), DT); CHECK(ran == r + 1, "floating %d", i); } }
    /* a change is seen in the same update */
#define SEEN(what, change) do { rest(&G, 1.0f); float *f = (float *)G.p.w; (void)f; CHECK(step(&G, 0.0f, DT) == 0, "%s: does not rest", what); float vx = 0.0f, dt = DT; (void)vx; change; CHECK(step(&G, vx, dt) == 1, "%s: not seen", what); } while (0)
    SEEN("velocity", vx = 0.002f); SEEN("place", f[64] += 0.0002f); SEEN("height", f[65] -= 0.0002f); SEEN("body beside it", G.b[1].m[13] += 0.002f); SEEN("last body", G.b[2].m[12] -= 0.002f);
    SEEN("body turns", (G.b[0].m[0] = 0.99f, G.b[0].m[1] = 0.14f)); SEEN("new body", G.h.w[0x154 / 4] = 4); SEEN("body gone", G.h.w[0x154 / 4] = 2); SEEN("other body", G.list[1] = P(G.b[5].col));
    SEEN("listener", G.p.w[0xB4 / 4] = 1); SEEN("offset", f[0xF4 / 4] += 0.01f); SEEN("tilt", (f[0x140 / 4] = 0.1f)); SEEN("long update", dt = 3 * DT); SEEN("not an enemy", from_ov = 0); from_ov = 1;
    SEEN("new proxy at the address", G.p.w[0xD4 / 4] = 0); SEEN("other contacts", G.p.w[0xD4 / 4] = 2);
    SEEN("lost body", G.b[0].col[2] = 0); SEEN("ten bodies", G.h.w[0x154 / 4] = 10);
    { static phantom h2 __attribute__((aligned(16))); SEEN("other phantom", (h2 = G.h, G.p.w[9] = P(&h2))); }
    from_ov = 2; rest(&G, 1.0f); { const int r = ran; for (int i = 0; i < 80; i++) step(&G, 0.0f, DT); CHECK(ran - r == 10, "object at rest: %d ran", ran - r); } SEEN("object pushed", vx = 0.002f); from_ov = 1;
    /* turning on the spot: free for the upright capsule, not for another shape or a capsule beside the axis */
#define TURN(want, what, set) do { rest(&G, 1.0f); set; for (int i = 0; i < 20; i++) step(&G, 0.0f, DT); float *f = (float *)G.p.w; int n = 0; for (int i = 1; i <= 80; i++) { \
        const float a = 0.05f * i; f[0x130 / 4] = f[0x158 / 4] = cosf(a); f[0x138 / 4] = sinf(a); f[0x150 / 4] = -sinf(a); n += step(&G, 0.0f, DT); } CHECK(want ? n <= 11 : n == 80, "%s turning: %d of 80 ran", what, n); } while (0)
    TURN(1, "capsule", (void)0); TURN(0, "box", G.h.w[4] = P(box)); c[8] = 0.2f; TURN(0, "capsule beside the axis", (void)0); c[8] = 0.0f; TURN(0, "offset capsule", ((float *)G.p.w)[0xF0 / 4] = 0.2f);
    /* five beside each other: not all in the same update; twelve: still right, only more of them in full */
    for (int i = 0; i < 12; i++) make(&E[i], (float)i);
    { int most = 0, all = 0; for (int i = 0; i < 640; i++) { int n = 0; for (int k = 0; k < 5; k++) n += step(&E[k], 0.0f, DT); if (i > 40) { all += n; if (n > most) most = n; } } CHECK(most <= 2 && all <= 5 * 76, "five: %d at once, %d in all", most, all); }
    for (int i = 0; i < 200; i++) for (int k = 0; k < 12; k++) { step(&E[k], 0.0f, DT); CHECK(fabsf(((float *)E[k].p.w)[64] - (float)k) < 1e-5f, "twelve: %d at %g", k, ((float *)E[k].p.w)[64]); }
    /* walking, the player far away: every second step is a copy, the way stays the original's */
#define WALK(n, speed, before) do { make(&G, 0.0f); float *f = (float *)G.p.w; (void)f; ran = 0; for (int i = 1; i <= (n); i++) { const float v = (speed); before; step(&G, v, DT); x += v * DT + own; if (x > wall) x = wall; far = fmaxf(far, fabsf(f[64] - x)); } } while (0)
    { float x, far;
      man[20] = 100.0f; x = far = 0.0f; WALK(400, 1.2f, (void)0); CHECK(ran >= 200 && ran <= 206 && far < 1e-3f, "far walk: %d ran, off by %g", ran, far);
      man[20] = 0.0f; x = far = 0.0f; WALK(100, 1.2f, man[20] = x + 7.9f); CHECK(ran == 100 && far < 1e-3f, "near the player: %d ran", ran);
      man[20] = 0.0f; man[22] = 8.1f; x = far = 0.0f; WALK(100, 1.2f, man[20] = x); CHECK(ran < 60, "just far enough: %d ran", ran); man[22] = 0.0f; man[20] = 0.0f; man[21] = 50.0f;
      x = far = 0.0f; WALK(100, 1.2f, man[20] = x); CHECK(ran == 100, "above him: %d ran", ran); man[21] = 0.0f; man[20] = 1000.0f;
      x = far = 0.0f; WALK(100, 3.0f, (void)0); CHECK(ran == 100 && far < 1e-3f, "running: %d ran", ran);
      x = far = 0.0f; WALK(600, 1.2f * cosf(0.05f * i), (void)0); CHECK(ran < 400 && far < 0.01f, "to and fro: %d ran, off by %g", ran, far);
      x = far = 0.0f; WALK(100, i & 4 ? 1.2f : 0.6f, (void)0); CHECK(far < 0.03f, "jerky: %d ran, off by %g", ran, far);
      x = far = 0.0f; wall = 1.0f; WALK(100, 1.2f, (void)0); CHECK(far < 0.08f && fabsf(((float *)G.p.w)[64] - 1.0f) < 1e-3f, "wall: off by %g, ends at %g", far, ((float *)G.p.w)[64]); wall = 1e9f;
      x = far = 0.0f; WALK(100, 1.2f, G.b[2].m[13] += 0.01f; G.b[2].m[12] = 5.0f); CHECK(ran == 100, "a moving body: %d ran", ran);
      x = far = 0.0f; WALK(100, 1.2f, G.h.w[0x154 / 4] = 2 + (i & 1)); CHECK(ran == 100, "changing list: %d ran", ran);
      x = far = 0.0f; WALK(100, 1.2f, G.list[1] = P(G.b[5 + (i & 1)].col)); CHECK(ran == 100, "changing bodies: %d ran", ran);
      x = far = 0.0f; WALK(100, 1.2f, f[65] = 3.0f); CHECK(ran == 100, "in the air: %d ran", ran);
      x = far = 0.0f; WALK(400, 0.1f, (void)0); CHECK(ran >= 200 && far < 1e-3f, "slow walk: %d ran", ran);
      x = far = 0.0f; WALK(100, 1.2f, f[0xD4 / 4] = 0.0f); CHECK(ran == 100, "walker made again: %d ran", ran);
      own = 0.05f; x = far = 0.0f; WALK(400, -0.6f, (void)0); CHECK(ran >= 200 && ran <= 206 && far < 1e-3f, "moved by its own code: %d ran, off by %g", ran, far);
      x = far = 0.0f; WALK(100, 1.6f, (void)0); CHECK(ran == 100, "both together too fast: %d ran", ran);
      x = far = 0.0f; WALK(100, 0.6f, own = i & 1 ? 0.05f : 0.03f); CHECK(ran == 100 && far < 1e-3f, "its own code jumps: %d ran, off by %g", ran, far); own = 0.0f;
      from_ov = 2; x = far = 0.0f; WALK(100, 1.2f, (void)0); CHECK(ran == 100, "object moving: %d ran", ran); from_ov = 1;
      player = 0; x = far = 0.0f; WALK(100, 1.2f, (void)0); CHECK(ran == 100, "no player: %d ran", ran); player = P(man);
      { float *f = (float *)G.p.w; const float dts[4] = { DT, DT, 1.4f * DT, 0.7f * DT }; make(&G, 0.0f); x = 0.0f; for (int i = 0; i < 200; i++) { step(&G, 1.2f, dts[i & 3]); x += 1.2f * dts[i & 3]; } CHECK(fabsf(f[64] - x) < 2e-3f, "uneven updates: off by %g", f[64] - x); }
    }
    if (!bad) puts("test_proxyrest: ok");
    return bad != 0;
}
