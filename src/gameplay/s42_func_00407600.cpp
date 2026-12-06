#include "common.h"
class CVector { public: f32 x, y, z; CVector(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~CVector() {} };
extern "C" CVector func_000DB420(void* a, CVector* b);
extern "C" void func_00407600(char* t) {
    t[0x4C] = 0;
    *(s32*)(t + 0x258) = -1;
    *(s32*)(t + 0x25C) = -1;
    {
        CVector v(0.0f, 0.0f, 0.0f);
        func_000DB420(t + 0x270, &v);
    }
    t[0x280] = 0;
    t[0x281] = 1;
    *(f32*)(t + 0x284) = 1.0f;
}
