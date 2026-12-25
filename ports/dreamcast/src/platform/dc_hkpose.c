/* Native, exact replacements of the per-update passes around the Havok animation sampling (bin2asm units; ld --wrap,
 * Makefile GAME_WRAPS): same memory writes and calls as the translation, float operations in its order (product rounded,
 * then the sum; -ffp-contract=off). Results the callers ignore are returned as 0. Host test tests/asm_c/test_hkpose.sh.
 *
 * func_00543E90 (hkaAnimatedSkeleton::stepDeltaTime: this a0, dt f12): vcall +0x14 (control, dt) for every control
 *   (+0x10 array, +0x14 count). Nearly all are func_00542890: inlined, with the next control prefetched (169 controls of
 *   five cache lines an update at night; the misses are 40 % of the cost). hw-c18 night: 0.44 ms an update.
 * func_00542890 (hkaDefaultAnimationControl::update: this a0, dt f12): local time +8 += dt * speed +0x34, wrapped to the
 *   binding's animation length less the crops +0x7C / +0x80 (loops counted in +0x38 / +0x3C, limit +0x40); ease +0x74
 *   += |dt| * +0x70 up to 1 (state +0x78); weight +0xC = +0x30 * cubic (+0x50 or +0x60); listeners +0x84 / +0x88 told of
 *   loops (vtable +8 / +0xC) and ease ends (+0x10 / +0x14). */
#include <stdint.h>
#include <math.h>
typedef float __attribute__((may_alias)) hp_f;
#define HP_W(a) (*(uint32_t *)(uintptr_t)(a))
#define HP_F(a) (*(hp_f *)(uintptr_t)(a))
#define HP_B(a) (*(int8_t *)(uintptr_t)(a))
#define HP_P(a) ((hp_f *)(uintptr_t)(a))
#define HP_PREF(a) __builtin_prefetch((const void *)(uintptr_t)(a))
#define HP_ARGS uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t t0, uint32_t t1, uint32_t t2, uint32_t t3, \
    float f12, float f13, float f14, float f15, float f16, float f17, float f18, float f19
#define HP_MON 0x00872F68u  /* monitor stream */
typedef uint32_t (*hp_fn16)(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t,
                            float, float, float, float, float, float, float, float);
typedef struct { volatile uint32_t key; void *volatile fn; } hp_ic_t;
void *dc_ic_miss(hp_ic_t *ic, uint32_t addr);
extern volatile uint32_t dc_mips_argsp;
void mips_trap_insn(const char *insn, const char *fn);
/* a virtual call with an own frame for the callee's stack arguments */
static __attribute__((noinline)) uint32_t hp_vcall(hp_ic_t *ic, uint32_t fn, uint32_t a0, uint32_t a1, uint32_t a2, float f12) {
    uint32_t fr[4] __attribute__((aligned(16)));
    void *f = (void *)(uintptr_t)fn;
#ifdef __sh__
    if (__builtin_expect((int32_t)(fn << 1 | fn) >= 0, 0))   /* else the linked function itself (vtables are patched at build time) */
#endif
    {   const uint32_t k1 = ic->key; f = ic->fn; const uint32_t k2 = ic->key;
        if (__builtin_expect(k1 != fn || k2 != fn || !fn, 0)) f = dc_ic_miss(ic, fn);
    }
    __asm__ __volatile__("" : : "r"(fr) : "memory");
    dc_mips_argsp = (uint32_t)(uintptr_t)fr;
    return ((hp_fn16)f)(a0, a1, a2, 0, 0, 0, 0, 0, f12, 0, 0, 0, 0, 0, 0, 0);
}
static hp_ic_t hp_ic_ctl, hp_ic_lis;

