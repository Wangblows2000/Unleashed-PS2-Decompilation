#include "common.h"
extern "C" void func_001F9760(void* d, void* s);
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0(void* s) { func_001F9760(this, s); } virtual ~C_0084A2C0() {} };
extern "C" void func_002260A0(f32* o, f32* src, void* a2, f32* pf, int flag, f32 y) {
    C_0084A2C0 v(a2);
    if (flag) v.y = 0.0f;
    o[0] = *pf;
    o[1] = y;
    o[2] = v.x;
    o[3] = v.y;
    o[4] = v.z;
    o[8] = src[8];
    o[9] = src[9];
    o[10] = src[10];
    o[5] = src[5];
    o[6] = src[6];
    o[7] = src[7];
}
