// Family template (TENTATIVE): func_@A0@(this, 0); p = func_@A1@(this, 0); p->v3(D_@A2@) (virtual slot 3, vtable
// +0x14, vptr at +0); this->unk@N0@ = 0; ++byte this->unk@N1@. Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
struct W9VSlot3 {
    virtual void unk_v0();
    virtual void unk_v1();
    virtual void unk_v2();
    virtual void unk_v3(u32 v);
};
extern "C" {
extern u32 D_@A2@;
void func_@A0@(void* self, s32 a);
W9VSlot3* func_@A1@(void* self, s32 a);
}
extern "C" void func_@SELF@(u8* self) {
    func_@A0@(self, 0);
    func_@A1@(self, 0)->unk_v3(D_@A2@);
    *(u32*)(self + @N0@) = 0;
    self[@N1@]++;
}
