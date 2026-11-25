#include "common.h"
struct P8 { s32 a; s32 b; P8() { b = 0; a = 0; } };
struct T { u8 p0[0x1C]; void* unk1C; u8 p1[0x78 - 0x20]; s32 unk78; };
extern "C" s32 func_00298870(void* a, s32 b);
extern "C" void func_00298E00(void* a, s32 b, P8 c);
extern "C" void func_00298C50(void* a, s32 b, s32 c);
extern "C" void func_00994750(T* s) {
    P8 p;
    s->unk78 = func_00298870(s->unk1C, 5);
    func_00298E00(s->unk1C, s->unk78, p);
    func_00298C50(s->unk1C, s->unk78, 1);
}