/* told: loops n != 0, or an ease that ended; cold */
static __attribute__((noinline)) void hp_ctl_tell(uint32_t c, float dt, int32_t loops, int ended) {
    if (loops)
        for (int32_t i = 0; i < (int32_t)HP_W(c + 0x88); i++) {
            const uint32_t l = HP_W(HP_W(c + 0x84) + 4 * (uint32_t)i);
            hp_vcall(&hp_ic_lis, HP_W(HP_W(l) + (loops > 0 ? 8 : 0xC)), l, c, (uint32_t)(loops > 0 ? loops : -loops), dt);
        }
    if (ended)
        for (int32_t i = 0; i < (int32_t)HP_W(c + 0x88); i++) {
            const uint32_t l = HP_W(HP_W(c + 0x84) + 4 * (uint32_t)i);
            hp_vcall(&hp_ic_lis, HP_W(HP_W(l) + (HP_W(c + 0x78) < 2 ? 0x10 : 0x14)), l, c, 0, dt);
        }
}
/* nx: the next control to fetch (its lines are asked for one at a time: the CPU has one outstanding prefetch) */
static inline __attribute__((always_inline)) void hp_ctl_step(uint32_t c, float dt, uint32_t nx) {
    const uint32_t bind = HP_W(c + 0x1C);
    float len = 0x1.ffffdcp127f;   /* 0x7F7FFFEE */
    const float crop = HP_F(c + 0x7C);
    if (bind) {
        const uint32_t anim = HP_W(bind);
        if (anim) {
            len = HP_F(anim + 0xC) - HP_F(c + 0x80) - crop;
            if (!(0.0f <= len)) len = 0.0f;
        }
    }
    float t = HP_F(c + 8) - crop;
    if (t < 0.0f) t = 0.0f;
    HP_PREF(nx);
    if (len != 0.0f) {
        int32_t loops = 0;
        int ended = 0;
        t = t + dt * HP_F(c + 0x34);
        if (!(t <= len)) {
            loops = (int32_t)(t / len);
            t = t - len * (float)loops;
            if (t <= 0.0f) t = 0.0f;
            HP_W(c + 0x38) += (uint32_t)loops;
        } else if (t < 0.0f) {
            const int32_t n = (int32_t)(-t / len) + 1;
            t = t + len * (float)n;
            if (!(t < len)) t = len;
            HP_W(c + 0x3C) += (uint32_t)n;
            loops = -n;
        }
        HP_PREF(nx + 0x20);
        const int32_t lim = (int32_t)HP_W(c + 0x40);
        if (__builtin_expect(lim > 0, 0)) {
            if (HP_W(c + 0x38) >= (uint32_t)lim) { t = len; HP_F(c + 0x34) = 0.0f; }
            else if (HP_W(c + 0x3C) >= (uint32_t)lim + 1u) { t = 0.0f; HP_F(c + 0x34) = 0.0f; }
        }
        float x = HP_F(c + 0x74);
        if (x < 1.0f) {
            x = x + HP_F(c + 0x70) * fabsf(dt);
            if (!(x < 1.0f)) { x = 1.0f; HP_W(c + 0x78) = HP_W(c + 0x78) == 0 ? 1 : 3; ended = 1; }
            HP_F(c + 0x74) = x;
        }
        HP_PREF(nx + 0x40);
        const hp_f *k = HP_P(c + (HP_W(c + 0x78) < 2 ? 0x50 : 0x60));
        const float k0 = k[0], c1 = 3.0f * k[1], c2 = 3.0f * k[2];
        const float xx = x * x;
        const float q2 = xx * (c2 + (3.0f * k0 - 6.0f * k[1]));
        const float q3 = (x * xx) * (k[3] + ((c1 - k0) - c2));
        const float q1 = -3.0f * k0 + c1;
        HP_PREF(nx + 0x60);
        HP_F(c + 0xC) = HP_F(c + 0x30) * (k0 + ((q3 + q2) + x * q1));
        if (__builtin_expect((loops | ended) && (int32_t)HP_W(c + 0x88) > 0, 0)) {
            HP_F(c + 8) = t;   /* a listener sees it */
            hp_ctl_tell(c, dt, loops, ended);
            HP_F(c + 8) = HP_F(c + 8) + HP_F(c + 0x7C);
            return;
        }
    }
    HP_F(c + 8) = t + crop;
    HP_PREF(nx + 0x80);
}
uint32_t __wrap_func_00542890(HP_ARGS) { hp_ctl_step(a0, f12, a0); return 0; }

