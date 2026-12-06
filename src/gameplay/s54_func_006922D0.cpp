#include "common.h"
class CVector { public: f32 x, y, z; CVector(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~CVector() {} };
extern "C" s32 func_001F8300(CVector* v, void* p);
extern "C" void GimSonicCollision2_SendQuickStepQTE(void* self, u8 a, u8 b);
extern "C" void func_006922D0(char* self) {
    CVector v(*(f32*)(self + 0x1A0), *(f32*)(self + 0x1A4), *(f32*)(self + 0x1A8));
    if (func_001F8300(&v, self + 0xC0)) {
        if (*(u8*)(self + 0x1AE) == 0) *(u8*)(self + 0x1AE) = 1;
    } else {
        if (*(u8*)(self + 0x1AE) == 1) *(u8*)(self + 0x1AE) = 0;
    }
    GimSonicCollision2_SendQuickStepQTE(self, *(u8*)(self + 0x1AC), *(u8*)(self + 0x1AE));
}
