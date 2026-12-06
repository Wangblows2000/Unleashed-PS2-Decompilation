#include "common.h"
extern "C" void* func_000D6BD0(unsigned int n);
void* operator new(unsigned int n) { return func_000D6BD0(n); }
struct A0 { char pad[0x20]; };
struct B1 { char pad[4]; };
struct Self108D70 : A0, B1 { char rest[0x110 - 0x24 + 4]; };
class CC_CRigidBody_3 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(int a); char pad[0xCC]; CC_CRigidBody_3(B1* b, int a, int c); };
extern "C" void func_00215630(void* p, int a);
extern "C" void func_002153F0(void* p, void* a);
extern "C" void func_001ECFB0(int a, void* p);
extern "C" void List_InsertPtr(void* it, void* a, void* b, void* c);
extern "C" u8 D_007C2DD0[];
extern int D_00872F94;
extern int D_00872F48;
struct It { int a; };
extern "C" int func_00108D70(Self108D70* self, int a1, int a2) {
    CC_CRigidBody_3* v;
    It it;
    char* p;
    v = new CC_CRigidBody_3(self, a1, a2);
    func_00215630(v, 1);
    v->v3(D_00872F94);
    func_002153F0(v, D_007C2DD0);
    func_001ECFB0(D_00872F48, v);
    p = (char*)self + 0x110;
    List_InsertPtr(&it, (char*)self + 0x10C, &p, &v);
    return 1;
}
