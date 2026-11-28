// Family template: u8 buf[4] = {a,b,c,d}; this->slot7(buf) with vptr at +@N0@ (vtable offset 0x24). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
struct W19Vj_@SELF@ {
    u8 pad[@N0@];
    virtual void unk_v0();
    virtual void unk_v1();
    virtual void unk_v2();
    virtual void unk_v3();
    virtual void unk_v4();
    virtual void unk_v5();
    virtual void unk_v6();
    virtual void unk_v7(u8* p);
};
extern "C" void func_@SELF@(W19Vj_@SELF@* self, u8 a, u8 b, u8 c, u8 d) {
    u8 buf[4];
    buf[0] = a;
    buf[1] = b;
    buf[2] = c;
    buf[3] = d;
    self->unk_v7(buf);
}
