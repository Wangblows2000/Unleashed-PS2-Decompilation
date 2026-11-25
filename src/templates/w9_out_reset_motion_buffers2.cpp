// Family template (TENTATIVE, variant of w9_out_reset_motion_buffers with func_@A4@(o, 1)): func_@A0@(o, @N0@, 0);
// func_@A1@(o, 0); func_@A2@(o, 0); func_@A4@(o, 1); byte o->unkA1E = 1;
// func_@A3@(o + 0x1070); out->unk4 = 0. Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* o, s32 id, s32 a);
extern "C" void func_@A1@(void* o, s32 a);
extern "C" void func_@A2@(void* o, s32 a);
extern "C" void func_@A3@(void* p);
extern "C" void func_@A4@(void* o, s32 a);
extern "C" void func_@SELF@(u8* out, u8* o) {
    func_@A0@(o, @N0@, 0);
    func_@A1@(o, 0);
    func_@A2@(o, 0);
    func_@A4@(o, 1);
    o[0xA1E] = 1;
    func_@A3@(o + 0x1070);
    *(u32*)(out + 4) = 0;
}
