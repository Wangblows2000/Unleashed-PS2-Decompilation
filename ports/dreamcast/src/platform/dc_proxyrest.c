/* An enemy that stands still keeps the result of its last ground step (ld --wrap, Makefile GAME_WRAPS); host test tests/asm_c/test_proxyrest.sh.
 * func_0020F470 (character proxy, dt) moves an enemy's capsule by its velocity: two or more linear casts against the ground and against every body
 *   beside it, a contact list, a solver: 0.5 to 0.6 ms for each enemy and update, also for one that has not moved since the last step.
 * Not exact, but bounded: such a step is left out while everything it reads is the same as at the last step that ran (the anchor): place (0.1 mm),
 *   velocity (1 mm/s), the capsule, and the place (1 mm) of each body its box overlaps (the list the broadphase keeps, + 0x150 of the phantom), the player
 *   among them.  The step then ends where the anchor's ended, with its velocity; the contact list is still the anchor's.
 *   (The enemies' code lifts a standing one by 2.2 mm each update and the step puts it down again, so the place before and after a step differ; the place
 *   after it is the same each time to 0.01 mm in 0x4E.  Taking the anchor's place, not its way, keeps rounding from growing.)
 *   Two steps in a row have to end within REST (0.02 mm) before one is left out, and every PERIOD-th runs: at most 7 * REST = 0.14 mm off.
 *   Ground that goes while its body neither moves nor leaves the list (a part switched off in place) is seen by the PERIOD-th step.
 *   The contact list must still have the anchor's count: a new proxy at the address of an old one (restart) starts with an empty one.
 * One that walks takes every second step as a copy of the one before (place + the anchor's way): only at least FAR from the player, on the ground in both
 *   anchors, at walking speed (ways under STRIDE: with the change of the velocity less than the 0.1 the capsule keeps from walls, so the next step in full finds every wall), its way,
 *   its velocity and what its own code adds to the place between two steps steady from anchor to anchor, and no body in the list moving but its own.  The change of the velocity since the anchor is added (5 mm at most).
 *   Everything else runs the original: moving, falling, thrown or pushed enemies, a moving platform, the player walking beside one, a proxy with
 *   listeners, more than MAXPAIR bodies; and every caller outside the enemy and boss overlays (player, cameras).
 *   But func_004CFE60 (a stage object's own update, one in 0x4E): for it the part for standing ones only.
 * Proxy: +0x24 phantom, +0xB4 listeners, +0xD4 contacts, +0xF0 capsule offset, +0x100 place, +0x110 velocity, +0x130 rotation (columns).
 * Phantom: +0x10 shape, +0x150 / +0x154 pairs {agent, body}.  Body: +8 its matrix (columns, place at +0x30). */
#include <stdint.h>
#include <string.h>

#define W(a) (*(volatile uint32_t *)(uintptr_t)(a))
#define PF(a) ((float *)(uintptr_t)(a))
#define SLOTS 8
#define MAXPAIR 8
#define PERIOD 8
#define NEARP 1e-4f
#define NEARV 1e-3f
#define NEAR 1e-3f          /* bodies; the capsule keeps 0.1 from the ground */
#define TURN 1e-2f
#define STEADY 5e-3f       /* way of one update, m */
#define STEADYV 0.15f       /* m/s */
#define STRIDE 0.09f
#define FAR 8.0f
#ifndef PLAYER
#define PLAYER 0x00875DE4u  /* the player's object, place at +0x50 */
#endif
#define REST 2e-5f
#define CAPSULE 0x0085F7D0u /* its table; end points at +0x20, +0x30 */
#ifndef FROM_OVERLAY
#define FROM_OVERLAY() ((uintptr_t)__builtin_return_address(0) >> 24 == 0x60u)   /* tools/overlays.py OVL_VA */
extern char func_004CFE60[];
#define FROM_OBJECT() ((uintptr_t)__builtin_return_address(0) - (uintptr_t)func_004CFE60 < 0x5E0u)
#endif

