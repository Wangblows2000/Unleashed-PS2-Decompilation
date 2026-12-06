#include "common.h"
extern "C" void func_001F9760(void*, const void*);
class CVector { public: f32 x, y, z;
    CVector(const CVector& o) { func_001F9760(this, &o); }
    virtual ~CVector() {} };
struct A2527B0 { char pad[0x20]; };
struct B2527B0 { char pad[0x10]; };
struct D2527B0 : A2527B0, B2527B0 {};
extern "C" const CVector& func_0035E1D0(void*, B2527B0*, void*);
extern "C" CVector func_000DB420(int, const CVector&);
extern "C" int func_002527B0(D2527B0* s, int a1) {
    bool b = *(int*)((char*)s + 0x27D0) != 0;
    if (b != 0) {
        char* c = (char*)s + 0x80;
        B2527B0* q = s;
        CVector v(func_0035E1D0((char*)s + 0x27B0, q, c));
        func_000DB420(a1, v);
        return 1;
    }
    return 0;
}
