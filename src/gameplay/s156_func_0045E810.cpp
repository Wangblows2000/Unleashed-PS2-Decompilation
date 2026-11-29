#include "common.h"
class UV { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(int a); };
struct Q { char pad[0x14]; int a; int b; };
extern "C" int D_00872FA0;
extern "C" int D_00872FBC;
extern "C" int D_007FBF68[];
extern "C" void* func_0045F070(void* a);
extern "C" void func_0045F090(void* a);
extern "C" void* func_001F7D20(void* a);
extern "C" int func_003D7DA0(void* a, int b);
extern "C" Q* func_000FDA10(void* a, int b);
extern "C" void func_00108D70(void* a, int b, int c);
extern "C" UV* func_001090D0(void* a, int b);
extern "C" void func_00109110(void* a, int b, int c);
extern "C" UV* func_00109540(void* a, int b);
extern "C" void func_002152F0(void* a, void* b);
extern "C" void func_001FE260(void* a, void* b);
struct Obj { char pad0[0x1B4]; char s1b4[0x260 - 0x1B4]; char s260[0x2A0 - 0x260]; int f2a0; };
extern "C" void func_0045E810(Obj* self) {
    void* s2 = func_001F7D20(func_0045F070(self));
    self->f2a0 = func_003D7DA0(self->s1b4, D_007FBF68[0]);
    func_0045F090(self);
    int s1 = func_000FDA10(func_000FDA10(s2, 3), 1)->b;
    func_00108D70(self, func_000FDA10(func_000FDA10(s2, 3), 1)->a, s1);
    s1 = func_000FDA10(func_000FDA10(s2, 3), 2)->b;
    func_00108D70(self, func_000FDA10(func_000FDA10(s2, 3), 2)->a, s1);
    func_001090D0(self, 0)->v3(D_00872FA0);
    func_002152F0(func_001090D0(self, 0), self->s260);
    func_001090D0(self, 1)->v3(D_00872FA0);
    func_002152F0(func_001090D0(self, 1), (char*)self + 0xC0);
    s1 = func_000FDA10(func_000FDA10(s2, 3), 0)->b;
    func_00109110(self, func_000FDA10(func_000FDA10(s2, 3), 0)->a, s1);
    func_00109540(self, 0)->v3(D_00872FBC);
    func_001FE260(func_00109540(self, 0), self->s260);
}
