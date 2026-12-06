#include "common.h"
extern "C" void CsdmProject_GetSceneByKey(void* d, void* s, int t);
extern "C" int func_00286520(void* p);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
extern "C" void func_002851E0(void* d, void* s);
extern "C" u8 D_00850390[];
extern "C" u8 D_0084A120[];
struct Loc { void* vp; int p; };
class Obj { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(void*); };
extern "C" Obj* func_002864C0(void* p);
extern "C" void func_00218530(void** self, int t) {
    if (*self) {
        Loc a;
        CsdmProject_GetSceneByKey(&a, *self, t);
        if (!func_00286520(&a)) {
            a.vp = D_00850390;
            CSDLIB_RCPtrAbs_Construct2(&a, 0);
            return;
        }
        Loc b;
        func_002851E0(&b, *self);
        func_002864C0(&a)->v7(&b);
        b.vp = D_0084A120;
        CSDLIB_RCPtrAbs_Construct2(&b, 0);
        a.vp = D_00850390;
        CSDLIB_RCPtrAbs_Construct2(&a, 0);
    }
}
