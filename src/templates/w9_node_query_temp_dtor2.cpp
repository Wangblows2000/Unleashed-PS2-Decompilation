// Family template (TENTATIVE): n = func_@A1@(1, @N0@); if this->unk@N1@ == 0: t = func_@A3@(func_@A2@(func_@A2@(n, 4),
// 0)), func_@A4@(D_@A0@, t.unk14); else t = func_@A3@(func_@A2@(func_@A2@(n, 4), 1)), func_@A5@(D_@A0@, t.unk14).
// t has an out-of-line destructor CD_@A6@ (copy constructor declared so MW accepts the by-value return).
// SYMBOL: func_@SELF@
#include "common.h"
struct CD_@A6@ {
    u8 unk0[0x14];
    u32 unk14;
    u8 unk18[0x18];
    CD_@A6@(const CD_@A6@& o);
    ~CD_@A6@();
};
extern "C" {
extern void* D_@A0@;
void* func_@A1@(s32 a, s32 b);
void* func_@A2@(void* n, s32 i);
CD_@A6@ func_@A3@(void* n);
void func_@A4@(void* mgr, u32 v);
void func_@A5@(void* mgr, u32 v);
}
extern "C" void func_@SELF@(u8* self) {
    void* n = func_@A1@(1, @N0@);
    if (!*(u32*)(self + @N1@)) {
        CD_@A6@ t = func_@A3@(func_@A2@(func_@A2@(n, 4), 0));
        func_@A4@(D_@A0@, t.unk14);
    } else {
        CD_@A6@ t = func_@A3@(func_@A2@(func_@A2@(n, 4), 1));
        func_@A5@(D_@A0@, t.unk14);
    }
}
