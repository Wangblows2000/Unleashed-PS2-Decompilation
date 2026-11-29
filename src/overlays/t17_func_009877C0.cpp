#include "common.h"
extern "C" f32 fabsf(f32);
struct T17O9877C0 { u8 pad0[0xAD0]; f32 unkAD0; u8 pad1[0xCF0 - 0xAD4]; f32 unkCF0; };
extern "C" void func_009877C0(T17O9877C0* s) {
    if (s->unkCF0 != 0.0f) {
        if (fabsf(s->unkCF0) <= 0.8f) {
            s->unkCF0 = 0.0f;
        } else {
            s->unkCF0 += (s->unkAD0 > 0.0f) ? -0.8f : 0.8f;
        }
    }
}
