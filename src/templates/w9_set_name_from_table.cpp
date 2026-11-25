// Family template (TENTATIVE): func_@A1@(this, func_@A0@(&D_@A2@, this->unk@N0@)) with a 16-byte temporary;
// then func_@A3@(this + @N1@, func_@A4@(func_@A5@(this + 0x530), &D_@A6@)): nested temporaries, two of which are
// string-like objects (vptr C_@A7@ at +0xC, trivially destroyed). Names and meanings UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
struct C_@A7@ {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    virtual ~C_@A7@() {}
};
struct W9Tmp16 {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    u32 unkC;
};
struct W9Tmp40 {
    u32 unk0[16];
};
extern "C" {
extern u8 D_@A2@[];
extern u8 D_@A6@[];
W9Tmp16 func_@A0@(void* tbl, u32 key);
void func_@A1@(void* self, const W9Tmp16& v);
W9Tmp40 func_@A5@(void* src);
C_@A7@ func_@A4@(const W9Tmp40& a, void* b);
C_@A7@ func_@A3@(void* dst, const C_@A7@& s);
}
extern "C" void func_@SELF@(u8* self) {
    func_@A1@(self, func_@A0@(D_@A2@, *(u32*)(self + @N0@)));
    func_@A3@(self + @N1@, func_@A4@(func_@A5@(self + 0x530), D_@A6@));
}
