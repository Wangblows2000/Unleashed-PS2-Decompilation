/*
 * func_001377A0 -- SLUS_218.46, 0x001377A0, 76 bytes. Names are placeholders.
 * Linear search i in [0, self->0x58): entry = *(self+0x54) + i*20; returns the first i with
 * entry->0x8 == key->0x4. Returns -1 when not found.
 * TENTATIVE: parameter types and names; entry size 20; field meanings.
 */
#include "common.h"
struct H5Tab1377A0 {
    u8 pad0[0x54];
    u8* f54;
    s32 f58;
};
struct H5Key1377A0 {
    u8 pad0[4];
    s32 f4;
};
extern "C" s32 func_001377A0(H5Tab1377A0* self, H5Key1377A0* key) {
    s32 i = 0;
    while (i < self->f58) {
        u8* e = self->f54 + i * 20;
        if (*(s32*)(e + 8) == key->f4) {
            return i;
        }
        i++;
    }
    return -1;
}
