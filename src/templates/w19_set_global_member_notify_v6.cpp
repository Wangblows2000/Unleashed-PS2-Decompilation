// Family template: `d = D; d->unkC = v; if (v == d->unk14) d->unk_v6(v);` for a small-data global object pointer
// D_@A0@ (virtual call, slot 6, passing v on). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
struct W19Obj_@SELF@ {
    virtual void unk_v0();
    virtual void unk_v1();
    virtual void unk_v2();
    virtual void unk_v3();
    virtual void unk_v4();
    virtual void unk_v5();
    virtual void unk_v6(s32 v);
    s32 unk4; s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
};
extern W19Obj_@SELF@* D_@A0@;
extern "C" void func_@SELF@(s32 v) {
    W19Obj_@SELF@* d = D_@A0@;
    d->unkC = v;
    if (v == d->unk14) d->unk_v6(v);
}
