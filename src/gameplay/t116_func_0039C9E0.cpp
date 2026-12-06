#include "common.h"
struct Fr { s16 h0, h2, h4, h6; };
struct Ob4 { char pad[0x28]; int n; };
struct S9C {
    char pad0[4]; Ob4* p4; char pad8[0x18]; char o20[0xF0 - 0x20];
    int xF0; int xF4; char padF8[0x104 - 0xF8];
    u32 x104; int x108; int x10C; f32 x110; f32 x114; int x118; int x11C; u32 x120; u32 x124; int x128; int x12C; f32 x130; int x134;
    char pad138[8]; char o140[1];
};
extern "C" int func_00441000(void*, u32);
extern "C" Fr* func_0039CD70(S9C*, int);
extern "C" int func_00440F50(void*, int, f32, Ob4*);
extern "C" void CNNExtractMotion_vfunc04(void*);
extern "C" void func_0067EB10(int, int, int);
extern "C" void func_0039C9E0(S9C* self, u32 idx, int a2, int a3, f32 f) {
    s32 ok = idx < self->x104;
    if (ok) {
        int s = (self->x124 & 0x80000000) != 0;
        if (self->x108 != 0 && !s && f < 1.0f) {
            self->x12C = 1;
            self->x10C = self->x108;
            self->x11C = self->x118;
            self->x114 = self->x110;
            self->x108 = func_00441000(self->o140, idx);
            if (a3) {
                self->x110 = func_0039CD70(self, self->x108)->h6 - 1;
            } else {
                self->x110 = func_0039CD70(self, self->x108)->h4;
            }
            self->x130 = f;
            self->x134 = 0;
            self->x118 = func_00440F50(self->o140, self->x108, self->x110, self->p4);
        } else {
            self->x12C = 0;
            self->x10C = 0;
            self->x11C = 0;
            self->x114 = 0.0f;
            self->x108 = func_00441000(self->o140, idx);
            if (a3) {
                self->x110 = func_0039CD70(self, self->x108)->h6 - 1;
            } else {
                self->x110 = func_0039CD70(self, self->x108)->h4;
            }
            self->x130 = 0.0f;
            self->x134 = 0;
            self->x118 = func_00440F50(self->o140, self->x108, self->x110, self->p4);
        }
        if (s != 1) self->x124 = 0;
        if (a3) self->x124 |= 2;
        if (a2) self->x124 |= 1;
        CNNExtractMotion_vfunc04(self->o20);
        self->x120 = idx;
        self->x128 = 0;
        func_0067EB10(self->xF4, self->xF0, self->p4->n * 48);
    }
}
