#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_000ED2F0(s32, void*);
extern "C" void func_000D7590(C_0084A2C0*, s32, s32*);
extern "C" f32 func_003003E0(void* a, s32 b) {
    C_0084A2C0 r = func_000ED2F0(b, a);
    s32 v;
    func_000D7590(&r, 0, &v);
    return 0.0054931640625f * (f32)v;
}
