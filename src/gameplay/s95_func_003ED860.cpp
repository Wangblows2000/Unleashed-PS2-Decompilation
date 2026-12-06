#include "common.h"
class CVector { public: f32 x, y, z; CVector() {} CVector(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~CVector() {} };
extern "C" CVector func_001FA620(void* p, const CVector& a);
extern "C" CVector func_000DB420(void* self, const CVector& a);
extern "C" void func_001F94C0(CVector* o);
extern "C" s32 func_003ED9E0(void* self, CVector* o);
extern "C" s32 func_003ED860(char* self, char* o) {
    func_000DB420(self, func_001FA620(o + 0x80, CVector(1.0f, 0.0f, 0.0f)));
    CVector c;
    func_001F94C0(&c);
    if (func_003ED9E0(self, &c)) {
        *(s32*)(self + 0x10) = 1;
        return 1;
    }
    return 0;
}