static __attribute__((noinline)) void hp_mon(uint32_t name) {
    const uint32_t m = HP_W(HP_MON);
    if (!(HP_W(m + 4) < HP_W(m + 0xC))) return;
    HP_W(HP_W(m + 4)) = name;
    mips_trap_insn("mfc0", "func_00543E90");
}
uint32_t __wrap_func_00543E90(HP_ARGS) {
    hp_mon(0x0076D280u);
    for (int32_t i = 0; i < (int32_t)HP_W(a0 + 0x14); i++) {
        const uint32_t *p = (const uint32_t *)(uintptr_t)(HP_W(a0 + 0x10) + 4 * (uint32_t)i);
        const uint32_t c = p[0], fn = HP_W(HP_W(c) + 0x14);
        /* the vtable word: patched to the linked function at build time, or the PS2 address */
        if (__builtin_expect(fn == (uint32_t)(uintptr_t)&__wrap_func_00542890 || fn == 0x00542890u, 1)) hp_ctl_step(c, f12, i + 1 < (int32_t)HP_W(a0 + 0x14) ? p[1] : c);
        else hp_vcall(&hp_ic_ctl, fn, c, 0, 0, f12);
    }
    hp_mon(0x0076D290u);
    return 0;
}

/* hkaPose bones: 48 bytes {translation xyzw, rotation xyzw, scale xyzw}; pose +0 skeleton (+4 s16 parents, +0x10 count),
 * +4 local array, +0x10 model array, +0x1C flag bytes (1 local out of date, 2 model out of date, 8 to do), +0x29 synced.
 * The rotation constant (four floats at 0x8198B0) is -0.5 in every lane. */

/* d = p * l (a model bone from its parent's and its local one) */
static inline __attribute__((always_inline)) void hp_mul(hp_f *d, const hp_f *p, const hp_f *l) {
    const float px = p[4], py = p[5], pz = p[6], pw = p[7];
    {   const float lx = l[0], ly = l[1], lz = l[2], k = -0.5f + pw * pw;
        const float dot = (px * lx + py * ly) + pz * lz;
        const float x = (lx * k + dot * px) + (py * lz - pz * ly) * pw;
        const float y = (ly * k + dot * py) + (pz * lx - px * lz) * pw;
        const float z = (lz * k + dot * pz) + (px * ly - py * lx) * pw;
        const float w = l[3] * k + dot * pw;
        d[0] = p[0] + (x + x); d[1] = p[1] + (y + y); d[2] = p[2] + (z + z); d[3] = p[3] + (w + w);
    }
    {   const float bx = l[4], by = l[5], bz = l[6], bw = l[7];
        const float x = ((py * bz - pz * by) + pw * bx) + bw * px;
        const float y = ((pz * bx - px * bz) + pw * by) + bw * py;
        const float z = ((px * by - py * bx) + pw * bz) + bw * pz;
        d[7] = pw * bw - ((px * bx + py * by) + pz * bz);
        d[4] = x; d[5] = y; d[6] = z;
    }
    {   const float x = p[8] * l[8], y = p[9] * l[9], z = p[10] * l[10], w = p[11] * l[11];
        d[8] = x; d[9] = y; d[10] = z; d[11] = w;
    }
}
/* v turned by the conjugate of p's rotation, halved; o[3] = v.w * k, ret = dot */
static inline __attribute__((always_inline)) float hp_unrot(float *o, const hp_f *p, const hp_f *v) {
    const float px = p[4], py = p[5], pz = p[6], pw = p[7], vx = v[0], vy = v[1], vz = v[2], k = -0.5f + pw * pw;
    const float dot = (px * vx + py * vy) + pz * vz;
    o[0] = (vx * k + dot * px) + (vy * pz - vz * py) * pw;
    o[1] = (vy * k + dot * py) + (vz * px - vx * pz) * pw;
    o[2] = (vz * k + dot * pz) + (vx * py - vy * px) * pw;
    o[3] = v[3] * k;
    return dot;
}
/* 1 / s; by zero the EE gives the largest number */
static inline __attribute__((always_inline)) float hp_inv1(float s) {
    return s == 1.0f ? 1.0f : __builtin_expect(s == 0.0f, 0) ? __builtin_copysignf(0x1.fffffep127f, s) : 1.0f / s;
}
/* d = inverse (p) * m (a local bone from the two model ones). The rotations by the conjugate share their terms: the
 * signs move through products and sums exactly (round toward zero). */
