/*
 * func_0024C260 -- SLUS_218.46, 0x0024C260, 68 bytes. Names are placeholders.
 * TENTATIVE: parameter and callee types; see body.
 */
#include "common.h"
extern "C" void func_0024C260(u8* a0, s32 a1) {
    u8* a2 = *(u8**)(a0 + 0x560);
    s32 off = a1 * 4;
    s32 v = *(s32*)((u8*)(off + (s32)a2) + 0x50);
    *(s32*)(a0 + 0x42C) = 0;
    *(s32*)(a0 + 0x428) = v;
    if ((*(u16*)(a0 + 0x438) & 1) != 0) {
        *(s32*)(a0 + 0x42C) = v;
    }
    *(s32*)(a0 + 0x1EFC) = 0;
    *(s32*)(a0 + 0x1E6C) = 0;
    *(s32*)(a0 + 0x1F00) = 0;
    *(s32*)(a0 + 0x1E70) = 0;
    *(u8*)(a0 + 0x39B) = (u8)a1;
}
