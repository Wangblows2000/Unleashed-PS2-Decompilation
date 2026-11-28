/*
 * func_0019EB00 -- SLUS_218.46, 0x0019EB00, 96 bytes. Names are placeholders.
 * s0 = func_00168CE0(); if func_001856C0(s0, 0x14) != 0: func_001856E0(s0, 0x14) and 0x15, then virtual slot 48 on s0.
 * TENTATIVE: class layout (vtable slot 48 = offset 0xC8); callee meanings.
 */
#include "common.h"
class X {
public:
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void f11();
    virtual void f12();
    virtual void f13();
    virtual void f14();
    virtual void f15();
    virtual void f16();
    virtual void f17();
    virtual void f18();
    virtual void f19();
    virtual void f20();
    virtual void f21();
    virtual void f22();
    virtual void f23();
    virtual void f24();
    virtual void f25();
    virtual void f26();
    virtual void f27();
    virtual void f28();
    virtual void f29();
    virtual void f30();
    virtual void f31();
    virtual void f32();
    virtual void f33();
    virtual void f34();
    virtual void f35();
    virtual void f36();
    virtual void f37();
    virtual void f38();
    virtual void f39();
    virtual void f40();
    virtual void f41();
    virtual void f42();
    virtual void f43();
    virtual void f44();
    virtual void f45();
    virtual void f46();
    virtual void f47();
    virtual void f48();
};
extern "C" X* func_00168CE0(void);
extern "C" s32 func_001856C0(void* a, s32 b);
extern "C" void func_001856E0(void* a, s32 b);
extern "C" void func_0019EB00(void) {
    X* s0 = func_00168CE0();
    if (func_001856C0(s0, 0x14) != 0) {
        func_001856E0(s0, 0x14);
        func_001856E0(s0, 0x15);
        s0->f48();
    }
}
