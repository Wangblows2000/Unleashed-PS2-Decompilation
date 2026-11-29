#include "common.h"
struct E { f32 a; f32 b; s32 w[8]; };
struct B { s32 w0; s16 h4; s16 h6; };
struct S {
    char pad0[0x58];
    void* w58;
    char pad5c[0xC4 - 0x5C];
    E out;
    char padec[0x2DC - 0xEC];
    char m2DC[0x330 - 0x2DC];
    s32 w330;
    char pad334[4];
    E def;
    E* arr;
    char pad364[0x84C - 0x364];
    char m84C[4];
};
extern s32 D_00872DA4;
extern "C" {
f32 func_00363390(void*, s32);
f32 func_00111D50(f32, f32, f32);
void func_0027CEE0(void*, void*, E*);
}
extern "C" void func_00111A50(S* self, B* bl) {
    f32 t = func_00363390(self->m84C, bl->w0);
    if (self->w330) {
        E* e0 = (bl->h4 >= 0) ? &self->arr[bl->h4] : &self->def;
        E* e1 = (bl->h6 >= 0) ? &self->arr[bl->h6] : &self->def;
        self->out.a = func_00111D50(e0->a, e1->a, t);
        self->out.b = func_00111D50(e0->b, e1->b, t);
    self->out.w[0] = (s32)func_00111D50((f32)e0->w[0], (f32)e1->w[0], t);
    self->out.w[1] = (s32)func_00111D50((f32)e0->w[1], (f32)e1->w[1], t);
    self->out.w[2] = (s32)func_00111D50((f32)e0->w[2], (f32)e1->w[2], t);
    self->out.w[3] = (s32)func_00111D50((f32)e0->w[3], (f32)e1->w[3], t);
    self->out.w[4] = (s32)func_00111D50((f32)e0->w[4], (f32)e1->w[4], t);
    self->out.w[5] = (s32)func_00111D50((f32)e0->w[5], (f32)e1->w[5], t);
    self->out.w[6] = (s32)func_00111D50((f32)e0->w[6], (f32)e1->w[6], t);
    self->out.w[7] = (s32)func_00111D50((f32)e0->w[7], (f32)e1->w[7], t);
        if (self->w58) func_0027CEE0(self->w58, self->m2DC, &self->out);
        D_00872DA4 = 1;
    }
}
