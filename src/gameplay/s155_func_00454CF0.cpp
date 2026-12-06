#include "common.h"
extern "C" char D_007FB8F0[];
extern "C" char D_007FB900[];
extern "C" char D_007FB9B8[];
extern "C" char D_007FB998[];
extern "C" char D_007FB9A8[];
extern "C" void func_00681230(void* o, void* a, ...);
extern "C" int func_00217440(void* a, void* b, void* c);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s, void* a, void* b, int n) { func_002194A0(this, s, a, b, n); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a, void* b, int n = 1) : Bs(s, a, b, n) {} virtual void v0(); char pad[0x4]; };
extern "C" void func_00454CF0(char* self) {
    char buf[0x28];
    unsigned i = 0;
    do {
        func_00681230(buf, D_007FB8F0, i + 1);
        if (i == 3) func_00681230(buf, D_007FB900, buf);
        if (*(int*)(self + 0x180) != 1) {
            if (i == *(unsigned*)(self + 0x174)) {
                CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x124, buf, D_007FB9B8);
                CSDLIB_RCPtrAbs_Construct2(&a, 0);
            } else {
                CSDLIB_RCPtr_CSDLIB_CScene b(self + 0x124, buf, D_007FB998);
                CSDLIB_RCPtrAbs_Construct2(&b, 0);
            }
        } else if (i == *(unsigned*)(self + 0x174)) {
            if (!func_00217440(self + 0x124, buf, D_007FB9A8)) {
                CSDLIB_RCPtr_CSDLIB_CScene c(self + 0x124, buf, D_007FB9A8, 3);
                CSDLIB_RCPtrAbs_Construct2(&c, 0);
            }
        } else if (i == *(unsigned*)(self + 0x170)) {
            CSDLIB_RCPtr_CSDLIB_CScene e(self + 0x124, buf, D_007FB9B8);
            CSDLIB_RCPtrAbs_Construct2(&e, 0);
        } else {
            CSDLIB_RCPtr_CSDLIB_CScene d(self + 0x124, buf, D_007FB998);
            CSDLIB_RCPtrAbs_Construct2(&d, 0);
        }
        i++;
    } while (i < 4);
}
