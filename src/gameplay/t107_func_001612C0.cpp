#include "common.h"
struct F { f32 v; f32 w; };
struct Sub { char pad[0x28]; s32 x28; };
struct BP { void* p; operator bool() const { s32 b = p != 0; return b; } };
struct M { char b[4]; };
struct Obj {
    char pad0[4]; Sub* x4;
    char pad8[0xF0 - 8]; s32 xF0, xF4, xF8;
    char padFC[0x140 - 0xFC]; BP x140;
    char pad144[0x164 - 0x144]; M m164; s32 x168; s32 x16C; f32 f170;
    char pad174[0x190 - 0x174]; M m190; char pad194[4]; s32 x198; f32 f19C;
    char pad1A0[0x1BC - 0x1A0]; f32 f1BC; f32 f1C0; u8 b1C4;
};
extern "C" s32 func_00161A50(Obj* o);
extern "C" s32 func_00161A60(Obj* o);
extern "C" void func_001614A0(Obj* o, s32 n, void* p, f32 t, f32 x);
extern "C" void func_00161570(Obj* o, s32 n, void* p, f32 t, f32 x);
extern "C" f32 func_001619E0(Obj* o, void* p, f32 x);
extern "C" void func_0039BAD0(s32 a, Sub* b, s32 c, f32 f);
extern "C" f32 func_001EC500(f32 t);
extern "C" void CNNExtractMotion_vfunc01(void* p, s32 a, f32 f);
extern "C" void CNNExtractMotion_vfunc02(void* p, s32 a, s32 b, f32 f, f32 g);
extern "C" void func_0051DA10(s32 a, s32 b, s32 c, s32 d, f32 f);
extern "C" void func_001612C0(Obj* self, F t, f32 x) {
    if (self->x140 && self->x4 != 0 && self->x168 != 0) {
        if (self->b1C4 != 0) {
            f32 f = self->f1BC - t.v;
            self->f1BC = f;
            if (f <= 0.0f) {
                self->f1BC = 0.0f;
                self->b1C4 = 0;
            }
            f32 r = 1.0f - self->f1BC / self->f1C0;
            f32 g = func_001619E0(self, &self->m164, x);
            if (!func_00161A60(self)) func_00161570(self, 0, &self->m190, t.v, g);
            func_0039BAD0(self->xF4, self->x4, self->x198, self->f19C);
            if (!func_00161A50(self)) func_00161570(self, 1, &self->m164, t.v, g);
            func_0039BAD0(self->xF8, self->x4, self->x16C, self->f170);
            CNNExtractMotion_vfunc02((char*)self + 0x20, self->xF8, self->xF4, func_001EC500(t.v), r);
            func_0051DA10(self->xF0, self->xF4, self->xF8, self->x4->x28, r);
        } else {
            if (!func_00161A50(self)) func_001614A0(self, 1, &self->m164, t.v, x);
            func_0039BAD0(self->xF0, self->x4, self->x16C, self->f170);
            CNNExtractMotion_vfunc01((char*)self + 0x20, self->xF0, func_001EC500(t.v));
        }
    }
}
