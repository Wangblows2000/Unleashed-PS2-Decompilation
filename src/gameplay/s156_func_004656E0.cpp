#include "common.h"
struct V { char b[16]; };
class UV { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(V* a); };
class B { public: char pad[0x1C]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void* v32(); };
struct Q { char pad[0x14]; int a; int b; };
extern "C" void* func_001F7D20(int a);
extern "C" int D_007FC5D0[];
extern "C" Q* func_000FDA10(void* a, int b);
extern "C" void func_00108D70(void* a, int b, int c);
extern "C" UV* func_001090D0(void* a, int b);
extern "C" void func_00109110(void* a, int b, int c);
extern "C" UV* func_00109540(void* a, int b);
extern "C" V* func_001FE7A0(void* o, int a, int b);
extern "C" V* func_001FE6E0(void* o);
extern "C" V* func_001FE690(void* o);
extern "C" V* Bitset128_ConstructWithBit(void* o, int a);
extern "C" V* func_001FEE70(void* a, void* b);
extern "C" void func_002152F0(void* a, void* b);
extern "C" void func_001FE260(void* a, void* b);
struct Ob : public B { char pad2[0xC0 - 0x20]; char f[16]; char pad3[0x1A0 - 0xD0]; int idx; };
extern "C" void func_004656E0(Ob* self) {
    V ta, tb, tc, td;
    void* s3 = func_001F7D20(D_007FC5D0[self->idx * 2]);
    int s1 = func_000FDA10(func_000FDA10(s3, 3), 0)->b;
    func_00108D70(self, func_000FDA10(func_000FDA10(s3, 3), 0)->a, s1);
    UV* s2 = func_001090D0(self, 0);
    s2->v3(func_001FEE70(func_001FE7A0(&ta, 0xB, 8), func_001FE6E0(&tb)));
    func_002152F0(func_001090D0(self, 0), self->f);
    int t1 = func_000FDA10(func_000FDA10(s3, 3), 1)->b;
    func_00109110(self, func_000FDA10(func_000FDA10(s3, 3), 1)->a, t1);
    UV* s4 = func_00109540(self, 0);
    s4->v3(func_001FEE70(func_001FE690(&tc), Bitset128_ConstructWithBit(&td, 0x10)));
    func_001FE260(func_00109540(self, 0), self->f);
}
