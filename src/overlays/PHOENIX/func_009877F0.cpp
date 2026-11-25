#include "common.h"
struct T { u8 p0[0xA18]; void* unkA18[4]; };
extern "C" void func_003221C0(void* p, s32 a);
extern "C" void func_009877F0(T* s) {
    for (u32 i = 0; i < 4; i++) {
        void** p = &s->unkA18[i];
        if (*p) {
            func_003221C0(*p, 1);
            *p = 0;
        }
    }
}
