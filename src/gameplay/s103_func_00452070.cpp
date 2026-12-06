#include "common.h"
extern "C" char D_007FB8F0[];
extern "C" char D_007FB900[];
extern "C" char D_007FB8B8[];
extern "C" void func_00681230(char*, char*, ...);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s, void* a) { func_002194A0(this, s, a, D_007FB8B8, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a) : Bs(s, a) {} virtual void v0(); char pad[0x4]; };
extern "C" void func_00452070(char* self) {
    unsigned i = 0;
    do {
        char buf[0x28];
        func_00681230(buf, D_007FB8F0, i + 1);
        if (i == 3) func_00681230(buf, D_007FB900, buf);
        CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x124, buf);
        CSDLIB_RCPtrAbs_Construct2(&a, 0);
        i++;
    } while (i < 4);
}
