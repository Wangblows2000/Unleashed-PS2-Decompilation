#include "common.h"
struct E1C { void* f0; char pad[0x18]; };
extern "C" E1C D_007E99F0[];
extern "C" void* D_00872FA0;
class UnkVirt_00358800 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3(void* a);
};
extern "C" char* func_001F7D20(void* p);
extern "C" char* func_000FDA10(char* n, s32 i);
extern "C" void func_00109110(void* self, s32 a, s32 b);
extern "C" void func_00108D70(void* self, s32 a, s32 b);
extern "C" UnkVirt_00358800* func_00109540(void* self, s32 n);
extern "C" UnkVirt_00358800* func_001090D0(void* self, s32 n);
extern "C" void* func_001FE690(void* r);
extern "C" void* Bitset128_ConstructWithBit(void* r, s32 a);
extern "C" void* func_001FEE70(void* a, void* b);
extern "C" void func_001FE260(void* a, void* b);
extern "C" void func_00215630(void* a, s32 b);
extern "C" void func_002152F0(void* a, void* b);
#define N(i, j) func_000FDA10(func_000FDA10(m, i), j)
extern "C" void func_00358800(char* self) {
    u32 t1[4];
    u32 t2[4];
    char* m = func_001F7D20(D_007E99F0[*(s32*)(self + 0x1A0)].f0);
    s32 b0 = *(s32*)(N(3, 0) + 0x18);
    func_00109110(self, *(s32*)(N(3, 0) + 0x14), b0);
    UnkVirt_00358800* o = func_00109540(self, 0);
    o->v3(func_001FEE70(func_001FE690(t1), Bitset128_ConstructWithBit(t2, 0x10)));
    func_001FE260(func_00109540(self, 0), self + 0xC0);
    s32 b1 = *(s32*)(N(3, 1) + 0x18);
    func_00108D70(self, *(s32*)(N(3, 1) + 0x14), b1);
    func_00215630(func_001090D0(self, 0), 0);
    func_001090D0(self, 0)->v3(D_00872FA0);
    func_002152F0(func_001090D0(self, 0), self + 0xC0);
}
