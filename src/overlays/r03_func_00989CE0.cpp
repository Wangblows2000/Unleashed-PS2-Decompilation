#include "common.h"
class CVector_MORAY { public: f32 x, y, z; virtual ~CVector_MORAY() {} };
extern "C" CVector_MORAY func_00985B10(char* a, char* b);
extern "C" f32 func_001F93A0(CVector_MORAY* v);
extern "C" f32 func_0098CBE0(char* self);
extern "C" f32 func_0098CD00(char* self);
extern "C" bool func_00989CE0(char* self) {
    bool r;
    if (*(s32*)(self + 0xC80) == 1) return true;
    switch (*(s32*)(self + 0xD08)) {
    case 0: {
        CVector_MORAY v = func_00985B10(self + 0xD30, self + 0xD20);
        v.y = 0.0f;
        func_001F93A0(&v);
        if (func_001F93A0(&v) >= 15.0f) return true;
        return false;
    }
    case 1: {
        CVector_MORAY v = func_00985B10(self + 0xD30, self + 0xD20);
        v.y = 0.0f;
        f32 l = func_001F93A0(&v);
        if (l >= func_0098CBE0(self)) return true;
        return false;
    }
    case 2:
        r = *(f32*)(self + 0xA84) >= func_0098CD00(self);
        return r;
    default:
        return false;
    }
    return r;
}
