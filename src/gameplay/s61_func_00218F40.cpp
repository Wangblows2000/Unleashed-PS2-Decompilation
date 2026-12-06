#include "common.h"
extern "C" void CsdmProject_GetSceneByKey(void* d, void* s, int t);
extern "C" int func_00286520(void* p);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
extern "C" void func_00287870(void* d, void* s, void* t);
extern "C" void* func_002864C0(void* p);
extern "C" void* func_00282A30(void* p);
extern "C" u8 D_00850390[];
extern "C" u8 D_00850380[];
extern "C" u8 D_007C5300[];
struct Loc { void* vp; int p; };
extern "C" void* func_00218F40(void** self, int t, void* u) {
    if (*self) {
        Loc a;
        CsdmProject_GetSceneByKey(&a, *self, t);
        if (func_00286520(&a)) {
            Loc b;
            func_00287870(&b, func_002864C0(&a), u);
            if (func_00286520(&b)) {
                void* r = func_00282A30(func_002864C0(&b));
                b.vp = D_00850380;
                CSDLIB_RCPtrAbs_Construct2(&b, 0);
                a.vp = D_00850390;
                CSDLIB_RCPtrAbs_Construct2(&a, 0);
                return r;
            }
            b.vp = D_00850380;
            CSDLIB_RCPtrAbs_Construct2(&b, 0);
        }
        a.vp = D_00850390;
        CSDLIB_RCPtrAbs_Construct2(&a, 0);
    }
    return D_007C5300;
}
