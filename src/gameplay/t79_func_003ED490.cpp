#include "common.h"
extern "C" void func_001F94C0(void* v);
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0() { func_001F94C0(this); } virtual ~C_0084A2C0() {} };
extern "C" s32 func_003613B0(void* a, void* b, C_0084A2C0* v, s32* n1, s32* n2);
struct R { s32 hit; f32 x; f32 z; s32 mC; s32 m10; s32 m14; };
extern "C" void func_003ED490(R* r, void* a, void* b) {
    C_0084A2C0 v;
    s32 n1 = 0;
    s32 n2 = 0;
    s32 res = func_003613B0(a, b, &v, &n1, &n2);
    if (n1 > 0) {
        r->hit = 1;
        r->x = v.x;
        r->z = v.z;
    } else {
        r->hit = 0;
        r->x = 0.0f;
        r->z = 0.0f;
    }
    if (n2 > 0) {
        r->m10 = 1;
    } else if (res == 0 && n1 >= 3) {
        r->m10 = 1;
    } else if (r->m14 == 1) {
        r->m10 = 1;
    } else {
        r->m10 = 0;
    }
    r->m14 = 0;
}
