#include "common.h"
class UnkVirt_0047FE50 { public: virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(void* a); };
struct R { char pad[0x14]; int f14; int f18; };
extern "C" {
void* func_00480640(void* p);
void* func_001F7D20(void* p);
R* func_000FDA10(void* p, int n);
void func_00108D70(void* p, int a, int b);
UnkVirt_0047FE50* func_001090D0(void* p, int n);
void func_002152F0(void* p, void* q);
void func_00109110(void* p, int a, int b);
UnkVirt_0047FE50* func_00109540(void* p, int n);
void* func_001FE690(void* p);
void* Bitset128_ConstructWithBit(void* p, int n);
void* func_001FEE70(void* a, void* b);
void func_001FE260(void* p, void* q);
void func_001FA490(void* d, void* s);
}
extern void* D_00872FA0;
extern "C" void func_0047FE50(char* self) {
    void* e = func_001F7D20(func_00480640(self));
    int s1 = func_000FDA10(func_000FDA10(e, 3), 0)->f18;
    func_00108D70(self, func_000FDA10(func_000FDA10(e, 3), 0)->f14, s1);
    UnkVirt_0047FE50* o = func_001090D0(self, 0);
    o->s3(D_00872FA0);
    func_002152F0(func_001090D0(self, 0), self + 0xC0);
    s1 = func_000FDA10(func_000FDA10(e, 3), 1)->f18;
    func_00109110(self, func_000FDA10(func_000FDA10(e, 3), 1)->f14, s1);
    UnkVirt_0047FE50* p = func_00109540(self, 0);
    char b1[16]; char b2[16];
    void* x = func_001FE690(b1);
    p->s3(func_001FEE70(x, Bitset128_ConstructWithBit(b2, 0x10)));
    func_001FE260(func_00109540(self, 0), self + 0xC0);
    func_001FA490(self + 0x220, self + 0xC0);
    func_001FA490(self + 0x260, self + 0x220);
}
