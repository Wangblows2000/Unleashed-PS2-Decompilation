#include "common.h"
extern "C" void func_001F9760(void* p, const void* a);
class CVector { public: char pad[0xC]; virtual ~CVector() {} CVector(const CVector& o) { func_001F9760(this, &o); } };
struct E { f32 x, y, z, w; };
struct M { f32 x, y, z, w; };
struct S { M m; char pad[0x30]; E e; };
extern "C" void* func_00170A40(int a);
extern "C" E* func_00184120(void* p);
extern "C" void func_001FA1B0(M* o, E* e);
extern "C" void func_001FA0E0(M* m);
extern "C" CVector func_001FA620(M* m, int b);
extern "C" CVector func_003BE6F0(int a, int b) {
    S s;
    s.e = *func_00184120(func_00170A40(a));
    func_001FA1B0(&s.m, &s.e);
    func_001FA0E0(&s.m);
    CVector t = func_001FA620(&s.m, b);
    return t;
}