static inline __attribute__((always_inline)) void hp_rel(hp_f *d, const hp_f *p, const hp_f *m) {
    float a[4], b[4];
    const float da = hp_unrot(a, p, p), db = hp_unrot(b, p, m), pw = p[7];
    {   const float aw = a[3] + da * pw, bw = b[3] - db * pw;
        const float x = (b[0] + b[0]) - (a[0] + a[0]), y = (b[1] + b[1]) - (a[1] + a[1]);
        const float z = (b[2] + b[2]) - (a[2] + a[2]), w = (bw + bw) - (aw + aw);
        const float px = p[4], py = p[5], pz = p[6], bx = m[4], by = m[5], bz = m[6], mw = m[7];
        const float qx = ((pz * by - py * bz) + pw * bx) - mw * px;
        const float qy = ((px * bz - pz * bx) + pw * by) - mw * py;
        const float qz = ((py * bx - px * by) + pw * bz) - mw * pz;
        const float qw = pw * mw + ((px * bx + py * by) + pz * bz);
        const float sx = hp_inv1(p[8]) * m[8], sy = hp_inv1(p[9]) * m[9], sz = hp_inv1(p[10]) * m[10], sw = 0.0f * m[11];
        d[0] = x; d[1] = y; d[2] = z; d[3] = w; d[4] = qx; d[5] = qy; d[6] = qz; d[7] = qw;
        d[8] = sx; d[9] = sy; d[10] = sz; d[11] = sw;
    }
}
static inline __attribute__((always_inline)) void hp_copy48(uint32_t d, uint32_t s) {
    uint32_t *a = (uint32_t *)(uintptr_t)d; const uint32_t *b = (const uint32_t *)(uintptr_t)s;
    for (int k = 0; k < 12; k += 4) { const uint32_t x = b[k], y = b[k + 1], z = b[k + 2], w = b[k + 3]; a[k] = x; a[k + 1] = y; a[k + 2] = z; a[k + 3] = w; }
}
#define HP_FLAGS(p) ((int8_t *)(uintptr_t)HP_W((p) + 0x1C))
#define HP_PARENTS(p) ((const int16_t *)(uintptr_t)HP_W(HP_W(p) + 4))

