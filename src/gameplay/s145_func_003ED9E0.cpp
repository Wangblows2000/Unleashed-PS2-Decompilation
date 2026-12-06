#include "common.h"
extern "C" void func_001F94C0(void*);
class CVector { public: f32 x, y, z; CVector() { func_001F94C0(this); } virtual ~CVector() {} };
extern char* D_00872F48;
extern int D_00872FAC;
extern "C" CVector func_000DB420(CVector&, const CVector&);
extern "C" CVector func_0016F6D0(void*, f32);
extern "C" CVector func_000ED300(const CVector&, const CVector&);
extern "C" CVector func_000ED2F0(const CVector&, const CVector&);
extern "C" void* func_001ECFA0(void*);
extern "C" int func_001F2790(void*, CVector*, CVector*, CVector*, CVector*, int);
extern "C" f32 func_001F93A0(const CVector&);
extern "C" int func_003ED9E0(char* t, CVector& arg) {
    CVector f0, e0, d0, c0;
    func_000DB420(d0, *(CVector*)(D_00872F48 + 0xF0));
    func_000DB420(c0, func_000ED300(d0, func_0016F6D0(t, 5.0f)));
    if (func_001F2790(func_001ECFA0(D_00872F48), &f0, &e0, &d0, &c0, D_00872FAC)) {
        CVector b0 = func_000ED2F0(f0, d0);
        if (func_001F93A0(b0) < 1.0f) {
            func_000DB420(arg, func_000ED2F0(f0, func_000ED300(d0, func_0016F6D0(t, 1.0f))));
            return 1;
        }
    }
    return 0;
}
