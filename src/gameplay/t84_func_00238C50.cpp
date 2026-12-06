#include "common.h"
class CVector {
public:
    f32 x, y, z;
    CVector();
    CVector(const CVector& o);
    virtual ~CVector() {}
};
extern "C" void func_001F94C0(CVector* v);
extern "C" void func_001F9760(CVector* d, const CVector* s);
inline CVector::CVector() { func_001F94C0(this); }
inline CVector::CVector(const CVector& o) { func_001F9760(this, &o); }
extern "C" const CVector D_007C2DD0;
extern "C" void func_00229910(int h, CVector* c, CVector* a, CVector* b);
extern "C" void func_00238F00(void* s, CVector* v);
extern "C" void func_00238F60(void* s, CVector* v);
extern "C" f32 func_001F9300(CVector* a, const void* b);
extern "C" CVector func_00238C50(char* s, const void* v) {
    CVector a;
    CVector b;
    CVector c;
    func_00229910(*(int*)(s + 8), &c, &a, &b);
    func_00238F00(s, &a);
    func_00238F00(s, &b);
    func_00238F60(s, &c);
    CVector r(D_007C2DD0);
    r.x = func_001F9300(&b, v);
    r.y = func_001F9300(&a, v);
    return r;
}
