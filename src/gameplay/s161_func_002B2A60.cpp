#include "common.h"
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
extern "C" CVector func_000ED2F0(void* a, void* b);
extern "C" void func_000D7590(CVector* t, s32 z, s32* out);
extern "C" f32 func_002B2A60(void* a, void* b) {
    s32 v;
    CVector t = func_000ED2F0(b, a);
    func_000D7590(&t, 0, &v);
    return 0.0054931640625f * (f32)v;
}
