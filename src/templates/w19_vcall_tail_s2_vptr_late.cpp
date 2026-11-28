// Family template: tail virtual call slot 2 (offset 0x10) on this, vptr placed after @N0@ bytes of members. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
struct W19Vh_@SELF@ {
    u8 pad[@N0@];
    virtual void unk_v0();
    virtual void unk_v1();
    virtual void unk_v2();
};
extern "C" void func_@SELF@(W19Vh_@SELF@* self) {
    self->unk_v2();
}
