// Family template: as w17_state_enter_half_scale, with an element lookup: func_@A0@(owner,@N0@,1); owner+@N1@=0;
// owner f32 +@N2@ = 0.5f*+@N4@; owner f32 +@N3@ = 0.5f*+@N5@; state+4=0; owner u8 +@N6@=1; r = func_@A1@(owner,3);
// if (r) func_@A2@(r,owner,0); func_@A3@(owner,0); func_@A4@(owner,0x21CAE); owner u8 +@N7@=1. TENTATIVE roles. 180 bytes.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" {
void func_@A0@(void* o, s32 a, s32 b);
void* func_@A1@(void* o, s32 a);
void func_@A2@(void* r, void* o, s32 a);
void func_@A3@(void* o, s32 a);
void func_@A4@(void* o, s32 a);
}
extern "C" void func_@SELF@(u32* self, u8* o) {
    func_@A0@(o, @N0@, 1);
    *(u32*)(o + @N1@) = 0;
    *(f32*)(o + @N2@) = 0.5f * *(f32*)(o + @N4@);
    *(f32*)(o + @N3@) = 0.5f * *(f32*)(o + @N5@);
    self[1] = 0;
    o[@N6@] = 1;
    void* r = func_@A1@(o, 3);
    if (r) {
        func_@A2@(r, o, 0);
    }
    func_@A3@(o, 0);
    func_@A4@(o, 0x21CAE);
    o[@N7@] = 1;
}
