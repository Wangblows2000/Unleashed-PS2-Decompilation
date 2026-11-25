#include "common.h"
struct P8 { s32 a; s32 b; P8() { b = 0; a = 0; } };
struct T { u8 p0[0xA28]; void* unkA28; s32 unkA2C; };
extern "C" s32 func_00298870(void* a, s32 b);
extern "C" void func_00298E00(void* a, s32 b, P8 c);
extern "C" void func_00298C50(void* a, s32 b, s32 c);
extern "C" void func_00988E50(T* s) {
    P8 p;
    s->unkA2C = func_00298870(s->unkA28, 5);
    func_00298E00(s->unkA28, s->unkA2C, p);
    func_00298C50(s->unkA28, s->unkA2C, 1);
}
