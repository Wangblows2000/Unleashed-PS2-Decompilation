#include "common.h"
extern "C" void* func_000D6BD0(unsigned int n);
void* operator new(unsigned int n) { return func_000D6BD0(n); }
class CC_CShapeCollision { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(int a); char pad[0x40]; CC_CShapeCollision(int a, int b); };
extern "C" int func_001F0E10(int a, int b, int* c);
extern "C" void func_001ECFB0(int a, void* p);
extern "C" void List_InsertPtr(void* it, void* a, void* b, void* c);
extern int D_00872F94;
extern int D_00872F48;
struct It { int a; };
extern "C" int func_00109110(char* self, int a1, int a2) {
    int y;
    int x;
    CC_CShapeCollision* v;
    It it1; char* p1;
    It it2; char* p2;
    It it3; char* p3;
    y = func_001F0E10(a1, a2, &x);
    v = new CC_CShapeCollision(y, 0);
    v->v3(D_00872F94);
    func_001ECFB0(D_00872F48, v);
    p1 = self + 0x11C;
    List_InsertPtr(&it1, self + 0x118, &p1, &x);
    p2 = self + 0x128;
    List_InsertPtr(&it2, self + 0x124, &p2, &y);
    p3 = self + 0x134;
    List_InsertPtr(&it3, self + 0x130, &p3, &v);
    return 1;
}
