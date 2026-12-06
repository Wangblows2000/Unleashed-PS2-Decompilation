#include "common.h"
extern "C" void* func_001FE730(void* out, int n);
extern "C" void* Bitset128_ConstructWithBit(void* out, int n);
extern "C" int func_001FEE70(void* a, void* b);
extern "C" char* func_000FDA10(void* o, int i);
extern "C" void func_00108D70(void* t, int a, int b);
extern "C" void* func_001090D0(void* t, int i);
extern "C" void func_00215630(void* o, int v);
extern "C" void func_00201C80(void* o, int v);
class UnkVirt_0044B440 { public: char pad[0]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(int); };
struct B16 { char b[16]; };
extern "C" void func_0044B440(char* self, char* src) {
    B16 o1;
    B16 o2;
    void* p1 = func_001FE730(&o1, 0xE);
    int r = func_001FEE70(p1, Bitset128_ConstructWithBit(&o2, 0xB));
    unsigned i = 0;
    goto t1;
b1:
    {
        int a = *(int*)(func_000FDA10(func_000FDA10(src, 3), i + 1) + 0x18);
        int b = *(int*)(func_000FDA10(func_000FDA10(src, 3), 1 + (int)i) + 0x14);
        func_00108D70(self, b, a);
    }
    i++;
t1:
    if (i < *(unsigned*)(self + 0x170)) goto b1;
    i = 0;
    goto t2;
b2:
    func_00215630(func_001090D0(self, i), 2);
    ((UnkVirt_0044B440*)func_001090D0(self, i))->v3(r);
    func_00201C80(func_001090D0(self, i), 0x2001);
    i++;
t2:
    if (i < *(unsigned*)(self + 0x170)) goto b2;
}
