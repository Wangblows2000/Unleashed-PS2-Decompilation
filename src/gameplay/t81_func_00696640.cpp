#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
typedef C_0084A2C0 V;
struct O { u8 p0[0x14]; f32 f14; u8 b18; };
extern "C" {
void* func_00168CE0(O* o);
s32 func_0016E230(void* p);
s32 func_0016E260(void* p);
void func_0016E2C0(void* p, s32 n);
s32 func_00182E50(void* p);
s32 func_001856C0(void* p, s32 n);
f32* func_0016EF40(void* p);
void func_001856D0(void* p, s32 n);
}
extern "C" V func_00183720(void* p);
extern "C" f32 func_001F93A0(const V& v);
extern "C" s32 func_00696640(O* o) {
    void* p = func_00168CE0(o);
    if (o->b18 && func_0016E230(p) == 0x18 && func_0016E260(p)) {
        func_0016E2C0(p, 1);
        o->b18 = 0;
    }
    if (func_00182E50(p) && !func_001856C0(p, 0x4B)) {
        o->f14 = o->f14 - *func_0016EF40(p);
        if (o->f14 <= 0.0f) {
            o->f14 = 0.0f;
            f32 len = func_001F93A0(func_00183720(p));
            if (len < 0.1f) func_001856D0(p, 0x4B);
        }
        func_001856D0(p, 0x48);
    }
    return 1;
}
