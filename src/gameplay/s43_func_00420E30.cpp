#include "common.h"
extern "C" char D_007F8678[];
extern "C" char D_007F8680[];
extern "C" int func_001659E0(void* p);
extern "C" void BasicString_AssignCStr(void* p, void* s);
extern "C" void func_002194A0(void* d, int a, void* b, void* c, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(int a, void* b) { func_002194A0(this, a, b, D_007F8680, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(int a, void* b) : Bs(a, b) {} virtual void v0(); char pad[0x4]; };
extern "C" void func_00420E30(char* self) {
    if (func_001659E0(self + 0x44)) {
        BasicString_AssignCStr(self + 0x44, D_007F8678);
        CSDLIB_RCPtr_CSDLIB_CScene a(*(int*)(self + 0x10), (*(unsigned*)(self + 0x14) & 1) ? *(void**)(self + 0x1C) : (void*)(self + 0x15));
        CSDLIB_RCPtrAbs_Construct2(&a, 0);
    }
}
