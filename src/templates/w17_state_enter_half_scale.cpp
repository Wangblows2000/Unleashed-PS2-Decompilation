// Family template: state helper (state, owner): func_@A0@(owner,@N0@,1); func_@A1@(owner,2.0f); owner+@N1@=0;
// owner f32 +@N2@ = 0.5f*owner f32 +@N4@; owner f32 +@N3@ = 0.5f*owner f32 +@N5@; state+4=0; owner u8 +@N6@=0;
// func_@A2@(owner,0); func_@A3@(owner,0x21CAE). TENTATIVE roles. 148 bytes.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" {
void func_@A0@(void* o, s32 a, s32 b);
void func_@A1@(void* o, f32 f);
void func_@A2@(void* o, s32 a);
void func_@A3@(void* o, s32 a);
}
extern "C" void func_@SELF@(u32* self, u8* o) {
    func_@A0@(o, @N0@, 1);
    func_@A1@(o, 2.0f);
    *(u32*)(o + @N1@) = 0;
    *(f32*)(o + @N2@) = 0.5f * *(f32*)(o + @N4@);
    *(f32*)(o + @N3@) = 0.5f * *(f32*)(o + @N5@);
    self[1] = 0;
    o[@N6@] = 0;
    func_@A2@(o, 0);
    func_@A3@(o, 0x21CAE);
}
