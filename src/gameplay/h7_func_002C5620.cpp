#include "common.h"
extern "C" void func_002C5620(u8* self) {
    if (*(u16*)(self + 8) & 0x10) {
        u16 v = *(u16*)(self + 8) & 0xFFEF;
        *(u16*)(self + 8) = v;
        *(u16*)(self + 8) = *(u16*)(self + 8) | 1;
    }
    u16 a = *(u16*)(self + 8);
    if (a & 1) {
        *(u16*)(self + 8) = a | 0x20;
    }
}
