// Family template: o = func_@A0@() (owner getter); n = (s32)(func_@A1@()->f32 +@N0@); func_@A2@(o, self+0x60,
// func_@A1@()->f32 +@N1@, n); if (!func_@A3@(o, self+0x60, 1.0f, 1)) { o word +@N2@ = 1; func_@A4@(o, D_@A5@[0]); }
// TENTATIVE roles. 156 bytes.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" {
void* func_@A0@();
u8* func_@A1@();
void func_@A2@(void* o, void* p, f32 f, s32 a);
bool func_@A3@(void* o, void* out, f32 thr, s32 flag);
void func_@A4@(void* o, s32 a);
extern s32 D_@A5@[];
}
extern "C" void func_@SELF@(u8* self) {
    u8* o = (u8*)func_@A0@();
    s32 n = (s32)*(f32*)(func_@A1@() + @N0@);
    func_@A2@(o, self + 0x60, *(f32*)(func_@A1@() + @N1@), n);
    if (!func_@A3@(o, self + 0x60, 1.0f, 1)) {
        *(u32*)(o + @N2@) = 1;
        func_@A4@(o, D_@A5@[0]);
    }
}
