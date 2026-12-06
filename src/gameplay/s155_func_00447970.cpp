#include "common.h"
extern "C" void func_001F94C0(void* p);
class CVector { public: f32 x, y, z; CVector() { func_001F94C0(this); } virtual ~CVector() {} };
extern "C" void func_00238560(void* a, f32 f, CVector* b);
extern "C" CVector func_000ED2F0(const CVector& a, const CVector& b);
extern "C" CVector func_000DB420(const CVector& a, const CVector& b);
extern "C" CVector func_001F9310(const CVector& a, const CVector& b);
extern "C" f32 func_001F93A0(CVector& a);
extern "C" f32 D_00870468;
extern "C" void func_00447970(char* self) {
    CVector c0;
    CVector b0;
    CVector a0;
    CVector v90;
    CVector v80;
    func_00238560(*(void**)self, *(f32*)(self + 0xA0), &c0);
    func_00238560(*(void**)self, 0.5f + *(f32*)(self + 0xA0), &b0);
    func_000DB420(a0, func_000ED2F0(b0, c0));
    func_000DB420(v90, func_000ED2F0(*(CVector*)(self + 0x90), c0));
    func_000DB420(v80, func_001F9310(a0, v90));
    f32 r = func_001F93A0(v90);
    if (v80.y > 0.0f) r = r * -1.0f;
    f32 c = *(f32*)(self + 0x20);
    *(f32*)(self + 0x20) = c + D_00870468 * (r - c);
}
