#include "common.h"
struct P { u32 a; u32 b; };
struct T { u8 p0[0x12A0]; P unk12A0[10]; };
extern "C" void func_00986150(T* s, u32 i, u32 a, u32 b) {
    if (i < 10) {
        s->unk12A0[i].a = a;
        s->unk12A0[i].b = b;
    }
}