/* func_00545270 (pose, bone): hkaPose::calculateBoneModelSpace; returns the model bone */
uint32_t __wrap_func_00545270(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3) {
    int8_t *const fl = HP_FLAGS(a0);
    const int16_t *const par = HP_PARENTS(a0);
    const uint32_t local = HP_W(a0 + 4), model = HP_W(a0 + 0x10);
    int32_t b = (int32_t)a1;
    while (fl[b] & 2) {
        if (par[b] == -1) { hp_copy48(model + 48u * (uint32_t)b, local + 48u * (uint32_t)b); fl[b] &= ~2; break; }
        fl[b] |= 8;
        b = par[b];
    }
    for (b++; b <= (int32_t)a1; b++) {
        if (!(fl[b] & 8)) continue;
        hp_mul(HP_P(model + 48u * (uint32_t)b), HP_P(model + 48u * (uint32_t)(int32_t)par[b]), HP_P(local + 48u * (uint32_t)b));
        fl[b] &= ~10;
    }
    return model + 48u * a1;
}
/* func_0025E800 (dst, parent, model): dst = inverse (parent) * model */
uint32_t __wrap_func_0025E800(uint32_t a0, uint32_t a1, uint32_t a2) {
    hp_rel(HP_P(a0), HP_P(a1), HP_P(a2));
    return 0;
}
/* func_0054D6C0 (dst, src): dst = inverse (src) */
uint32_t __wrap_func_0054D6C0(uint32_t a0, uint32_t a1) {
    const hp_f *s = HP_P(a1);
    hp_f *d = HP_P(a0);
    float a[4];
    const float dot = hp_unrot(a, s, s), w = a[3] + dot * s[7];
    const float qx = -s[4], qy = -s[5], qz = -s[6], qw = s[7], sx = hp_inv1(s[8]), sy = hp_inv1(s[9]), sz = hp_inv1(s[10]);
    d[0] = -(a[0] + a[0]); d[1] = -(a[1] + a[1]); d[2] = -(a[2] + a[2]); d[3] = -(w + w);
    d[4] = qx; d[5] = qy; d[6] = qz; d[7] = qw;
    d[8] = sx; d[9] = sy; d[10] = sz; d[11] = 0.0f;
    return 0;
}
/* func_0025E3F0 (animated model, scale f12): every bone's model translation times the scale. The original asks for each
 * bone, brings its children up to date first (func_0025EB60: a scan of the parent table per bone) and then writes the
 * scaled one: with the parents before their children that is one pass that brings the pose up to date and one that
 * scales it. All flags end as 1, pose +0x29 as 0. */
uint32_t __real_func_0025E3F0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, float f12);
uint32_t __wrap_func_0025E3F0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, float f12) {
    const uint32_t p = HP_W(a0 + 0x30);
    const int32_t n = (int32_t)HP_W(HP_W(a0 + 0x28) + 0x10);
    if (n <= 0) return 0;
    int8_t *const fl = HP_FLAGS(p);
    const int16_t *const par = HP_PARENTS(p);
    int32_t b;
    for (b = 0; b < n; b++) if (par[b] >= b || par[b] < -1) break;
    if (__builtin_expect(b < n || (int32_t)HP_W(HP_W(p) + 0x10) != n, 0)) return __real_func_0025E3F0(a0, a1, a2, a3, f12);
    const uint32_t local = HP_W(p + 4), model = HP_W(p + 0x10);
    uint32_t l = local, m = model;
    for (b = 0; b < n; b++, l += 48, m += 48) {
        HP_PREF(l + 64);
        if (fl[b] & 2) {
            if (par[b] == -1) hp_copy48(m, l);
            else hp_mul(HP_P(m), HP_P(model + 48u * (uint32_t)(int32_t)par[b]), HP_P(l));
        }
        fl[b] = 1;
    }
    for (b = 0, m = model; b < n; b++, m += 48) {
        hp_f *t = HP_P(m);
        const float x = t[0] * f12, y = t[1] * f12, z = t[2] * f12, w = t[3] * f12;
        t[0] = x; t[1] = y; t[2] = z; t[3] = w;
    }
    HP_B(p + 0x29) = 0;
    return 0;
}

/* func_002602E0 (animated model a0, matrix a1, a2, draw flags a3, new pose t0): the model's nodes from the pose (node ->
 * bone map +0x80; a local bone out of date is made from the model bones), written as NN {t, q, s} rows to +0x1C, then the
 * NN matrix palette and the draw. */
