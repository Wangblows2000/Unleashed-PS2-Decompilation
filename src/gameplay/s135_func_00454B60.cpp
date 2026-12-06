#include "common.h"
struct S135Obj { char pad[0x124]; char m[0x50]; s32 f174; char pad2[4]; s32 f17C; };
extern "C" char D_007FB908[];
extern "C" char D_007FB918[];
extern "C" char D_007FB968[];
extern "C" char D_007FB978[];
extern "C" char D_007FB928[];
extern "C" char D_007FB938[];
extern "C" char D_007FB9A0[];
extern "C" char D_007FB9B8[];
extern "C" char D_007FB998[];
extern "C" s32 func_00217440(void*, void*, void*);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
extern "C" void func_00681230(void*, char*, s32);
struct Bs { Bs(void* s, void* a, void* b) { func_002194A0(this, s, a, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a, void* b) : Bs(s, a, b) {} virtual void v0(); char pad[0x4]; };
extern "C" void func_00454B60(S135Obj* self) {
    char buf[0x20];
    s32 t1[7] = {6, 2, 3, 2, 3, 3, 2};
    u32 s1;
    u32 s0;
    s32 idx = self->f174;
    if (idx < 0) s0 = -1; else if ((u32)idx < 7) s0 = t1[idx]; else s0 = -1;
    if ((s32)s0 >= 0) {
        for (s1 = 0; s1 < s0; s1++) {
            char* t2[7] = {D_007FB908, D_007FB918, D_007FB968, D_007FB978, D_007FB928, D_007FB938, D_007FB978};
            if (self->f174 >= 0) func_00681230(buf, t2[self->f174], s1 + 1);
            if (s1 == self->f17C) {
                if (!func_00217440(self->m, buf, D_007FB9A0)) {
                    CSDLIB_RCPtr_CSDLIB_CScene a(self->m, buf, D_007FB9B8);
                    CSDLIB_RCPtrAbs_Construct2(&a, 0);
                }
            } else {
                CSDLIB_RCPtr_CSDLIB_CScene b(self->m, buf, D_007FB998);
                CSDLIB_RCPtrAbs_Construct2(&b, 0);
            }
        }
    }
}
