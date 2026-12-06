#include "common.h"
extern "C" void* D_00803288[3];
extern "C" void* D_008032A0[3];
extern "C" void* D_008032D0[3];
extern "C" void* D_008032B8[3];
extern "C" char D_00803338[];
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
extern "C" void func_002178B0(void* p, void* a);
struct Bs { Bs(void* s, void* a, void* b, int n) { func_002194A0(this, s, a, b, n); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a, void* b, int n) : Bs(s, a, b, n) {} virtual void v0(); char pad[0x4]; };
extern "C" void func_004BEE40(char* self) {
    char* p = *(char**)(self + 0x50);
    if (p) {
        if (*(u8*)(p + 0x180)) {
            {
                CSDLIB_RCPtr_CSDLIB_CScene a(p + 0x724, D_00803288[0], D_00803338, 1);
                CSDLIB_RCPtrAbs_Construct2(&a, 0);
            }
            p = *(char**)(self + 0x50);
            {
                CSDLIB_RCPtr_CSDLIB_CScene b(p + 0x724, D_008032A0[0], D_00803338, 1);
                CSDLIB_RCPtrAbs_Construct2(&b, 0);
            }
            p = *(char**)(self + 0x50);
            if (*(u8*)(p + 0x182) == 1) {
                CSDLIB_RCPtr_CSDLIB_CScene c(p + 0x724, D_008032D0[0], D_00803338, 1);
                CSDLIB_RCPtrAbs_Construct2(&c, 0);
            }
            p = *(char**)(self + 0x50);
            func_002178B0(p + 0x724, D_008032B8[0]);
        }
    }
}
