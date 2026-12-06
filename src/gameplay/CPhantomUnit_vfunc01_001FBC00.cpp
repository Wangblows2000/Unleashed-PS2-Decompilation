#include "common.h"
extern "C" void func_005F38B0(void*);
extern "C" void func_005F38C0(void*);
extern "C" void func_0054A410(void*);
extern "C" void func_0054A4D0(void*);
extern "C" void func_005F4410(void*);
extern "C" void func_005EEF60(void*, void*, int);
extern "C" void func_005D10C0(void*, int, int, int);
struct A_001FBC00 { void* p; A_001FBC00(void* x) : p(x) { if (p) func_005F38B0(p); } ~A_001FBC00() { if (p) func_005F38C0(p); } };
struct B_001FBC00 {
    char* p;
    B_001FBC00(char* x) : p(x) { if (x) { func_0054A410(x + 0x98); func_0054A410(*(char**)(x + 0x54) + 8); } }
    ~B_001FBC00() { char* q = p; if (q) { func_0054A4D0(*(char**)(q + 0x54) + 8); func_0054A4D0(q + 0x98); } }
};
struct C_001FBC00h { char* p; C_001FBC00h(char* x) : p(x) { if (p) func_005F4410(p); } ~C_001FBC00h() { if (p) func_0054A4D0(p + 0x68); } };
struct S_001FBC00 { char pad[4]; char** p4; char pad2[0x20 - 8]; char* p20; char pad3[4]; int p28; };
extern "C" void CPhantomUnit_vfunc01(S_001FBC00* self, char** h) {
    {
        A_001FBC00 a(*h);
        B_001FBC00 b(*h);
        func_005EEF60(*h, self->p20, 1);
    }
    {
        C_001FBC00h c(self->p20);
        if (self->p28) func_005D10C0(self->p20, 1, 1, 0);
        else func_005D10C0(self->p20, 7, 1, 0);
    }
    self->p4 = h;
}
/* CPhantomUnit_vfunc01 was func_001FBC00 (address 0x001FBC00); evidence: analysis/naming/names.csv */
