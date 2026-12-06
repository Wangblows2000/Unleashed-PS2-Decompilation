#include "common.h"
extern "C" void func_001F94C0(void* p);
class CVector { public: f32 x, y, z; CVector() { func_001F94C0(this); } CVector(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~CVector() {} };
struct M2BFCB0 { f32 m[16]; M2BFCB0(const M2BFCB0& o); };
extern "C" char D_00880F30[];
extern "C" CVector func_000DB420(void* a, const CVector& b);
extern "C" M2BFCB0 func_001F8A30(void* a);
extern "C" CVector func_001DA790(const M2BFCB0& m, void* d);
extern "C" void func_001F92E0(void* a, const CVector& v);
extern "C" CVector func_0016F6D0(const CVector& v, f32 f);
extern "C" void func_002BDB90(void* self, CVector* d, void* c);
extern "C" void func_002BFCB0(void* self, const CVector& b, void* c) {
    CVector d;
    func_000DB420(&d, b);
    {
    M2BFCB0 m = func_001F8A30(c);
    CVector v = func_001DA790(m, D_00880F30);
    func_001F92E0(&d, CVector(0.0f, 0.15f, 0.0f));
    func_001F92E0(&d, func_0016F6D0(v, 0.2f));
    }
    func_002BDB90(self, &d, c);
}
