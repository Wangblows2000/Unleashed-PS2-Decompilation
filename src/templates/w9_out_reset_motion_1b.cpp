// Family template (TENTATIVE): o->unkA38 = 0; func_@A0@(o, @N0@, 0); o->unkCC0 = 0; o->unkCC8 = 0; out->unk4 = 0;
// func_@A1@(o, 0); func_@A2@(o, 1); func_@A3@(o, 0); bytes o->unkA19 = o->unkA1E = 0. Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* o, s32 id, s32 a);
extern "C" void func_@A1@(void* o, s32 a);
extern "C" void func_@A2@(void* o, s32 a);
extern "C" void func_@A3@(void* o, s32 a);
extern "C" void func_@SELF@(u8* out, u8* o) {
    *(u32*)(o + 0xA38) = 0;
    func_@A0@(o, @N0@, 0);
    *(u32*)(o + 0xCC0) = 0;
    *(u32*)(o + 0xCC8) = 0;
    *(u32*)(out + 4) = 0;
    func_@A1@(o, 0);
    func_@A2@(o, 1);
    func_@A3@(o, 0);
    o[0xA19] = 0;
    o[0xA1E] = 0;
}
