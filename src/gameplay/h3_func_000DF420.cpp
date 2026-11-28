/*
 * func_000DF420 -- SLUS_218.46, 0x000DF420, 56 bytes. Names are placeholders.
 * Clears word at self+0xA00, then for 32 entries (stride 0x50) clears word and byte +4; clears byte at self+0xA04.
 * Returns self.
 * TENTATIVE: parameter and return type; entry layout.
 */
#include "common.h"
extern "C" void* func_000DF420(void* self) {
    *(u32*)((u8*)self + 0xA00) = 0;
    for (s32 i = 0; i < 0x20; i++) {
        u8* e = (u8*)self + i * 0x50;
        *(u32*)e = 0;
        *(u8*)(e + 4) = 0;
    }
    *(u8*)((u8*)self + 0xA04) = 0;
    return self;
}
