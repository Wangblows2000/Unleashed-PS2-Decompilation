#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
struct P { char pad[0x10]; };
struct A170 { char pad[0x170]; void* p170; };
extern "C" C_0084A2C0 func_0016DE60(void*);
extern "C" C_0084A2C0 func_000ED2F0(void*, const C_0084A2C0&);
extern "C" C_0084A2C0 func_001835D0(void*);
extern "C" void* func_0016E550(void*);
extern "C" void func_00212E30(void*, const C_0084A2C0&);
extern "C" void func_00212DD0(void*, const C_0084A2C0&);
extern "C" void func_002119A0(void*, const C_0084A2C0&);
extern "C" void func_0016DF10(P*, void*);
extern "C" void func_00211690(void*, P*);
extern "C" s32 func_00188F90(void*);
extern "C" void func_002131B0(void*, s32);
extern "C" f32 func_0018A7F0(void*);
extern "C" void func_002131C0(void*, f32);
extern "C" void func_00213240(void*, f32);
extern "C" void func_00213680(void*, const C_0084A2C0&);
extern "C" void func_0020F470(void*, f32);
extern "C" C_0084A2C0 func_00212E20(void*);
extern "C" void func_0016DE50(void*, const C_0084A2C0&);
extern "C" void func_001886E0(void*);
extern f32 D_0087010C;
extern "C" void func_001C7EA0(A170* a, P* b) {
    void* s0 = a->p170;
    C_0084A2C0 v70 = func_0016DE60(s0);
    C_0084A2C0 v60 = func_000ED2F0((char*)b + 0x10, v70);
    {
        C_0084A2C0 v50 = func_001835D0(s0);
        func_00212E30(func_0016E550(s0), v50);
    }
    func_00212DD0(func_0016E550(s0), v70);
    func_002119A0(func_0016E550(s0), v60);
    {
        void* t = func_0016E550(s0);
        P v40;
        func_0016DF10(&v40, s0);
        func_00211690(t, &v40);
    }
    func_002131B0(func_0016E550(s0), func_00188F90(s0));
    func_002131C0(func_0016E550(s0), func_0018A7F0(s0));
    func_00213240(func_0016E550(s0), D_0087010C);
    func_00213680(func_0016E550(s0), v60);
    func_0020F470(func_0016E550(s0), 1.0f);
    {
        C_0084A2C0 v30 = func_00212E20(func_0016E550(s0));
        func_0016DE50(s0, v30);
    }
    func_001886E0(s0);
}
