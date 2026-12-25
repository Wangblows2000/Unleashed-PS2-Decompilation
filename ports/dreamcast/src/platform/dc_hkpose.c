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
    const uint32_t k1 = ic->key; void *f = ic->fn; const uint32_t k2 = ic->key;
    if (__builtin_expect(k1 != fn || k2 != fn || !fn, 0)) f = dc_ic_miss(ic, fn);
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
        if (__builtin_expect(fn == 0x00542890u, 1)) hp_ctl_step(c, f12, i + 1 < (int32_t)HP_W(a0 + 0x14) ? p[1] : c);
        else hp_vcall(&hp_ic_ctl, fn, c, 0, 0, f12);
    }
    hp_mon(0x0076D290u);
    return 0;
}
