#include "common.h"
struct T { u8 p0[0xCF0]; void* unkCF0; s32 unkCF4; };
extern "C" void func_009852B0(T* s, s32 v);
extern "C" void func_00298C50(void* a, s32 b, s32 c);
extern "C" void func_00985270(T* s) {
    if (s->unkCF0) {
        func_009852B0(s, 0xFFE);
        func_00298C50(s->unkCF0, s->unkCF4, 0);
    }
}
