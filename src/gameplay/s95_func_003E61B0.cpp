#include "common.h"
extern "C" char D_007F4EC0[];
extern "C" char D_007F4DF0[];
extern "C" char D_007F4ED0[];
extern "C" char D_007F4EE8[];
extern "C" void func_00681230(void* d, void* f, int n);
extern "C" void func_00217920(void* a, void* b);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
extern "C" void func_003E5D80(void* self);
struct Bs { Bs(void* s, void* nm, void* a) { func_002194A0(this, s, nm, a, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* nm, void* a) : Bs(s, nm, a) {} virtual void v0(); char pad[0x4]; };
extern "C" void func_003E61B0(char* self) {
    u32 i = 0;
    do {
        char buf[0x20];
        func_00681230(buf, D_007F4EC0, i + 1);
        {
            CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x474, buf, D_007F4ED0);
            CSDLIB_RCPtrAbs_Construct2(&a, 0);
        }
        func_00217920(self + 0x474, buf);
        i++;
    } while (i < 4);
    i = 0;
    do {
        char buf[0x20];
        func_00681230(buf, D_007F4DF0, i + 1);
        {
            CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x474, buf, D_007F4EE8);
            CSDLIB_RCPtrAbs_Construct2(&a, 0);
        }
        func_00217920(self + 0x474, buf);
        i++;
    } while (i < 8);
    func_003E5D80(self);
}