typedef struct { uint32_t body; float at[3], turn[3]; } pr_pair;
typedef struct { uint32_t self, phantom, n, used; float in[16]; pr_pair p[MAXPAIR]; } pr_in;   /* what a step reads */
static struct { pr_in in; float out[3], by[3], shift[3], vel[4], dt; int32_t touch; uint8_t rests, left, walks; } slot[SLOTS];
static uint32_t clock_;

void __real_func_0020F470(uint32_t self, float dt);

static inline __attribute__((always_inline)) int near(const float *a, const float *b, int n, float e) {
    do { const float d = *a++ - *b++; if (!(__builtin_fabsf(d) < e)) return 0; } while (--n);
    return 1;
}
/* the place in .in[0..2], the velocity in [3..5], offset and rotation behind; 0: not for this file */
static int read_in(uint32_t self, pr_in *o) {
    const uint32_t ph = W(self + 0x24);
    if (!ph || W(self + 0xB4)) return 0;
    const uint32_t n = W(ph + 0x154), list = W(ph + 0x150), shape = W(ph + 0x10);
    if (n > MAXPAIR || !shape) return 0;
    const float *p = PF(self + 0x100), *m = PF(self + 0x130), *l = PF(self + 0xF0);
    o->self = self; o->phantom = ph; o->n = n;
    float *f = o->in;
    for (int i = 0; i < 3; i++) { f[i] = p[i]; f[3 + i] = p[4 + i]; f[6 + i] = m[4 + i]; f[9 + i] = l[i]; f[12 + i] = m[i]; }
    f[15] = 0.0f;
    if (W(shape) == CAPSULE) {   /* an upright one on the axis may turn about it: enemies turn to the player while they stand */
        const float *s = PF(shape); const float zero[3] = { 0.0f, 0.0f, 0.0f }, ax[6] = { s[8], s[10], s[12], s[14], l[0], l[2] };
        if (near(ax, zero, 3, NEAR) && near(ax + 3, zero, 3, NEAR)) f[12] = f[13] = f[14] = 0.0f;
    }
    for (uint32_t i = 0; i < n; i++) {
        pr_pair *q = &o->p[i]; const uint32_t c = W(list + 8 * i + 4), t = c ? W(c + 8) : 0;
        if (!t) return 0;
        const float *r = PF(t);
        q->body = c;
        for (int j = 0; j < 3; j++) { q->at[j] = r[12 + j]; q->turn[j] = r[j] + 2.0f * r[4 + j]; }
    }
    return 1;
}
static int same(const pr_in *a, const pr_in *b) {
    if (a->phantom != b->phantom || a->n != b->n) return 0;
    if (!near(a->in, b->in, 3, NEARP) || !near(a->in + 3, b->in + 3, 3, NEARV) || !near(a->in + 6, b->in + 6, 9, NEAR)) return 0;
    for (uint32_t i = 0; i < a->n; i++) {
        const pr_pair *p = &a->p[i], *q = &b->p[i];
        if (p->body != q->body || !near(p->at, q->at, 3, NEAR) || !near(p->turn, q->turn, 3, TURN)) return 0;
    }
    return 1;
}

