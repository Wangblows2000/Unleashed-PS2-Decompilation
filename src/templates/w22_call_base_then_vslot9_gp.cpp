// Family template: func_@A0@(this); p = this->unkN0; if (p) p->vslot9(D_@A1@) ($gp word argument). Virtual call through $t9.
// SYMBOL: func_@SELF@
#include "common.h"
struct W22V_@SELF@ {
    virtual void unk_v0(); virtual void unk_v1(); virtual void unk_v2(); virtual void unk_v3();
    virtual void unk_v4(); virtual void unk_v5(); virtual void unk_v6(); virtual void unk_v7();
    virtual void unk_v8();
    virtual void unk_v9(u32 a);
};
extern "C" u32 D_@A1@;
extern "C" void func_@A0@(void* self);
struct W22S_@SELF@ { u8 unk0[@N0@]; W22V_@SELF@* unkN; };
extern "C" void func_@SELF@(W22S_@SELF@* self) {
    func_@A0@(self);
    if (self->unkN) self->unkN->unk_v9(D_@A1@);
}
