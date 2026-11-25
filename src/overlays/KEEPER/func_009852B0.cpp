#include "common.h"
struct T { u8 p0[0xCE8]; u32 unkCE8; u32 unkCEC; };
extern "C" void func_009852B0(T* s, u32 v) {
    s->unkCEC = s->unkCE8;
    s->unkCE8 = v;
}
