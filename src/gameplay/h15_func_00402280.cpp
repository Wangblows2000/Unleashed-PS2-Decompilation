#include "common.h"
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
extern "C" CVector func_001F9D00(void*);
extern "C" s32 func_001F81F0(CVector*, f32);
extern "C" void func_00402280(u8* self) {
    s32 r;
    {
        CVector tmp = func_001F9D00(self + 0xC0);
        r = func_001F81F0(&tmp, *(f32*)(self + 0x228));
    }
    if (r == 0) {
        self[0x221] = 0;
        self[0x222] = 0;
    }
}
