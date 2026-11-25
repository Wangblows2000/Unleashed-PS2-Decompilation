#include "common.h"
struct T { u8 p0[0xA28]; void* unkA28; s32 unkA2C; };
extern "C" void func_00298C50(void* a, s32 b, s32 c);
extern "C" void func_00988EB0(T* s) {
    if (s->unkA28) func_00298C50(s->unkA28, s->unkA2C, 0);
}
