#include "common.h"
struct N { char pad[0x14]; s32 n14; s32 n18; };
class UnkVirt_0032C010 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(void* p);
};
struct V { char b[16]; } __attribute__((aligned(16)));
extern "C" const s16 D_007D49C8[];
extern "C" void* func_001F7D20(s32 id);
extern "C" N* func_000FDA10(void* p, s32 i);
extern "C" void func_00109110(void* self, s32 a, s32 b);
extern "C" UnkVirt_0032C010* func_00109540(void* self, s32 i);
extern "C" void* func_001FE690(V* v);
extern "C" void* Bitset128_ConstructWithBit(V* v, s32 n);
extern "C" void* func_001FEE70(void* a, void* b);
extern "C" void func_001FE260(void* a, void* b);
extern "C" void func_0032C010(char* self) {
    V a;
    V b;
    void* p = func_001F7D20(D_007D49C8[0]);
    s32 n18 = func_000FDA10(func_000FDA10(p, 3), 0)->n18;
    func_00109110(self, func_000FDA10(func_000FDA10(p, 3), 0)->n14, n18);
    UnkVirt_0032C010* o = func_00109540(self, 0);
    void* x = func_001FE690(&a);
    void* y = Bitset128_ConstructWithBit(&b, 0x10);
    o->v3(func_001FEE70(x, y));
    func_001FE260(func_00109540(self, 0), self + 0xC0);
}
