// Family template: tail-calls virtual slot 6 (vtable +0x20) of the small-data object pointer D_@A0@ with the
// argument. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
struct W13VObj7 {
    virtual void unk_v0();
    virtual void unk_v1();
    virtual void unk_v2();
    virtual void unk_v3();
    virtual void unk_v4();
    virtual void unk_v5();
    virtual void unk_v6(void* a);
};
extern W13VObj7* D_@A0@;
extern "C" void func_@SELF@(void* a) {
    D_@A0@->unk_v6(a);
}
