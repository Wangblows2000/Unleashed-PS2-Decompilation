#include "common.h"
struct T { u8 p0[0xCE8]; s32 unkCE8; u8 p1[0x15BC - 0xCEC]; s32 unk15BC; };
extern "C" s32 func_0038A810(T* s);
extern "C" void func_00985270(T* s);
extern "C" void func_0099A840(T* s) {
    if (!func_0038A810(s) && !s->unk15BC && s->unkCE8 != 0xFFE) {
        func_00985270(s);
        s->unk15BC = 1;
    }
}
