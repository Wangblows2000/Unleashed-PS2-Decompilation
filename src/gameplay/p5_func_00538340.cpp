#include "common.h"
struct S {
    char pad[0x10];
    char* base;
    s32 count;
    u32* cur;
};
extern "C" void func_00538340(S* s, u32* p) {
    if ((u32)p & 0xF) {
        while ((u32)p & 0xF) {
            *p++ = 0;
        }
    }
    s->count = ((char*)p - s->base) / 16;
    s->cur = p;
}
