// SYMBOL: func_@SELF@
#include "common.h"
// Two calls on self, build a 16-byte stack temp from self+0xC0, pass it to a call, store a vtable-like pointer in it, then call virtual slot with (2, 0x7D0).
struct W20Base { u8 unk0[0x1C]; };
struct W20Own_@SELF@ : W20Base {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19(u32 a, u32 b);
};
extern "C" void func_@A0@(void*);
extern "C" void func_@A1@(void*);
extern "C" void func_@A2@(void*, void*);
extern "C" void func_@A3@(void*, void*);
extern u8 D_@A4@[];
extern "C" void func_@SELF@(W20Own_@SELF@* self) {
    u8 L[16];
    func_@A0@(self);
    func_@A1@(self);
    func_@A2@(L, (u8*)self + 0xC0);
    func_@A3@(self, L);
    *(u32*)(L + 12) = (u32)D_@A4@;
    self->v19(2, 0x7D0);
}
