#include "common.h"
struct S135Obj { char pad[0x124]; char m[0x48]; };
extern "C" char D_007FB978[];
extern "C" char D_007FB8B0[];
extern "C" void func_00681230(void*, void*, s32);
extern "C" void func_00217920(void*, void*);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
extern "C" void* func_0047D8A0();
extern "C" s32 func_0047DB40(void*);
extern "C" void func_00455F30(void*, void*, s32);
struct Bs { Bs(void* s, void* a) { func_002194A0(this, s, a, D_007FB8B0, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a) : Bs(s, a) {} virtual void v0(); char pad[0x4]; };
extern "C" void func_00452920(S135Obj* self) {
    u32 i;
    u32 j;
    u8 b;
    for (i = 0; i < 2; i++) {
        char buf[0x20];
        func_00681230(buf, D_007FB978, i + 1);
        func_00217920(self->m, buf);
        CSDLIB_RCPtr_CSDLIB_CScene a(self->m, buf);
        CSDLIB_RCPtrAbs_Construct2(&a, 0);
    }
    b = !(bool)func_0047DB40(func_0047D8A0());
    for (j = 0; j < 2; j++) {
        char buf2[0x20];
        func_00681230(buf2, D_007FB978, j + 1);
        if (j == b) {
            func_00455F30(self, buf2, 1);
        } else {
            func_00455F30(self, buf2, 0);
        }
    }
}
