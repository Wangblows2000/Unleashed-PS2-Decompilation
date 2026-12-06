#include "common.h"
extern "C" char D_007F4EC0[];
extern "C" char D_007F4EB0[];
extern "C" char D_007F4DF0[];
extern "C" char D_007F4BF0[];
extern "C" void func_00681230(void* d, void* f, int n);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s, void* a, void* b) { func_002194A0(this, s, a, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a, void* b) : Bs(s, a, b) {} virtual void v0(); char pad[0x4]; };
struct Fl { unsigned char f : 1; unsigned char a : 7; };
extern "C" void func_003E7450(char* self) {
    int k = *(int*)(self + 0x8FC);
    if (k >= 0) {
        char buf[0x20];
        switch (*(int*)(self + 0x194)) {
        case 1:
            {
                func_00681230(buf, D_007F4EC0, k + 1);
                CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x474, buf, D_007F4BF0);
                CSDLIB_RCPtrAbs_Construct2(&a, 0);
            }
            {
                func_00681230(buf, D_007F4EB0, *(int*)(self + 0x8FC) + 1);
                CSDLIB_RCPtr_CSDLIB_CScene b(self + 0x474, buf, D_007F4BF0);
                CSDLIB_RCPtrAbs_Construct2(&b, 0);
            }
            ((Fl*)(self + 0x8D8))->f = 1;
            break;
        case 2:
            {
                func_00681230(buf, D_007F4DF0, k + 1);
                CSDLIB_RCPtr_CSDLIB_CScene c(self + 0x474, buf, D_007F4BF0);
                CSDLIB_RCPtrAbs_Construct2(&c, 0);
            }
            ((Fl*)(self + 0x8D8))->f = 1;
            break;
        }
    }
}
