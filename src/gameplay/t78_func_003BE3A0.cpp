#include "common.h"
class CVector;
extern "C" void func_001F9760(CVector* d, const CVector* s);
class CVector {
public:
    f32 x, y, z;
    CVector(const CVector& o) { func_001F9760(this, &o); }
    virtual ~CVector() {}
};
struct M_003BE3A0;
extern "C" void func_001FA1B0(M_003BE3A0* d, const M_003BE3A0* s);
struct M_003BE3A0 { char b[0x40]; M_003BE3A0(const M_003BE3A0& o) { func_001FA1B0(this, &o); } };
extern "C" void* func_00170A40(void* self);
extern "C" CVector func_00190210(void* p);
extern "C" M_003BE3A0* func_00184120(void* p);
extern "C" void func_001FA0E0(M_003BE3A0* m);
extern "C" CVector func_001F93C0(const CVector* v);
extern "C" CVector func_001FA620(const M_003BE3A0& m, const CVector& v);
extern "C" f32 func_0067AFC8(f32 t);
extern "C" f32 func_001F9300(const CVector& a, const CVector& b);
extern "C" int func_003BE3A0(void* self, const CVector* src, f32 t) {
    void* p = func_00170A40(self);
    CVector a = *src;
    CVector b = func_00190210(p);
    M_003BE3A0 m = *func_00184120(p);
    func_001FA0E0(&m);
    CVector c = func_001FA620(m, func_001F93C0(src));
    f32 k = func_0067AFC8(t);
    if (func_001F9300(b, c) < k) return 0;
    return 1;
}
