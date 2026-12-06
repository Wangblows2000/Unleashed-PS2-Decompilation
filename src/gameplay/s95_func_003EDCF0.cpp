#include "common.h"
class CVector { public: f32 x, y, z; CVector(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~CVector() {} };
extern "C" f32 func_001F96E0(void* a, void* b);
extern "C" CVector func_0016F6E0(f32 f, void* p);
extern "C" void func_001F92F0(CVector* a, const CVector& b);
extern "C" void func_001F92E0(void* a, const CVector& b);
extern "C" void func_003EDCF0(char* self, void* a1) {
    if (*(s32*)(self + 0x20) > 0) {
        CVector acc(0.0f, 0.0f, 0.0f);
        s32 i = 0;
        goto test;
    body:
        {
            char* p = self + (i << 4);
            f32 d = func_001F96E0(a1, p);
            if (d < 0.0f) {
                func_001F92F0(&acc, func_0016F6E0(d, p));
            }
        }
        i++;
    test:
        if (i < *(s32*)(self + 0x20)) goto body;
        func_001F92E0(a1, acc);
    }
}
