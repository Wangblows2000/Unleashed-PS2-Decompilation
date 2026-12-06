#include "common.h"
extern "C" void* func_000D6BD0(unsigned int n);
void* operator new(unsigned int n) { return func_000D6BD0(n); }
class CVector { public: f32 x, y, z; CVector(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~CVector() {} };
struct A0 { char pad[0x20]; };
struct B1 { char pad[4]; };
struct Self1096B0 : A0, B1 { char rest[0x154 - 0x24 + 0x10]; };
class CC_CCharacterProxy { public: virtual void v0(); char pad[0x1AC]; CC_CCharacterProxy(B1* b, int a, void* c, void* d, int e, void* f); };
extern "C" void func_00212E30(void* p, void* q);
extern "C" void List_InsertPtr(void* it, void* a, void* b, void* c);
extern "C" u8 D_007C2DD0[];
extern "C" u8 D_007C2DC0[];
extern int D_00872F94;
struct It { int a; };
extern "C" int func_001096B0(Self1096B0* self, int a1) {
    CC_CCharacterProxy* v;
    It it;
    char* p;
    v = new CC_CCharacterProxy(self, a1, D_007C2DD0, D_007C2DC0, D_00872F94, D_007C2DD0);
    func_00212E30(v, &CVector(0.0f, 1.0f, 0.0f));
    p = (char*)self + 0x158;
    List_InsertPtr(&it, (char*)self + 0x154, &p, &v);
    return 1;
}
