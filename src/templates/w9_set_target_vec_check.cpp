// Family template (TENTATIVE): this->unk0 = p; if p: func_@A0@(this + 0x10, v) (vector assign, result with vptr
// C_@A1@ discarded); return 1 when p is set or this->unk4 != 1, else 0. Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
struct C_@A1@ {
    f32 x;
    f32 y;
    f32 z;
    virtual ~C_@A1@() {}
};
struct W9Target {
    C_@A1@* unk0;
    s32 unk4;
    u8 unk8[8];
    u8 unk10[0x10];
};
extern "C" C_@A1@ func_@A0@(void* dst, const C_@A1@& v);
extern "C" s32 func_@SELF@(W9Target* self, C_@A1@* p, const C_@A1@& v) {
    self->unk0 = p;
    if (p) {
        func_@A0@(self->unk10, v);
    }
    if (!p && self->unk4 == 1) {
        return 0;
    }
    return 1;
}
