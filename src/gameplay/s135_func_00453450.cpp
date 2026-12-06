#include "common.h"
struct S135Obj { char pad[0x124]; char m[0x48]; u8 f16C_0 : 1; char pad2[7]; s32 f174; };
extern "C" char D_007FB8A0[];
extern "C" char D_007FB8B0[];
extern "C" char D_007FB998[];
extern "C" char D_007FB8F0[];
extern "C" char D_007FB900[];
extern "C" void func_00453060();
extern "C" void func_00452C90(void*);
extern "C" s32 func_002173B0(void*, void*);
extern "C" s32 func_00217440(void*, void*, void*);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
extern "C" void func_00454CF0(void*);
extern "C" void func_00681230(void*, void*, s32);
extern "C" void func_00453560(void*, void*);
struct Bs { Bs(void* s) { func_002194A0(this, s, D_007FB8A0, D_007FB998, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s) : Bs(s) {} virtual void v0(); char pad[0x4]; };
extern "C" void func_00453450(S135Obj* self) {
    if (!self->f16C_0) {
        func_00453060();
        func_00452C90(self);
        if (func_002173B0(self->m, D_007FB8A0)) {
            if (func_00217440(self->m, D_007FB8A0, D_007FB8B0)) {
                CSDLIB_RCPtr_CSDLIB_CScene a(self->m);
                CSDLIB_RCPtrAbs_Construct2(&a, 0);
                func_00454CF0(self);
            }
        }
        s32 i = self->f174;
        if (i >= 0) {
            char buf[0x28];
            func_00681230(buf, D_007FB8F0, i + 1);
            if (i == 3) {
                func_00681230(buf, D_007FB900, (s32)buf);
            }
            func_00453560(self, buf);
        }
    }
}
