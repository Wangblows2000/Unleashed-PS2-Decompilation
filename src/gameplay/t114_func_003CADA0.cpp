#include "common.h"
extern "C" void CVectorSq_Destruct(void*, s32);
struct R { char b[8]; ~R() { CVectorSq_Destruct(this, -1); } };
extern "C" {
extern char D_007F2A08[];
extern char D_007F2A18[];
extern f32 D_00871DA0;
extern f32 D_00871DA4;
extern u8 D_00871DA8;
extern f32 D_00871DAC;
R func_00219E90(void*, char*, char*);
f32 func_00317400(const R&);
f32 func_00317410(const R&);
void func_003CB390(void*, f32*);
f32 func_003B4AD0(void*);
void func_003CAD30(void*, void*, s32, f32, f32, f32, f32, f32, f32, f32, f32);
}
struct S { char pad[0x86C]; void* w86C; char pad870[0xC1C - 0x870]; f32 fC1C; char padc20[4]; f32 fC24; };
inline f32 clampy(f32 y) {
    if (y < 224.0f) y = -D_00871DA4;
    return y;
}
extern "C" void func_003CADA0(S* self, void* a) {
    f32 x = func_00317400(func_00219E90(self->w86C, D_007F2A08, D_007F2A18));
    f32 y = clampy(func_00317410(func_00219E90(self->w86C, D_007F2A08, D_007F2A18)) - D_00871DA0);
    f32 lim = D_00871DAC;
    func_003CB390(self, &lim);
    f32 k = (self->fC1C < 0.0f) ? 0.0f : (f32)(u32)self->fC1C;
    f32 s = lim * k;
    if (s < 0.0f) s = 0.0f;
    f32 t = s * func_003B4AD0(self);
    if (t < 0.0f) t = 0.0f;
    f32 u = self->fC24;
    if (D_00871DA8) {
        if (!(u <= 1.0f)) u = 1.0f;
    }
    if (u < 0.0f) u = 0.0f;
    func_003CAD30(self, a, -1, x, y, t, 8.0f, 0.0f, 0.0f, u, 0.25f);
}
