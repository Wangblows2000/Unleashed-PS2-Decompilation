/* Native replacement of the course and scenery models' draw calls (CStageChip; ld --wrap, Makefile GAME_WRAPS), the outer half of the path
 * from a displayer to the draw packets; the inner half is dc_nncull.c (object and node tests), dc_drawsub.c (posed nodes), dc_meshcull.c.
 *
 * func_00113570 (chip): the opaque pass (types 0x307, or 0x305 of a chip with a block number below 0); func_00113790: the translucent one
 *   (0x302).  Both: switched off / other list's chips leave; the light bytes 0x872DB8.. (func_001142C0); shadow owner; texture list
 *   (func_000D9530 -> func_000DAB50 -> func_0051EDE0); model draw.  The opaque one first tests the chip's sphere (func_001139B0).
 * func_00113A20 (chip, types, flags): rigid / two objects / posed / posed with two objects (chip+0x24 & 3).
 * func_000D9580 (matrix, model, types, flags): camera * matrix, object test, node status, draw.
 *
 * One addition: a model none of whose sub-objects has the pass's type leaves before its matrices, tests, node status and pose.  The original
 * did all of that and then drew nothing: every pass of a chip makes its own node status and palette before it reads them, and the packets an
 * empty draw sends only set what the next draw sets again (dc_meshcull.c, "whole object").  Kept as before: flags & 0x1101, a repeat pass.
 * Host test tests/asm_c/test_chipdraw.sh. */
#include <stdint.h>
#include "dc_nnsphere.h"
#include "dc_hidden.h"
#include "dc_mat4.h"

#define W(a) (*(volatile uint32_t *)(uintptr_t)(a))
#define B(a) (*(volatile uint8_t *)(uintptr_t)(a))
#define CD_VIEW   0x0087C1E0u
#define CD_LIGHT  0x00872DB8u   /* bytes: 0, material hook wanted, 1, shadow on */
#define CD_OWNER  0x00872D68u
#define CD_TEXSET 0x00872CB4u
#define CD_HOOK   0x00873D08u
#define CD_REPEAT 0x0089C8ACu

#define A16 uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, float, float, float, float, float, float, float, float
#define F8 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f
#define R1 0, 0, 0, 0, 0, 0, 0, F8
typedef uint32_t (*cd_fn)(A16);
uint32_t func_000DAB50(A16), func_0051EDE0(A16), func_000DF3A0(A16), func_000D9650(A16), func_000D9740(A16), func_000D9B00(A16);   /* translated */
uint32_t func_00532A40(A16), func_00532F30(A16);
uint32_t func_005184C0(uint32_t, uint32_t, uint32_t), func_005169E0(uint32_t, uint32_t), func_005325B0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_005160C0(uint32_t, uint32_t, float);
void *mips_resolve(uint32_t);

#ifdef __sh__
#define CD_AUTO
#else
#define CD_AUTO static   /* host test: an address below 4 GB */
#endif

/* does a draw of obj with these types and flags submit anything? */
static inline int cd_any(uint32_t obj, uint32_t mask, uint32_t flags) {
    const uint32_t a = mask & 7u, b = mask & 0x300u;
    uint32_t f;
    if (dc_ns_find(obj, &f)) {   /* without the model file */
        if (f & NS_EMPTY) return 0;
        if ((flags & 0x1101u) || mask == 0x80000000u || W(CD_REPEAT)) return 1;
        return (f & ((b & 0x100u ? a : 0) | (b & 0x200u ? a << 3 : 0))) != 0;
    }
    uint32_t n = W(obj + 0x38), sub = W(obj + 0x3C);
    if (!n) return 0;
    if ((flags & 0x1101u) || mask == 0x80000000u || W(CD_REPEAT)) return 1;
    do {
        const uint32_t ty = W(sub);
        if ((ty & a) && (ty & b)) return 1;
        sub += 0x14;
    } while (--n);
    return 0;
}

uint32_t __wrap_func_000D9580(uint32_t mtx, uint32_t model, uint32_t mask, uint32_t flags) {
    CD_AUTO uint32_t buf[16] __attribute__((aligned(16)));
    const uint32_t obj = W(model + 4), m = (uint32_t)(uintptr_t)buf;
    if (!cd_any(obj, mask, flags)) return 0;
    dc_mat4_x(m, CD_VIEW, mtx);
    if (func_005169E0(obj, m) == 1) return 1;
    const uint32_t st = W(model + 0x14);
    for (int32_t i = 0, n = (int32_t)W(obj + 0x28); i < n; i++) W(st + 4 * (uint32_t)i) = 0;
    func_005325B0(st, obj, m, 1);
    return (flags & ~2u ? func_00532F30 : func_00532A40)(obj, m, st, mask, flags, 0, 0, 0, F8);
}

