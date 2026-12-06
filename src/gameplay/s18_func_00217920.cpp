#include "common.h"
extern "C" u8 D_00850390[];
extern "C" void CsdmProject_GetSceneByKey(void*, void*, void*);
extern "C" s32 func_00286520(void*);
extern "C" void* func_002864C0(void*);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void*, s32);
struct L { void* vp; char pad[4]; };
struct O { void* h; };
extern "C" void func_00287DA0(void*, s32);
extern "C" void func_00217920(O* o, void* b) {
    if (o->h) {
        L l;
        CsdmProject_GetSceneByKey(&l, o->h, b);
        if (func_00286520(&l)) {
            func_00287DA0(func_002864C0(&l), 0);
        }
        l.vp = D_00850390;
        CSDLIB_RCPtrAbs_Construct2(&l, 0);
    }
}
