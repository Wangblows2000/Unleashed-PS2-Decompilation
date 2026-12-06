#include "common.h"
extern "C" char D_007F4EC0[];
extern "C" char D_007F4EF8[];
extern "C" void func_00681230(void*, char*, int);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
extern "C" void func_00217920(void*, void*);
extern "C" void func_003E5D80(void*);
struct Bs { Bs(void* s, void* a) { func_002194A0(this, s, a, D_007F4EF8, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a) : Bs(s, a) {} virtual void v0(); char pad[0x4]; };
extern "C" void func_003E6340(char* self) {
    for (u32 i = 0; i < 4; i++) {
        char buf[0x28];
        func_00681230(buf, D_007F4EC0, i + 1);
        CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x474, buf);
        CSDLIB_RCPtrAbs_Construct2(&a, 0);
        func_00217920(self + 0x474, buf);
    }
    func_003E5D80(self);
}