uint32_t __wrap_func_00113A20(uint32_t c, uint32_t mask, uint32_t flags) {
    const uint32_t kind = W(c + 0x24) & 3u, m = c + 0x120, model = W(c + (kind & 2u ? 0x70 : 0x68));
    if (!kind) return __wrap_func_000D9580(m, model, mask, flags);
    /* the object at c + 0x110 (kind & 1) is a copy for animated materials, made at c's start: the same sub-object list, but not a bound file */
    if (!cd_any(W(model + 4), mask, flags)) return 0;
    if (kind == 1) return func_000D9650(m, model, c + 0x110, mask, flags, 0, 0, 0, F8);
    if (kind == 2) return func_000D9740(m, model, model, mask, flags, 1, 0, 0, F8);
    return func_000D9B00(m, model, c + 0x110, mask, flags, 0, 0, 0, F8);
}

static uint32_t cd_shadow(uint32_t o, uint32_t on) {   /* func_000F6260 / func_000F6280 */
    W(o + 0x120) = on;
    return func_000DF3A0(o + 0x120, W(o + 0xDC), 0, 0, 0, 0, 0, 0, F8);
}
static inline void cd_fog(uint32_t on) {   /* func_00527C90 */
    W(0x00873E24u) = on ? 0x20u : 0;
    W(0x00873E28u) = on ? 0xFFFFFFFFu : 0xFFFFFFDFu;
}

static uint32_t cd_draw(uint32_t c, uint32_t opaque) {
    if (!W(c + 0x194) || !B(c + 0x28)) return 0;
    if (B(c + 0x2E) == 1 && (int32_t)W(c + 0x40) >= 0) return 0;
    if (dc_hid_part(c)) { B(c + 0x28) = 0; return 0; }   /* whole behind the course: as one outside the view.  First, so that every part is known before one is switched off */
    if (opaque && W(c + 0x4C) != 8) {   /* func_001139B0: outside the view: off until the next update */
        const uint32_t cam = W(0x00872CACu);
        const uint32_t m = ((cd_fn)mips_resolve(W(W(cam) + 0x24)))(cam, R1);
        const uint32_t obj = W(W(c + 0x68) + 4);
        uint32_t f;
        const float *sph = dc_ns_find(obj, &f);
        if (!sph) sph = (const float *)(uintptr_t)obj;
        if (func_005160C0(c + 0x160, m, sph[3]) == 0x10) { B(c + 0x28) = 0; dc_hid_end(); return 0; }
    }
    /* func_001142C0 */
    const uint32_t p = W(CD_OWNER), q = W(p), o = q ? W(q) : 0;
    uint32_t on = 1;
    if (p && o) on = W(o + 0x120) != 0;
    B(CD_LIGHT) = 0; B(CD_LIGHT + 1) = 0; B(CD_LIGHT + 2) = 0; B(CD_LIGHT + 3) = (uint8_t)on;

    const uint32_t own = B(c + 0x2B) == 1;
    if (own) { if (o) { cd_shadow(o, 0); cd_fog(0); B(CD_LIGHT + 3) = 0; } }
    else if (on && o) cd_shadow(o, 1);
    if (opaque && B(c + 0x2A) == 1) {   /* a sky: moved with the camera */
        W(c + 0x150) = W(o + 0x14C); W(c + 0x158) = W(o + 0x154);
        W(c + 0x160) = W(c + 0x150); W(c + 0x168) = W(c + 0x158);
    }
    const uint32_t near = (int32_t)W(c + 0x40) >= 0;
    if (B(c + 0x2F) == 1) B(CD_LIGHT + 2) = 1;
    if (near) { B(CD_LIGHT + 2) = 0; B(CD_LIGHT + 1) = 1; }

    const uint32_t hook = W(CD_HOOK);
    if (opaque && B(CD_LIGHT + 1) == 1) W(CD_HOOK) = 0x001133B0u;
    /* func_000D9530 (chip + 0xF8) */
    if (W(c + 0xFC)) {
        if (W(c + 0x108) == W(0x00815CA0u)) func_0051EDE0(W(c + 0x104), R1);
        else func_000DAB50(c + 0xF8, R1);
    }
    W(CD_TEXSET) = c + 0xF8;
    if (!opaque) __wrap_func_00113A20(c, 0x302, 0);
    else {
        if (near) __wrap_func_00113A20(c, 0x307, 0); else __wrap_func_00113A20(c, 0x305, 0x60);
        W(CD_HOOK) = hook;
    }
    dc_hid_end();
    if (B(c + 0x2B) == 1) {
        if (o || !opaque) B(CD_LIGHT + 3) = (uint8_t)on;
        if (o) { cd_shadow(o, on); cd_fog(on); }
    }
    return 0;
}
uint32_t __wrap_func_00113570(uint32_t c) { return cd_draw(c, 1); }
uint32_t __wrap_func_00113790(uint32_t c) { return cd_draw(c, 0); }
