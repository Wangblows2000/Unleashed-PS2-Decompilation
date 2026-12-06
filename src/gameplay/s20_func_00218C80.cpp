#include "common.h"
extern "C" void CsdmProject_GetSceneByKey(void* d, void* a, void* b);
extern "C" void* func_002864C0(void* p);
extern "C" void func_00287870(void* d, void* a, void* b);
extern "C" void* func_00282780(void* p);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
extern "C" u8 D_00850390[];
extern "C" u8 D_00850380[];
struct L { void* vp; char pad[4]; };
extern "C" void* func_00218C80(void** self, void* x, void* y) {
    L a; L b;
    CsdmProject_GetSceneByKey(&a, *self, x);
    func_00287870(&b, func_002864C0(&a), y);
    void* r = func_00282780(func_002864C0(&b));
    b.vp = D_00850380;
    CSDLIB_RCPtrAbs_Construct2(&b, 0);
    a.vp = D_00850390;
    CSDLIB_RCPtrAbs_Construct2(&a, 0);
    return r;
}
