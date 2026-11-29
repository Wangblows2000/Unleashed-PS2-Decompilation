#include "common.h"
struct V20 { f32 x, y; char pad[0xC]; };
struct V12 { f32 x, y, z; };
struct Prm { s32 x0; char pad[0x3C]; f32 x40; };
struct Spr {
    char pad0[8]; f32 x8; char padC[8]; f32 x14; char pad18[0x70];
    s32 x88; void* x8C; void* x90; s32 x94;
};
extern "C" f32 func_0028F7B0();
extern "C" void func_0028F6D0(f32*, f32*);
extern "C" void func_0028BCD0(f32*, f32*, Prm*, void*);
extern "C" void func_0028C280(void*, Spr*, void*);
extern "C" void func_0028AA10(Spr* self, Prm* p, void* q) {
    f32 k = 1.3333f;
    if (p->x0 > 0) k = p->x40;
    f32 inv = k / func_0028F7B0();
    f32 ox, oy;
    func_0028F6D0(&ox, &oy);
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
                func_0028C280(d, self, s);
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
                func_0028C280(d, self, s);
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
