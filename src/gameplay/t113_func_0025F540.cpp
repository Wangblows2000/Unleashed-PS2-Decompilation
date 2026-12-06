#include "common.h"
extern void* D_00872F58;
extern "C" u8 D_00819360[];
extern "C" void* func_00552A30(void*, u32, s32);
struct CC_hkaDefaultAnimationControl {
    virtual ~CC_hkaDefaultAnimationControl();
    u16 size;
    s16 ref;
    u8 pad8[0x30 - 8];
    s32 x30;
    u8 pad34[0x50 - 0x34];
    f32 f50, f54, f58, f5C;
    f32 f60, f64, f68, f6C;
    f32 f70, f74;
    s32 x78;
    u8 pad7C[0x90 - 0x7C];
    CC_hkaDefaultAnimationControl(void* a, s32 b, s32 c);
    void* operator new(unsigned int n) { void* p = func_00552A30(D_00872F58, n, 0x3B); *(u16*)((char*)p + 4) = n; return p; }
    void release() { if (size) { if (--ref == 0) delete this; } }
    s8 idle() { return x78 == 0 && f74 != 0.0f; }
    void flip() { f32 v; if (idle()) v = 1.0f - f74; else v = 0.0f; f74 = v; }
};
typedef CC_hkaDefaultAnimationControl X;
struct R { u8 pad[8]; void** p8; u8 padC[4]; void** p10; };
struct D { u8 pad[0x14]; s32 x14; s32 x18; };
struct S { u8 pad[0x2C]; void* p2C; u8 pad30[8]; void** p38; void** p3C; X** p40; };
extern "C" void* func_00553B80(void* a);
extern "C" R* func_0025F750(S* self, s32 a, s32 b, s32 c, void* d);
extern "C" void func_005450D0(void* a, X* x);
struct Z {};
static inline R* get(S* self, s32 a, s32 b, s32 c, Z) { return func_0025F750(self, a, b, c, func_00553B80(D_00819360)); }
extern "C" void func_0025F540(S* self, s32 idx, D* d, s32 c) {
    s32 b = d->x18;
    s32 a = d->x14;
    R* r = get(self, a, b, c, Z());
    self->p38[idx] = *r->p8;
    self->p3C[idx] = *r->p10;
    self->p40[idx] = new X(self->p3C[idx], 1, -1);
    func_005450D0(self->p2C, self->p40[idx]);
    self->p40[idx]->release();
    self->p40[idx]->x30 = 0;
    X* e = self->p40[idx];
    e->f50 = 0.0f;
    e->f54 = 0.33f;
    e->f58 = 0.66f;
    e->f5C = 1.0f;
    e = self->p40[idx];
    e->f60 = 1.0f;
    e->f64 = 0.66f;
    e->f68 = 0.33f;
    e->f6C = 0.0f;
    e = self->p40[idx];
    e->flip();
    e->f70 = 3.40282e+38f;
    e->x78 = 2;
}
