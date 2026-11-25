// Family template: non-virtual destructor of CD_@SELF@ whose member at +0x0 has an inline destructor that
// calls func_@A0@(member, member->unk4) when unk4 is non-null (tree-style erase of a root node; the callee's
// real name and class are unknown, so it is modelled as an extern "C" function taking the member pointer).
// Deleting path calls operator delete (__dl__FPv). Class names are placeholders.
// SYMBOL: __dt__11CD_@SELF@Fv
#include "common.h"
extern "C" void func_@A0@(void* self, void* node);
struct UnkErase4_@SELF@ {
    s32 unk0;
    void* unk4;
    ~UnkErase4_@SELF@() {
        if (unk4 != 0) {
            func_@A0@(this, unk4);
        }
    }
};
struct CD_@SELF@ {
    UnkErase4_@SELF@ m0;
    ~CD_@SELF@();
};
CD_@SELF@::~CD_@SELF@() {}
