#include "common.h"
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
extern "C" CVector func_002791F0(void*);
extern "C" u8 func_002AEBD0(int, f32, CVector*);
extern "C" u8 func_00278880(char* self, f32 f) {
    if (*(int*)(self + 0xD8)) {
        CVector t = func_002791F0(self);
        return func_002AEBD0(*(int*)(self + 0xD8), f, &t);
    }
    return 0;
}