static inline __attribute__((always_inline)) float across(const float *a, const float *b) { const float x = a[0] - b[0], z = a[2] - b[2]; return x * x + z * z; }
static int may_copy(const __typeof__(slot[0]) *s, const pr_in *now, float dt) {
    if (!s->walks || s->in.phantom != now->phantom || s->in.n != now->n || !(dt <= 1.5f * s->dt)) return 0;
    const float part = dt / s->dt, *b = s->by, add[3] = { now->in[0] - s->out[0], now->in[1] - s->out[1], now->in[2] - s->out[2] };
    const float x = b[0] * part, z = b[2] * part, mx = x + add[0], mz = z + add[2];
    if (!(x * x + z * z < STRIDE * STRIDE) || !(mx * mx + mz * mz < STRIDE * STRIDE)) return 0;
    if (!near(add, s->shift, 3, STEADY) || !near(now->in + 3, s->in.in + 3, 3, STEADYV) || !near(now->in + 9, s->in.in + 9, 3, NEAR)) return 0;
    const uint32_t pl = W(PLAYER);
    if (!pl || !(across(PF(pl + 0x50), now->in) > FAR * FAR)) return 0;
    for (uint32_t i = 0; i < now->n; i++) {
        const pr_pair *p = &now->p[i], *q = &s->in.p[i];
        if (p->body != q->body) return 0;
        if (across(p->at, now->in) < 0.04f) continue;   /* the enemy's own body goes with it */
        if (!near(p->at, q->at, 3, NEAR) || !near(p->turn, q->turn, 3, TURN)) return 0;
    }
    return 1;
}

void __wrap_func_0020F470(uint32_t self, float dt) {
    pr_in now;
    const int enemy = FROM_OVERLAY();
    if (!(enemy || FROM_OBJECT()) || !read_in(self, &now)) { __real_func_0020F470(self, dt); return; }
    int k = -1, old = 0;
    for (int i = 0; i < SLOTS; i++) {
        if (slot[i].in.self == self) { k = i; break; }
        if ((int32_t)(slot[i].in.used - slot[old].in.used) < 0) old = i;
    }
    float *p = PF(self + 0x100);
    const int still = k >= 0 && same(&slot[k].in, &now);
    const int known = k >= 0;
    if (!known) k = old;
    __typeof__(&slot[0]) s = &slot[k];
    const int32_t touch = (int32_t)W(self + 0xD4);
    if (still && s->rests && s->left && touch > 0 && touch == s->touch && dt <= 2.0f * s->dt) {
        s->left--; s->in.used = ++clock_;
        for (int i = 0; i < 3; i++) p[i] = s->out[i];
        for (int i = 0; i < 4; i++) p[4 + i] = s->vel[i];
        return;
    }
    if (enemy && known && touch > 0 && touch == s->touch && may_copy(s, &now, dt)) {
        const float part = dt / s->dt;
        s->walks = 0; s->in.used = ++clock_;
        for (int i = 0; i < 3; i++) p[i] = now.in[i] + s->by[i] * part + (i == 1 ? 0.0f : (now.in[3 + i] - s->in.in[3 + i]) * dt);
        for (int i = 0; i < 3; i++) s->out[i] = p[i];
        for (int i = 0; i < 4; i++) p[4 + i] = s->vel[i];
        return;
    }
    const uint8_t rested = still && s->rests;
    __real_func_0020F470(self, dt);
    s->touch = (int32_t)W(self + 0xD4);
    float by[3], add[3];
    for (int i = 0; i < 3; i++) { by[i] = p[i] - now.in[i]; add[i] = now.in[i] - s->out[i]; }
    s->walks = known && s->touch > 0 && near(by, s->by, 3, STEADY) && near(add, s->shift, 3, STEADY) && near(now.in + 3, s->in.in + 3, 3, STEADYV)
        && __builtin_fabsf(by[1]) < 0.02f && __builtin_fabsf(now.in[4]) < 0.5f;
    for (int i = 0; i < 3; i++) { s->by[i] = by[i]; s->shift[i] = add[i]; }
    s->in = now; s->in.used = ++clock_; s->dt = dt;
    s->rests = still && near(p, s->out, 3, REST);
    for (int i = 0; i < 3; i++) s->out[i] = p[i];
    for (int i = 0; i < 4; i++) s->vel[i] = p[4 + i];
    s->left = rested ? PERIOD - 1 : (uint8_t)(k < PERIOD - 1 ? k + 1 : 1);   /* the first time shorter by slot: not all enemies in the same update */
}
