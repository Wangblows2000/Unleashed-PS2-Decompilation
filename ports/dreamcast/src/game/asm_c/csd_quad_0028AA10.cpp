/* func_0028AA10 (sprite, scene, attr) -- CSD quad vertex placement, decomp src/gameplay/v01_func_0028AA10.cpp with the
 * leaves it calls in the same unit: 0028C280 per vertex (out = 2x3 matrix at sprite+0 applied to (x, y): the decomp
 * unit s161, both results computed before either store), 0028F7B0 (*0x8813F8), 0028F6D0 = 0028F710 (ox = *0x8813D0,
 * oy = *0x8813D4) then 0028F730 (ox *= *0x8813C0, oy *= *0x8813C4). 0028BCD0 (scale curve, asm unit) stays a call.
 * Every statement is the decomp units' own, in their order (4 calls per quad become straight code).
 * b190p DR PROF: 0.13 ms/frame self. ABI: as the decomp unit. Host check tests/asm_c/test_csd_node.sh. */
#include <stdint.h>
typedef uint32_t u32; typedef int32_t s32; typedef float f32;
struct V20 { f32 x, y; char pad[0xC]; };
struct V12 { f32 x, y, z; };
struct Prm { s32 x0; char pad[0x3C]; f32 x40; };
struct Spr {
    char pad0[8]; f32 x8; char padC[8]; f32 x14; char pad18[0x70];
    s32 x88; void* x8C; void* x90; s32 x94;
};
extern "C" f32 D_008813C0, D_008813C4, D_008813D0, D_008813D4, D_008813F8;
extern "C" void func_0028BCD0(f32*, f32*, Prm*, void*);
static inline __attribute__((always_inline)) void cq_c280(f32* out, f32* m, f32* v) {
    f32 y = m[5] + (m[3] * v[0] + m[4] * v[1]);
    f32 x = m[2] + (m[0] * v[0] + m[1] * v[1]);
    out[0] = x;
    out[1] = y;
}
extern "C" void func_0028AA10(Spr* self, Prm* p, void* q) {
    f32 k = 1.3333f;
    if (p->x0 > 0) k = p->x40;
    f32 inv = k / D_008813F8;
    f32 ox, oy;
    ox = D_008813D0;
    oy = D_008813D4;
    ox = ox * D_008813C0;
    oy = oy * D_008813C4;
    f32 sx = 1.0f;
    f32 sy = 1.0f;
    func_0028BCD0(&sx, &sy, p, q);
    f32 cy, cx;
    cx = self->x8;
    cy = self->x14;
    if (self->x94) {
        V20* src = (V20*)self->x8C;
        V20* dst = (V20*)self->x90;
        s32 vi = 0;
        for (s32 j = 0; j < self->x88; j++) {
            for (s32 i = 0; i < 4; i++) {
                V20* s = &src[vi];
                f32* py = &s->y;
                V20* d = &dst[vi];
                *py /= inv;
                cq_c280((f32*)d, (f32*)self, (f32*)s);
                vi++;
                d->x -= cx;
                d->y -= cy;
                d->x *= sx;
                d->y *= sy;
                d->x += cx;
                d->y += cy;
                d->y *= inv;
                *py *= inv;
                d->x += ox;
                d->y += oy;
            }
        }
    } else {
        V12* src = (V12*)self->x8C;
        V12* dst = (V12*)self->x90;
        s32 vi = 0;
        for (s32 j = 0; j < self->x88; j++) {
            for (s32 i = 0; i < 4; i++) {
                V12* s = &src[vi];
                f32* py = &s->y;
                V12* d = &dst[vi];
                *py /= inv;
                cq_c280((f32*)d, (f32*)self, (f32*)s);
                vi++;
                d->x -= cx;
                d->y -= cy;
                d->x *= sx;
                d->y *= sy;
                d->x += cx;
                d->y += cy;
                d->y *= inv;
                *py *= inv;
                d->x += ox;
                d->y += oy;
            }
        }
    }
}
