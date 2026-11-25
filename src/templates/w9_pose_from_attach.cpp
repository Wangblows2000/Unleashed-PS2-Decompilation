// Family template (TENTATIVE): returns a 0x40-byte matrix (class CC_@A0@, out-of-line constructor from a pointer):
// m = CC_@A0@(o + 0xB70); func_@A2@(o, func_@A1@(m)) (vector temporary, vptr C_@A3@); func_@A5@(o, func_@A4@(m))
// (16-byte temporary); return CC_@A0@(&m). Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
struct C_@A3@ {
    f32 x;
    f32 y;
    f32 z;
    virtual ~C_@A3@() {}
};
struct W9Tmp16 {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    u32 unkC;
};
struct CC_@A0@ {
    u32 unk0[16];
    CC_@A0@(const void* src);
};
extern "C" {
C_@A3@ func_@A1@(const CC_@A0@& m);
void func_@A2@(void* o, const C_@A3@& v);
W9Tmp16 func_@A4@(const CC_@A0@& m);
void func_@A5@(void* o, const W9Tmp16& v);
}
extern "C" CC_@A0@ func_@SELF@(u8* o) {
    CC_@A0@ m(o + 0xB70);
    func_@A2@(o, func_@A1@(m));
    func_@A5@(o, func_@A4@(m));
    return CC_@A0@(&m);
}
