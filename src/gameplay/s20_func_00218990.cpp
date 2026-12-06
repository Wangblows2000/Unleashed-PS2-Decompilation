#include "common.h"
extern "C" void CsdmProject_GetSceneByKey(void* d, void* a, void* b);
extern "C" int func_00286520(void* p);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
extern "C" u8 D_00850390[];
struct L { void* vp; char pad[4]; };
extern "C" int func_00218990(void** self, void* x) {
    if (!*self) return 0;
    L a;
    CsdmProject_GetSceneByKey(&a, *self, x);
    if (!func_00286520(&a)) {
        a.vp = D_00850390;
        CSDLIB_RCPtrAbs_Construct2(&a, 0);
        return 0;
    }
    a.vp = D_00850390;
    CSDLIB_RCPtrAbs_Construct2(&a, 0);
    return 1;
}
