// Family template: s = this->ptrN0; if (s) { v = func_@A0@(D_@A1@, 0, 0); func_@A2@(s, 0, v); func_@A3@(this, 0); p = s->ptrN1; if (p) p->vslot9(D_@A4@); } ($gp words D_@A1@, D_@A4@).
// SYMBOL: func_@SELF@
#include "common.h"
struct W22V_@SELF@ {
    virtual void unk_v0();
    virtual void unk_v1();
    virtual void unk_v2();
    virtual void unk_v3();
    virtual void unk_v4();
    virtual void unk_v5();
    virtual void unk_v6();
    virtual void unk_v7();
    virtual void unk_v8();
    virtual void unk_v9(u32 a);
};
struct W22Child_@SELF@ { u8 unk0[@N1@]; W22V_@SELF@* unkN1; };
extern "C" u32 D_@A1@;
extern "C" u32 D_@A4@;
extern "C" u32 func_@A0@(u32 g, s32 a, s32 b);
extern "C" void func_@A2@(void* s, s32 a, u32 v);
extern "C" void func_@A3@(void* self, s32 a);
extern "C" void func_@SELF@(u8* self) {
    W22Child_@SELF@* s = *(W22Child_@SELF@**)(self + @N0@);
    if (s) {
        u32 v = func_@A0@(D_@A1@, 0, 0);
        func_@A2@(s, 0, v);
        func_@A3@(self, 0);
        if (s->unkN1) s->unkN1->unk_v9(D_@A4@);
    }
}
