#include "common.h"
extern "C" void* func_000D6BD0(unsigned int);
void* operator new(unsigned int n) { return func_000D6BD0(n); }
class CC_001127D0 { public: char pad[0x1A0 - 4]; virtual void v0() {} CC_001127D0(void*, void*, int, int, int, int, int); };
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" void func_001F94C0(void*);
extern "C" void func_00112FF0(void*, void*, float*);
extern "C" void func_001F3510(void*, void*, void*, float);
extern "C" void* func_00112EE0(void* a0, char* a1, int a2, int a3, int t0, int t1, int t2) {
    if (*(int*)(a1 + 0x18) < 0x11) return 0;
    CC_001127D0* p = new CC_001127D0(a0, a1, a2, a3, t0, t1, t2);
    if (p) {
        C_0084A2C0 v;
        float f;
        func_001F94C0(&v);
        func_00112FF0(p, &v, &f);
        func_001F3510(a0, p, &v, f);
    }
    return p;
}
