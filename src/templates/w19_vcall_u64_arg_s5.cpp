// Family template: u64 local = (u32)c; this->slot5(a, &local) (vtable offset 0x1C). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
struct W19Vc_@SELF@ {
    virtual void unk_v0();
    virtual void unk_v1();
    virtual void unk_v2();
    virtual void unk_v3();
    virtual void unk_v4();
    virtual void unk_v5(s32 a, u64* p);
};
extern "C" void func_@SELF@(W19Vc_@SELF@* self, s32 a, u32 c) {
    u64 v = c;
    self->unk_v5(a, &v);
}
