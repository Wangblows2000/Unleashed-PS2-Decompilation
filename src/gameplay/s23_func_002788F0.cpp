#include "common.h"
class CVector { public: f32 x, y, z; virtual ~CVector() {} };
extern "C" CVector func_002791F0(void*);
extern "C" u8 func_002AED80(int, f32, f32, CVector*);
extern "C" u8 func_002788F0(char* self, f32 a, f32 b) {
    if (*(int*)(self + 0xD8)) {
        CVector t = func_002791F0(self);
        t.y = *(f32*)(self + 0x524);
        return func_002AED80(*(int*)(self + 0xD8), a, b, &t);
    }
    return 0;
}
