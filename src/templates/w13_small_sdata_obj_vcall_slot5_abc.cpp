// Family template: tail-calls virtual slot 5 (vtable +0x1C) of the small-data object pointer D_@A0@ with (a, b, c).
// Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
struct W13VObj6 {
    virtual void unk_v0();
    virtual void unk_v1();
    virtual void unk_v2();
    virtual void unk_v3();
    virtual void unk_v4();
    virtual void unk_v5(void* a, void* b, void* c);
};
extern W13VObj6* D_@A0@;
extern "C" void func_@SELF@(void* a, void* b, void* c) {
    D_@A0@->unk_v5(a, b, c);
}
