#include "common.h"
extern "C" void func_0028D3E0(char* base, char* h) {
    s32 i;
    s32 n = *(s32*)(h + 8);
    u32* p = (u32*)(h + 0x10);
    for (i = 0; i < n; i++) {
        u32 v = *p++;
        s32* q = (s32*)(base + (v & ~3));
        *q = *q + (s32)base;
    }
}