uint32_t func_005184C0(uint32_t, uint32_t, uint32_t);
uint32_t func_0051E430(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_000D94E0(void);
uint32_t func_0051D960(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_0052CA90(HP_ARGS);
uint32_t func_005239A0(HP_ARGS);
static __attribute__((noinline)) void hp_nodes(uint32_t a0, int32_t n) {
    const uint32_t p = HP_W(a0 + 0x30);
    const int32_t *const map = (const int32_t *)(uintptr_t)HP_W(a0 + 0x80);
    int8_t *const fl = HP_FLAGS(p);
    const int16_t *const par = HP_PARENTS(p);
    const uint32_t local = HP_W(p + 4), model = HP_W(p + 0x10);
    uint32_t d = HP_W(a0 + 0x1C);
    for (int32_t i = 0; i < n; i++, d += 48) {
        const int32_t b = map[i];
        if (b < 0) continue;
        const uint32_t l = local + 48u * (uint32_t)b;
        if (fl[b] & 1) {
            const uint32_t m = model + 48u * (uint32_t)b;
            if (par[b] != -1) {
                if (fl[par[b]] & 2) __wrap_func_00545270(p, (uint32_t)(int32_t)par[b], 0, 0);
                hp_rel(HP_P(l), HP_P(model + 48u * (uint32_t)(int32_t)par[b]), HP_P(m));
            } else hp_copy48(l, m);
            fl[b] &= ~1;
        }
        {   const uint32_t *s = (const uint32_t *)(uintptr_t)l;
            uint32_t *o = (uint32_t *)(uintptr_t)d;
            uint32_t x = s[0], y = s[1], z = s[2], w;
            o[0] = x; o[1] = y; o[2] = z;
            x = s[4]; y = s[5]; z = s[6]; w = s[7]; o[4] = x; o[5] = y; o[6] = z; o[7] = w;
            x = s[8]; y = s[9]; z = s[10]; o[8] = x; o[9] = y; o[10] = z;
        }
    }
}
static hp_ic_t hp_ic_view;
uint32_t __wrap_func_002602E0(HP_ARGS) {
    struct { uint32_t stack[8]; float m[16]; } fr __attribute__((aligned(32)));   /* stack arguments of the callees; matrix */
    const uint32_t obj = HP_W(a0 + 4);
    if (t0) {
        const uint32_t rows = HP_W(a0 + 0x1C), mat = (uint32_t)(uintptr_t)fr.m;
        hp_nodes(a0, (int32_t)HP_W(obj + 0x28));
        const uint32_t view = HP_W(0x00877F70u - 21188u);
        const uint32_t v = hp_vcall(&hp_ic_view, HP_W(HP_W(view) + 0x24), view, 0, 0, f12);
        __asm__ __volatile__("" : : "r"(&fr) : "memory");
        dc_mips_argsp = (uint32_t)(uintptr_t)&fr;
        func_005184C0(mat, v, a1);
        func_0051E430(HP_W(a0 + 0x14), HP_W(obj + 0x28), 0, 0, 0);
        const uint32_t st = func_000D94E0();
        func_0051D960(HP_W(a0 + 0x10), HP_W(a0 + 0x14), obj, rows, mat, st, 0);
    }
    __asm__ __volatile__("" : : "r"(&fr) : "memory");
    dc_mips_argsp = (uint32_t)(uintptr_t)&fr;
    return ((a3 & ~2u) ? func_0052CA90 : func_005239A0)(obj, HP_W(a0 + 0x10), HP_W(a0 + 0x14), a2, a3, 0, 0, 0, f12, f13, f14, f15, f16, f17, f18, f19);
}

/* The combine passes of func_00543FF0 (src/platform/dc_hkasample.c). Block: +0 sampled bones, +4 last index, +8 bone
 * limit, +0xC weight, +0x10 weight bytes (/ 255) or 0, +0x14 s16 track -> bone map. */
static inline __attribute__((always_inline)) float hp_rsqrt1(float l) {   /* by zero the EE gives the largest number */
    return __builtin_expect(l == 0.0f, 0) ? 0x1.fffffep127f : 1.0f / __builtin_sqrtf(__builtin_fabsf(l));
}
/* func_005432C0 (block, pose, bone weights): pose += weight * sample, rotations on the pose's side of the sphere */
uint32_t __wrap_func_005432C0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t t0, uint32_t t1) {
    const int32_t last = (int32_t)HP_W(a0 + 4);
    const uint32_t lim = HP_W(a0 + 8);
    const float w0 = HP_F(a0 + 0xC);
    const uint8_t *const by = (const uint8_t *)(uintptr_t)HP_W(a0 + 0x10);
    const int16_t *const map = (const int16_t *)(uintptr_t)HP_W(a0 + 0x14);
    uint32_t sp = HP_W(a0);
    for (int32_t t = 0; t <= last; t++, sp += 48) {
        int32_t b = t;
        if (map) { b = map[t]; if (b < 0 || (uint32_t)b >= lim) continue; }
        const float w = by ? w0 * (map ? 0x1.010102p-8f * (float)by[t] : (float)by[t]) : w0;   /* without a map the original leaves / 255 out */
        const hp_f *s = HP_P(sp);
        hp_f *d = HP_P(a1 + 48u * (uint32_t)b);
        HP_PREF(sp + 64);
#define HP_ADD(k, f) { const float p_ = (f) * s[k]; d[k] = d[k] + p_; }
        HP_ADD(0, w) HP_ADD(1, w) HP_ADD(2, w) HP_ADD(3, w)
        const float s4 = s[4], s5 = s[5], s6 = s[6], s7 = s[7], d4 = d[4], d5 = d[5], d6 = d[6], d7 = d[7];
        const float dot = (d6 * s6 + (d5 * s5 + d4 * s4)) + d7 * s7;
        const float g = dot < 0.0f ? -w : w;
        d[4] = d4 + g * s4; d[5] = d5 + g * s5; d[6] = d6 + g * s6; d[7] = d7 + g * s7;
        HP_ADD(8, w) HP_ADD(9, w) HP_ADD(10, w) HP_ADD(11, w)
#undef HP_ADD
        if (map || a2) HP_F(a2 + 4u * (uint32_t)b) = HP_F(a2 + 4u * (uint32_t)b) + w;
    }
    return 0;
}
/* func_0054D3C0 (pose, bone weights, count): divides by the weights (mostly 1: nothing to do), unit rotations */
uint32_t __wrap_func_0054D3C0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t t0) {
    const int32_t n = (int32_t)a2, whole = n & ~3;
    for (int32_t i = 0; i < n; i++) {
        hp_f *d = HP_P(a0 + 48u * (uint32_t)i);
        const float w = HP_F(a1 + 4u * (uint32_t)i);
        if (w != 1.0f) {
            const float f = hp_inv1(w);
            for (int k = 0; k < 4; k++) { const float x = d[k] * f, y = d[k + 8] * f; d[k] = x; d[k + 8] = y; }
        }
        const float x = d[4], y = d[5], z = d[6], q = d[7], l = (z * z + (x * x + y * y)) + q * q;
        const float r = i >= whole && l == 0.0f ? 0.0f : hp_rsqrt1(l);
        d[4] = x * r; d[5] = y * r; d[6] = z * r; d[7] = q * r;
    }
    return 0;
}
/* func_005436F0 (block, pose): additive: pose = (1 - weight) * pose + weight * (sample * pose), unit rotations */
uint32_t __wrap_func_005436F0(uint32_t a0, uint32_t a1) {
    const int32_t last = (int32_t)HP_W(a0 + 4);
    const uint32_t lim = HP_W(a0 + 8);
    const float w0 = HP_F(a0 + 0xC);
    const uint8_t *const by = (const uint8_t *)(uintptr_t)HP_W(a0 + 0x10);
    const int16_t *const map = (const int16_t *)(uintptr_t)HP_W(a0 + 0x14);
    uint32_t sp = HP_W(a0);
    for (int32_t t = 0; t <= last; t++, sp += 48) {
        const int32_t b = map[t];
        if (b < 0 || (uint32_t)b >= lim) continue;
        const float w = by ? w0 * (0x1.010102p-8f * (float)by[t]) : w0, v = 1.0f - w;
        hp_f *d = HP_P(a1 + 48u * (uint32_t)b);
        float m[12];
        hp_mul(m, HP_P(sp), d);
        for (int k = 0; k < 4; k++) { const float x = v * d[k] + w * m[k], y = v * d[k + 8] + w * m[k + 8]; d[k] = x; d[k + 8] = y; }
        const float x0 = d[4], y0 = d[5], z0 = d[6], q0 = d[7];
        const float dot = (z0 * m[6] + (x0 * m[4] + y0 * m[5])) + q0 * m[7];
        const float g = dot < 0.0f ? -w : w;
        const float x = g * m[4] + v * x0, y = g * m[5] + v * y0, z = g * m[6] + v * z0, q = g * m[7] + v * q0;
        const float l = (z * z + (x * x + y * y)) + q * q, r = l == 0.0f ? 0.0f : hp_rsqrt1(l);
        d[4] = x * r; d[5] = y * r; d[6] = z * r; d[7] = q * r;
    }
    return 0;
}

