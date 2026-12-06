#include "common.h"
extern "C" char D_007F0688[];
extern "C" char D_007F0698[];
extern "C" char D_007F06A8[];
extern "C" char* D_00872F48;
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int k);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
extern "C" void func_003AC430(void* a);
struct T0 {}; struct T1 {};
struct Bs { Bs(void* s, T0*) { func_002194A0(this, s, D_007F0688, D_007F0698, 1); } Bs(void* s, T1*) { func_002194A0(this, s, D_007F0688, D_007F06A8, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, T0* t) : Bs(s, t) {} CSDLIB_RCPtr_CSDLIB_CScene(void* s, T1* t) : Bs(s, t) {} virtual void v0(); char pad[0x4]; };
extern "C" void func_003A64E0(char* self) {
    int v = *(int*)(D_00872F48 + 0x164) - 1;
    if (*(int*)(self + 0xA54) < v) {
        CSDLIB_RCPtr_CSDLIB_CScene a(*(void**)(self + 0x86C), (T0*)0);
        CSDLIB_RCPtrAbs_Construct2(&a, 0);
    } else if (v < 0) {
        func_003AC430(self);
        self[0xA45] = 0;
    } else {
        CSDLIB_RCPtr_CSDLIB_CScene b(*(void**)(self + 0x86C), (T1*)0);
        CSDLIB_RCPtrAbs_Construct2(&b, 0);
    }
}
