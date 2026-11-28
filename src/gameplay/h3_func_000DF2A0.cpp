/*
 * func_000DF2A0 -- SLUS_218.46, 0x000DF2A0, 60 bytes. Names are placeholders.
 * Initialises a 0x1C-byte object: word 0 = 1, word +8 = 0, words +0xC..+0x14 = 255.0f, float +4 = 10000.0f,
 * float +0x18 = D_00870114. Returns the object.
 * TENTATIVE: parameter and return type; field meanings; global constant meaning.
 */
#include "common.h"
extern f32 D_00870114;
extern "C" void* func_000DF2A0(void* self) {
    *(s32*)((u8*)self + 0x0) = 1;
    *(s32*)((u8*)self + 0x8) = 0;
    *(f32*)((u8*)self + 0xC) = 255.0f;
    *(f32*)((u8*)self + 0x10) = 255.0f;
    *(f32*)((u8*)self + 0x14) = 255.0f;
    *(f32*)((u8*)self + 0x4) = 10000.0f;
    *(f32*)((u8*)self + 0x18) = D_00870114;
    return self;
}
