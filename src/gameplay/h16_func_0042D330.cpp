#include "common.h"
struct H16D330 { void* p; u8 pad4[2]; u8 b6; u8 pad7; s32 w8; };
extern "C" void func_0042D330(H16D330* s) {
    u8* a = (u8*)s->p;
    if (a != 0) {
        *(u16*)(a + 4) = (u16)(*(u16*)(a + 4) | 1);
        s->p = 0;
    }
    s->b6 = 0;
    s->w8 = 0;
}
