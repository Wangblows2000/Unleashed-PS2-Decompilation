#include "common.h"
extern "C" void CsdmProject_GetSceneByKey(void* d, void* a, void* b);
extern "C" int func_00286520(void* p);
extern "C" void* func_002864C0(void* p);
extern "C" void func_00287EE0(void* p, f32 a, f32 b);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
extern "C" u8 D_00850390[];
struct L { void* vp; char pad[4]; };
extern "C" void func_00219160(void** self, void* x, f32 p, f32 q) {
    if (*self) {
        L a;
        CsdmProject_GetSceneByKey(&a, *self, x);
        if (func_00286520(&a)) func_00287EE0(func_002864C0(&a), p, q);
        a.vp = D_00850390;
        CSDLIB_RCPtrAbs_Construct2(&a, 0);
    }
}
