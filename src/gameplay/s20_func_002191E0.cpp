#include "common.h"
extern "C" void CsdmProject_GetSceneByKey(void* d, void* a, void* b);
extern "C" void func_000D1620(void* p, f32 a, f32 b, f32 c, f32 d);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
extern "C" u8 D_00850390[];
struct L { void* vp; char pad[4]; };
extern "C" void func_002191E0(void** self, void* x, f32 p, f32 q, f32 r, f32 s) {
    if (*self) {
        L a;
        CsdmProject_GetSceneByKey(&a, *self, x);
        func_000D1620(&a, p, q, r, s);
        a.vp = D_00850390;
        CSDLIB_RCPtrAbs_Construct2(&a, 0);
    }
}
