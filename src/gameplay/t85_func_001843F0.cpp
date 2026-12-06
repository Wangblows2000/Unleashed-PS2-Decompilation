#include "common.h"
// Vector update (TENTATIVE): a = func_001F93C0(func_001843D0(this)); when f = func_001F9300(func_00183250(this), a)
// is positive, the vector at +0x130 is set from func_0016F6D0(func_0016F6D0(func_0016FF70(a), f), 0.7f),
// first resetting it from +0x190/+0x1A0 when byte +0x465 is set.
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
extern "C" CVector func_001843D0(char* self);
extern "C" CVector func_001F93C0(const CVector& v);
extern "C" CVector func_00183250(char* self);
extern "C" f32 func_001F9300(const CVector& a, const CVector& b);
extern "C" CVector func_0016FF70(const CVector& v);
extern "C" CVector func_0016F6D0(const CVector& v, f32 s);
extern "C" CVector func_000ED300(void* a, void* b);
extern "C" CVector func_000DB420(void* a, const CVector& b);
extern "C" void func_001F92E0(void* d, const CVector& s);
inline void apply(char* self, const CVector& r) {
    if (*(u8*)(self + 0x465)) {
        func_000DB420(self + 0x130, func_000ED300(self + 0x190, self + 0x1A0));
        self[0x465] = 0;
        self[0x464] = 0;
    }
    func_001F92E0(self + 0x130, r);
    self[0x464] = 1;
}
extern "C" void func_001843F0(char* self) {
    CVector a = func_001F93C0(func_001843D0(self));
    f32 f = func_001F9300(func_00183250(self), a);
    if (f > 0.0f) {
        apply(self, func_0016F6D0(func_0016F6D0(func_0016FF70(a), f), 0.7f));
    }
}
