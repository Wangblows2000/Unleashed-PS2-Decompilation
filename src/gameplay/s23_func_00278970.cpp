#include "common.h"
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
extern "C" CVector func_002791F0(void*);
extern "C" u8 func_002AEE70(int, f32, f32, f32, CVector*);
extern "C" u8 func_00278970(char* self, f32 a, f32 b, f32 c) {
    if (*(int*)(self + 0xD8)) {
        CVector t = func_002791F0(self);
        return func_002AEE70(*(int*)(self + 0xD8), a, c, b, &t);
    }
    return 0;
}
