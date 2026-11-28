/*
 * func_0024B9D0 -- SLUS_218.46, 0x0024B9D0, 96 bytes. Names are placeholders.
 * When self+0x340C is nonzero: calls virtual slot 7 of global object D_00872CAC, passes the
 * result to func_000D9510, then func_001FA490 on a local buffer and self+0x80, func_00388EE0
 * on self+0x2810, and func_003ED240 on self+0x340C.
 * TENTATIVE: class of the global object; meanings of the callees.
 */
#include "common.h"
class H0024B9D0 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void* v7();
};
extern "C" H0024B9D0* D_00872CAC;
extern "C" void func_000D9510(void* a);
extern "C" void func_001FA490(u8* a, u8* b);
extern "C" void func_00388EE0(u8* a);
extern "C" void func_003ED240(void* a);
extern "C" void func_0024B9D0(u8* self) {
    if (*(s32*)(self + 0x340C) != 0) {
        void* r = D_00872CAC->v7();
        func_000D9510(r);
        u8 buf[0x40];
        func_001FA490(buf, self + 0x80);
        func_00388EE0(self + 0x2810);
        func_003ED240(*(void**)(self + 0x340C));
    }
}