/* func_00260250 (animated model, name): the bone of the node with that name (names: +0x7C -> +8, rows {?, char *}; count
 * object +4 -> +0x28; map +0x80), -1 without one. Eleven calls an update at night go through half the list each: the
 * node found last time for a (model, name) pair is tried first. */
static inline __attribute__((always_inline)) int hp_same(const char *a, const char *b) {
    while (*a == *b) { if (!*a) return 1; a++; b++; }
    return 0;
}
uint32_t __wrap_func_00260250(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3) {
    static struct { uint32_t model, name, rows; int32_t i; } memo[32];
    const int32_t n = (int32_t)HP_W(HP_W(a0 + 4) + 0x28);
    if (n <= 0) return 0xFFFFFFFFu;
    const uint32_t rows = HP_W(HP_W(a0 + 0x7C) + 8);
    const char *const s = (const char *)(uintptr_t)a1;
    __typeof__(&memo[0]) e = &memo[(a1 >> 3 ^ a1 >> 8 ^ a0 >> 5) & 31u];
    int32_t i = 0;
#define HP_NAME(k) ((const char *)(uintptr_t)HP_W(rows + 8 * (uint32_t)(k) + 4))
    if (e->model == a0 && e->name == a1 && e->rows == rows && e->i < n && hp_same(s, HP_NAME(e->i))) i = e->i;
    else {
        while (i < n && !hp_same(s, HP_NAME(i))) i++;
        if (i == n) return 0xFFFFFFFFu;
        e->model = a0; e->name = a1; e->rows = rows; e->i = i;
    }
#undef HP_NAME
    return HP_W(HP_W(a0 + 0x80) + 4 * (uint32_t)i);
}

