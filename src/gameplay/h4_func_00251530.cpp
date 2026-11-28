/*
 * func_00251530 -- SLUS_218.46, 0x00251530, 52 bytes. Names are placeholders.
 * TENTATIVE: parameter and callee types; see body.
 */
#include "common.h"
extern "C" void func_00251530(u8* a0) {
    if (*(u8*)(a0 + 0x602) == 0) {
        *(s32*)(a0 + 0x608) = 0;
    }
    u8 v = *(u8*)(a0 + 0x38A);
    *(u8*)(a0 + 0x600) = v;
    *(u8*)(a0 + 0x601) = 0;
    *(u8*)(a0 + 0x602) = 0;
    *(u8*)(a0 + 0x603) = 0;
    *(u8*)(a0 + 0x604) = 0;
    *(u8*)(a0 + 0x605) = 0;
    *(u8*)(a0 + 0x38A) = 0;
}
