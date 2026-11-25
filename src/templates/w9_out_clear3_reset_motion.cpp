// Family template (TENTATIVE): out->unk4 = out->unkC = out->unk8 = 0; func_@A0@(o + @N0@, D_@A1@) (zero vector
// assign, result with vptr C_@A2@ discarded); func_@A3@(o, @N1@, 0). Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
struct C_@A2@ {
    f32 x;
    f32 y;
    f32 z;
    virtual ~C_@A2@() {}
};
struct W9Out {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    u32 unkC;
};
extern "C" {
extern C_@A2@ D_@A1@;
C_@A2@ func_@A0@(void* dst, const C_@A2@& v);
void func_@A3@(void* o, s32 id, s32 a);
}
extern "C" void func_@SELF@(W9Out* out, u8* o) {
    out->unk4 = 0;
    out->unkC = 0;
    out->unk8 = 0;
    func_@A0@(o + @N0@, D_@A1@);
    func_@A3@(o, @N1@, 0);
}
