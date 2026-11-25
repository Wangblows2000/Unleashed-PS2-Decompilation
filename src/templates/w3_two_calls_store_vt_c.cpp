// Family template: func_@A0@(a, b); this->unkC = D_@A1@ (a vtable-like address); func_@A0@(this, a).
// Shape consistent with an inlined constructor that initialises a member/base through the same out-of-line
// helper twice. Real types and names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* a, void* b);
extern "C" u8 D_@A1@[];
#ifndef DEF_W3_UNKOBJC
#define DEF_W3_UNKOBJC
struct UnkObjC { u8 unk0[0xC]; void* unkC; };
#endif
extern "C" void func_@SELF@(UnkObjC* self, void* a, void* b) {
    func_@A0@(a, b);
    self->unkC = D_@A1@;
    func_@A0@(self, a);
}
