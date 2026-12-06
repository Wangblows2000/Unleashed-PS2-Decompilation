#include "common.h"
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
extern "C" s32 func_001F8410();
extern "C" f32 func_003FE600(void* s);
extern "C" CVector func_003FE440(void* s);
extern "C" CVector func_003FE500(void* s);
extern "C" CVector func_0016F6D0(f32 f, const CVector& v);
extern "C" CVector func_000DB420(const CVector& a, const CVector& b);
extern "C" void func_003FDCF0(char* self) {
    if (func_001F8410()) {
        *(f32*)(self + 0x228) = func_003FE600(self);
        func_000DB420(*(CVector*)(self + 0x230), func_0016F6D0(*(f32*)(self + 0x228), func_003FE440(self)));
        func_000DB420(*(CVector*)(self + 0x240), func_0016F6D0(*(f32*)(self + 0x228), func_003FE500(self)));
    } else {
        *(f32*)(self + 0x228) = 1.0f;
        func_000DB420(*(CVector*)(self + 0x230), func_003FE440(self));
        func_000DB420(*(CVector*)(self + 0x240), func_003FE500(self));
    }
}
