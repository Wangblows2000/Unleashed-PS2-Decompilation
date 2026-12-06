#include "common.h"
extern "C" void* func_000D6BD0(unsigned int n);
void* operator new(unsigned int n) { return func_000D6BD0(n); }
class CVector { public: f32 x, y, z; CVector(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~CVector() {} };
struct A0 { char pad[0x20]; };
struct B1 { char pad[4]; };
struct Self1095A0 : A0, B1 { char rest[0x13C - 0x24 + 0x20]; };
class CC_CCharacterProxy { public: virtual void v0(); char pad[0x1AC]; CC_CCharacterProxy(B1* b, int a, void* c, void* d, int e, void* f); };
extern "C" int func_001F0E10(int a, int b, int* c);
extern "C" void func_00212E30(void* p, void* q);
extern "C" void List_InsertPtr(void* it, void* a, void* b, void* c);
extern "C" u8 D_007C2DD0[];
extern "C" u8 D_007C2DC0[];
extern int D_00872F94;
struct It { int a; };
extern "C" int func_001095A0(Self1095A0* self, int a1, int a2) {
    int x;
    int y;
    CC_CCharacterProxy* v;
    It it1; char* p1;
    It it2; char* p2;
    It it3; char* p3;
    y = func_001F0E10(a1, a2, &x);
    v = new CC_CCharacterProxy(self, y, D_007C2DD0, D_007C2DC0, D_00872F94, D_007C2DD0);
    func_00212E30(v, &CVector(0.0f, 1.0f, 0.0f));
    p1 = (char*)self + 0x140;
    List_InsertPtr(&it1, (char*)self + 0x13C, &p1, &x);
    p2 = (char*)self + 0x14C;
    List_InsertPtr(&it2, (char*)self + 0x148, &p2, &y);
    p3 = (char*)self + 0x158;
    List_InsertPtr(&it3, (char*)self + 0x154, &p3, &v);
    return 1;
}
