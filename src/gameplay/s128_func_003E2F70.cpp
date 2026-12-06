#include "common.h"
extern "C" char D_007F4C28[];
extern "C" char D_007F4C38[];
extern "C" char D_007F4C48[];
extern "C" char D_007F4C58[];
extern "C" char D_007F4C68[];
extern "C" char D_007F4BC0[];
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s, void* a, void* b) { func_002194A0(this, s, a, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a, void* b) : Bs(s, a, b) {} virtual void v0(); char pad[0x4]; };
extern "C" void func_003432D0(int p);
extern "C" void func_003E2F70(char* self) {
    { CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x4FC, D_007F4C28, D_007F4BC0); CSDLIB_RCPtrAbs_Construct2(&a, 0); }
    { CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x4FC, D_007F4C38, D_007F4BC0); CSDLIB_RCPtrAbs_Construct2(&a, 0); }
    { CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x4FC, D_007F4C48, D_007F4BC0); CSDLIB_RCPtrAbs_Construct2(&a, 0); }
    { CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x4FC, D_007F4C58, D_007F4BC0); CSDLIB_RCPtrAbs_Construct2(&a, 0); }
    { CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x4FC, D_007F4C68, D_007F4BC0); CSDLIB_RCPtrAbs_Construct2(&a, 0); }
    func_003432D0(*(int*)(self + 0x31C));
    func_003432D0(*(int*)(self + 0x34C));
}
