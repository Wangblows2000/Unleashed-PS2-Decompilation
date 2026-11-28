#include "common.h"
extern "C" void* func_002AFD00(void* a, void* b);
extern "C" void func_002AFCB0(void* a0, void* a1, s32 flag) {
    u8* v = (u8*)func_002AFD00(a0, a1);
    if (v == 0) {
        return;
    }
    u8* p = *(u8**)(v + 4);
    if (flag != 0) {
        *(u8*)(p + 0x21) = (u8)(*(u8*)(p + 0x21) | 4);
    } else {
        *(u8*)(p + 0x21) = (u8)(*(u8*)(p + 0x21) & 0xFB);
    }
}
