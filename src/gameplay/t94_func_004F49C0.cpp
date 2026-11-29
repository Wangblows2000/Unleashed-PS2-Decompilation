#include "common.h"
class UnkVirt_004F49C0 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(int); };
struct R4F { char pad[0x14]; int f14; int f18; };
struct CC_001FE7A0 { char pad[0x10]; CC_001FE7A0(int, int); };
struct CC_001FE6E0 { char pad[0x10]; CC_001FE6E0(); };
extern "C" s16 D_00814D30[];
extern "C" int D_00872FA0;
extern "C" void* func_001F7D20(int);
extern "C" R4F* func_000FDA10(void*, int);
extern "C" void func_00108D70(void*, int, int);
extern "C" UnkVirt_004F49C0* func_001090D0(void*, int);
extern "C" void func_002152F0(void*, void*);
extern "C" int func_001FEE70(const CC_001FE7A0&, const CC_001FE6E0&);
extern "C" void func_004F49C0(char* s) {
    void* r = func_001F7D20(D_00814D30[0]);
    int b = func_000FDA10(func_000FDA10(r, 3), 0)->f18;
    func_00108D70(s, func_000FDA10(func_000FDA10(r, 3), 0)->f14, b);
    int b2 = func_000FDA10(func_000FDA10(r, 3), 1)->f18;
    func_00108D70(s, func_000FDA10(func_000FDA10(r, 3), 1)->f14, b2);
    func_001090D0(s, 0)->v3(D_00872FA0);
    func_002152F0(func_001090D0(s, 0), s + 0xC0);
    func_001090D0(s, 1)->v3(func_001FEE70(CC_001FE7A0(0x34, 0xB), CC_001FE6E0()));
    func_002152F0(func_001090D0(s, 1), s + 0xC0);
}
