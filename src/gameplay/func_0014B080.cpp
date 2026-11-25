/*
 * func_0014B080 -- SLUS_218.46, 0x0014B080, 172 bytes. Names are placeholders; original source file unknown.
 * Allocates count 20-byte elements with func_0013EAD0, constructs each in place (placement new: null check,
 * fields {0x01000001, 0, 0x01000001, 0, 0}) then stores 0 to +0x10 again outside the null check, and stores
 * count/array/&array[count-1] at self+0x24/+0x20/+0x1C (count re-read from memory).
 * Register-proven: self=$a0, count=$a1. TENTATIVE: element type and names.
 */
#include "common.h"
inline void* operator new(unsigned int, void* p) { return p; }
struct Unk14B080Elem {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    u32 unkC;
    u32 unk10;
    Unk14B080Elem() : unk0(0x1000001), unk4(0), unk8(0x1000001), unkC(0), unk10(0) {}
};
struct Unk14B080 {
    u8 unk0[0x1C];
    Unk14B080Elem* unk1C;
    Unk14B080Elem* unk20;
    s32 unk24;
};
extern "C" void* func_0013EAD0(s32 size);
extern "C" void func_0014B080(Unk14B080* self, s32 count) {
    Unk14B080Elem* elems = (Unk14B080Elem*)func_0013EAD0(count * sizeof(Unk14B080Elem));
    for (s32 i = 0; i < count; i++) {
        Unk14B080Elem* e = new (&elems[i]) Unk14B080Elem;
        e->unk10 = 0;
    }
    self->unk24 = count;
    self->unk20 = elems;
    self->unk1C = &elems[self->unk24 - 1];
}
