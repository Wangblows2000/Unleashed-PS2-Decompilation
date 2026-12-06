#include "common.h"
class CVector { public: f32 x, y, z; virtual ~CVector() {} };
extern "C" CVector func_001F9D00(void* a);
extern "C" CVector func_000ED2F0(const CVector& a, const CVector& b);
extern "C" f32 func_001F93A0(const CVector& a);
extern "C" void func_00397410(char* t) {
    CVector c = func_000ED2F0(func_001F9D00(t + 0x1F0), func_001F9D00(t + 0xC0));
    if (!(func_001F93A0(c) < *(f32*)(t + 0x1A4))) *(u8*)(t + 0x271) += 1;
}
