#include "common.h"
extern "C" void func_00284BA0(void* d, void* a, void* b);
extern "C" s32 func_00286520(void* p);
extern "C" void CsdmSceneList_InsertNode(void* out, void* a, void* b, void* c);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, s32 f);
extern "C" u8 D_00850390[];
struct Bs { void* pad[2]; Bs(void* a, void* b) { func_00284BA0(this, a, b); } };
extern "C" void func_00284350(char* a, void* b) {
    Bs l(a, b);
    if (func_00286520(&l)) {
        s32 out;
        void* t = a + 0x40;
        CsdmSceneList_InsertNode(&out, a + 0x3C, &t, &l);
    }
    l.pad[0] = D_00850390;
    CSDLIB_RCPtrAbs_Construct2(&l, 0);
}
