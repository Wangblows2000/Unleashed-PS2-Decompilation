#include "common.h"
struct R { char pad[4]; s16 a; s16 b; };
struct Node { char pad[0x28]; void* f28; };
struct Self {
    char pad0[4]; Node* f4;
    char pad8[0x18]; char f20[0xF0 - 0x20];
    void* fF0; void* fF4; void* fF8;
    char padFC[0x108 - 0xFC]; void* f108; char pad10C[4]; f32 f110; char pad114[4]; void* f118;
    char pad11C[0x124 - 0x11C]; u32 f124; s32 f128; s32 f12C; f32 f130; f32 f134;
};
extern "C" {
R* func_0039CD70(Self*, void*);
s32 func_0039CC60(Self*);
void CNNExtractMotion_vfunc03(void*, s32);
void func_0039BAD0(void*, Node*, void*, f32);
void CNNExtractMotion_vfunc01(f32, void*, void*);
void func_0051DA10(f32, void*, void*, void*, void*);
void CNNExtractMotion_vfunc02(void*, void*, void*, f32, f32);
}
extern "C" void func_0039BE70(f32 dt, Self* self) {
    if (self->f4 == 0) return;
    if (self->f108 == 0) return;
    if (self->f12C) {
        self->f134 = self->f134 + self->f130;
        if (self->f134 >= 1.0f) {
            self->f134 = 1.0f;
            self->f12C = 0;
        }
        func_0039BAD0(self->fF8, self->f4, self->f118, self->f110);
        func_0051DA10(self->f134, self->fF0, self->fF4, self->fF8, self->f4->f28);
        CNNExtractMotion_vfunc02(self->f20, self->fF8, self->fF4, dt, self->f134);
    } else {
        f32 lo = (f32)func_0039CD70(self, self->f108)->a;
        f32 hi = (f32)(func_0039CD70(self, self->f108)->b - 1);
        if (!func_0039CC60(self)) {
            if (self->f124 & 2) {
                f32 v = self->f110 - dt;
                self->f110 = v;
                if (v < lo) {
                    if (self->f124 & 1) {
                        self->f110 = hi;
                        self->f128++;
                        CNNExtractMotion_vfunc03(self->f20, 0);
                    } else {
                        self->f110 = lo;
                        self->f128 = 1;
                        self->f124 = 8;
                    }
                }
            } else {
                f32 v = self->f110 + dt;
                self->f110 = v;
                if (v > hi) {
                    if (self->f124 & 1) {
                        self->f110 = lo;
                        self->f128++;
                        CNNExtractMotion_vfunc03(self->f20, 0);
                    } else {
                        self->f110 = hi;
                        self->f128 = 1;
                        self->f124 = 8;
                    }
                }
            }
        }
        func_0039BAD0(self->fF0, self->f4, self->f118, self->f110);
        CNNExtractMotion_vfunc01(dt, self->f20, self->fF0);
    }
}
