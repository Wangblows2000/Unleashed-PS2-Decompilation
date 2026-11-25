// Family template (TENTATIVE): t = func_@A3@(func_@A2@(func_@A2@(func_@A1@(1, @N0@), @N1@), 0)) is a local object
// with an out-of-line destructor CD_@A5@ (copy constructor declared so MW accepts the by-value return); func_@A4@(D_@A0@, t.unk14); t is destroyed. Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
struct CD_@A5@ {
    u8 unk0[0x14];
    u32 unk14;
    u8 unk18[0x18];
    CD_@A5@(const CD_@A5@& o);
    ~CD_@A5@();
};
extern "C" {
extern void* D_@A0@;
void* func_@A1@(s32 a, s32 b);
void* func_@A2@(void* n, s32 i);
CD_@A5@ func_@A3@(void* n);
void func_@A4@(void* mgr, u32 v);
}
extern "C" void func_@SELF@() {
    CD_@A5@ t = func_@A3@(func_@A2@(func_@A2@(func_@A1@(1, @N0@), @N1@), 0));
    func_@A4@(D_@A0@, t.unk14);
}
