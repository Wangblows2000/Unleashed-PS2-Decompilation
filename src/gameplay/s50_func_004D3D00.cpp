#include "common.h"
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
extern "C" void* func_001090D0(void* p, s32 n);
extern "C" CVector func_00215030(void* p);
extern "C" f32 func_001F93A0(void* p);
extern "C" void func_004D4200(void* p, s32 n);
extern "C" void func_004D3D00(void* self) {
    CVector t = func_00215030(func_001090D0(self, 0));
    if (func_001F93A0(&t) <= 0.5f) {
        func_004D4200(self, 0);
    } else {
        func_004D4200(self, 1);
    }
}
