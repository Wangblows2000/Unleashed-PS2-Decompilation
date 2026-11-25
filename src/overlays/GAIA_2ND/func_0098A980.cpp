#include "common.h"
struct T { u8 p0[0x48]; f32 unk48[2]; };
extern "C" void func_0098A980(T* s, const f32* v) {
    for (u32 i = 0; i < 2; i++) s->unk48[i] = v[i];
}
