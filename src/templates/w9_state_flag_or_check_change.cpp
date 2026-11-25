// Family template: enemy state update (TENTATIVE): owner = func_@A0@(state); owner->unkDA4 = 0; if func_@A1@() then
// owner->unkDA4 = 1; else if func_@A2@(owner, owner->unk9EC) then { func_@A3@(owner, @N0@, 0, -1);
// func_@A4@(owner, &D_@A5@) }. Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" {
extern u8 D_@A5@[];
u8* func_@A0@(void* state);
s32 func_@A1@();
s32 func_@A2@(void* owner, f32 t);
void func_@A3@(void* owner, s32 id, s32 a, s32 b);
void func_@A4@(void* owner, void* desc);
}
extern "C" void func_@SELF@(void* state) {
    u8* owner = func_@A0@(state);
    *(u32*)(owner + 0xDA4) = 0;
    if (!func_@A1@()) {
        if (func_@A2@(owner, *(f32*)(owner + 0x9EC))) {
            func_@A3@(owner, @N0@, 0, -1);
            func_@A4@(owner, D_@A5@);
        }
    } else {
        *(u32*)(owner + 0xDA4) = 1;
    }
}
