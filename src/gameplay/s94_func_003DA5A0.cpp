#include "common.h"
class UnkVirt_003DA5A0 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(void* a); };
extern "C" {
void* func_003DB020();
void* func_001F7D20(void* p);
u8* func_000FDA10(void* p, s32 i);
void func_00108D70(void* a, void* b, void* c);
UnkVirt_003DA5A0* func_001090D0(void* a, s32 b);
void* func_001FE7A0(void* out, s32 a, s32 b);
void* func_001FE6E0(void* out);
void* func_001FEE70(void* a, void* b);
void func_002152F0(void* a, void* b);
}
extern "C" void func_003DA5A0(u8* self) {
    void* s0 = func_001F7D20(func_003DB020());
    void* c = *(void**)(func_000FDA10(func_000FDA10(s0, 3), 0) + 0x18);
    func_00108D70(self, *(void**)(func_000FDA10(func_000FDA10(s0, 3), 0) + 0x14), c);
    UnkVirt_003DA5A0* s1 = func_001090D0(self, 0);
    char b1[16];
    char b0[16];
    void* h = func_001FE7A0(b1, 0x34, 0xB);
    s1->v3(func_001FEE70(h, func_001FE6E0(b0)));
    func_002152F0(func_001090D0(self, 0), self + 0xC0);
}