/* func_005447E0 (hkaAnimatedSkeleton::getDeltaReferenceFrame: this a0, out a1, dt f12): only controls with a weight count,
 * one or two of 169: the original gets a list of those (it reads +0x10 array, +0x14 count, +0x20 threshold of a0) */
uint32_t __real_func_005447E0(HP_ARGS);
uint32_t __wrap_func_005447E0(HP_ARGS) {
    uint32_t few[16], me[9];
    const uint32_t *p = (const uint32_t *)(uintptr_t)HP_W(a0 + 0x10);
    const int32_t n = (int32_t)HP_W(a0 + 0x14);
    int32_t k = 0;
    for (int32_t i = 0; i < n; i++) {
        if (i + 2 < n) HP_PREF(p[i + 2]);
        if (HP_F(p[i] + 0xC) <= 0.0f) continue;
        if (k == 16) return __real_func_005447E0(a0, a1, a2, a3, t0, t1, t2, t3, f12, f13, f14, f15, f16, f17, f18, f19);
        few[k++] = p[i];
    }
    me[4] = (uint32_t)(uintptr_t)few; me[5] = (uint32_t)k; me[8] = HP_W(a0 + 0x20);
    return __real_func_005447E0((uint32_t)(uintptr_t)me, a1, a2, a3, t0, t1, t2, t3, f12, f13, f14, f15, f16, f17, f18, f19);
}
