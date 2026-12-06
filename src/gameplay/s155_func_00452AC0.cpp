#include "common.h"
extern "C" char D_007FB8B0[];
extern "C" char D_007FB988[];
extern "C" char D_007FB998[];
extern "C" int D_00765610[];
struct Arr7 { int v[7]; };
extern "C" int func_004533E0(void* p);
extern "C" void func_00681230(void* o, int a, int n);
extern "C" int func_00217530(void* a, void* b, void* c);
extern "C" void func_00454B60(void* p);
extern "C" void func_00456380(void* p);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s, void* a, void* b) { func_002194A0(this, s, a, b, 1); } };
class C_00850390 : public Bs { public: C_00850390(void* s, void* a, void* b) : Bs(s, a, b) {} virtual void v0(); char pad[0x4]; };
extern "C" void func_00452AC0(char* self) {
    int n = func_004533E0(self);
    if (n < 0) return;
    char buf[0x20];
    Arr7 t;
    { int* q = D_00765610; int* d = t.v; int c = 7; do { *d++ = *q++; } while (--c > 0); }
    int idx = *(int*)(self + 0x174);
    if (idx >= 0) func_00681230(buf, t.v[idx], n - 1);
    if (func_00217530(self + 0x124, buf, D_007FB8B0)) {
        C_00850390 a(self + 0x124, buf, D_007FB998);
        CSDLIB_RCPtrAbs_Construct2(&a, 0);
        C_00850390 b(self + 0x124, D_007FB988, D_007FB998);
        CSDLIB_RCPtrAbs_Construct2(&b, 0);
        func_00454B60(self);
    }
    if (func_00217530(self + 0x124, D_007FB988, D_007FB8B0)) {
        C_00850390 c(self + 0x124, D_007FB988, D_007FB998);
        CSDLIB_RCPtrAbs_Construct2(&c, 0);
        func_00456380(self);
    }
    if (func_00217530(self + 0x124, D_007FB988, D_007FB998)) {
        C_00850390 d(self + 0x124, D_007FB988, D_007FB998);
        CSDLIB_RCPtrAbs_Construct2(&d, 0);
    }
}
