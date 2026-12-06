/*
 * NeParticle_TextureMan_vfunc01 -- SLUS_218.46, 0x00100930, 84 bytes. Names are placeholders.
 * Allocates 0x1C bytes via func_000D6BD0, stores the address of D_0084AE00 at +0x18, zeroes words
 * 0, 4, 8 and +0xC, and returns the allocation (0 when allocation fails).
 * TENTATIVE: meaning of D_0084AE00 (vtable-like address); allocation size.
 */
#include "common.h"
extern "C" void* func_000D6BD0(s32 size);
extern "C" u8 D_0084AE00[];
extern "C" void* NeParticle_TextureMan_vfunc01(void) {
    u8* p = (u8*)func_000D6BD0(0x1C);
    if (p != 0) {
        *(u8**)(p + 0x18) = D_0084AE00;
        for (u32 i = 0; i < 3; i++) {
            ((u32*)p)[i] = 0;
        }
        *(u32*)(p + 0xC) = 0;
    }
    return p;
}
/* NeParticle_TextureMan_vfunc01 was func_00100930 (address 0x00100930); evidence: analysis/naming/names.csv */
