#include "common.h"
struct T { u8 p0[0xAE0]; void* unkAE0; s32 unkAE4; };
extern "C" void func_00298C50(void* a, s32 b, s32 c);
extern "C" void func_00986430(T* s) {
    if (s->unkAE0) func_00298C50(s->unkAE0, s->unkAE4, 0);
}
