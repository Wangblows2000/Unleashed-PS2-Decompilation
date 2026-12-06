#include "common.h"
class CVector { public: f32 x, y, z; CVector() {} virtual ~CVector() {} };
extern "C" void func_001F9760(CVector*, void*);
extern "C" f32 func_001F93B0(CVector*);
extern "C" f32 func_00516E00(f32);
extern "C" void func_002510B0(char* p, int flag, f32 v) {
    if (flag) {
        p[0xAA0] = 1;
        *(f32*)(p + 0xAA8) = v;
        CVector c;
        func_001F9760(&c, p + 0xB90);
        c.y = 0.0f;
        f32 l = func_001F93B0(&c);
        if (l > v * v) {
            f32 s = v / func_00516E00(l);
            *(f32*)(p + 0xB90) *= s;
            *(f32*)(p + 0xB98) *= s;
        }
        p[0x37E] = 0;
    } else {
        p[0xAA0] = 0;
    }
}
