#include "common.h"
class CVector { public: f32 x, y, z; virtual ~CVector() {} };
extern "C" CVector func_000ED2F0(s32, void*);
extern "C" void func_000D7590(CVector*, s32, s32*);
extern "C" f32 func_003003E0(void* a, s32 b) {
    CVector r = func_000ED2F0(b, a);
    s32 v;
    func_000D7590(&r, 0, &v);
    return 0.0054931640625f * (f32)v;
}
