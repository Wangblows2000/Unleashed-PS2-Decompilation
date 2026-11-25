// Family template: initialises a 16-byte container header: two zero words, a byte copied from *arg (e.g. an
// empty comparator/allocator object) at +8, and a pointer to its own +4 word at +0xC; returns the object.
// Shape consistent with an inlined std::map/set-style header constructor; real type and names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W3_TREE_HEADER_INIT
#define DEF_W3_TREE_HEADER_INIT
struct UnkTreeHdr16 {
    u32 unk0;
    u32 unk4;
    u8 unk8;
    u32* unkC;
};
#endif
extern "C" UnkTreeHdr16* func_@SELF@(UnkTreeHdr16* self, const u8* c) {
    self->unk0 = 0;
    self->unk4 = 0;
    self->unk8 = *c;
    self->unkC = &self->unk4;
    return self;
}
