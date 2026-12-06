#include "common.h"
extern "C" char D_007FA958[];
extern "C" char D_007FA8C8[];
extern "C" char D_007FA868[];
extern "C" char D_007FA878[];
extern "C" int D_0087F7C4[];
extern "C" int func_00217440(void* a, void* b, void* c);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
extern "C" void func_003432D0(void* p);
template<int N> struct Bs { Bs(void* s, void* a) { func_002194A0(this, s, a, D_007FA8C8, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs<0> { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a) : Bs<0>(s, a) {} virtual void v0(); char pad[0x4]; };
extern "C" void func_004443E0(char* self) {
    if (D_0087F7C4[0] == 0) {
        if (!func_00217440(self + 0x80C, D_007FA958, D_007FA8C8)) {
            CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x80C, D_007FA958);
            CSDLIB_RCPtrAbs_Construct2(&a, 0);
        }
    } else {
        if (!func_00217440(self + 0x80C, D_007FA868, D_007FA8C8)) {
            CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x80C, D_007FA868);
            CSDLIB_RCPtrAbs_Construct2(&a, 0);
        }
    }
    if (!func_00217440(self + 0x80C, D_007FA878, D_007FA8C8)) {
        CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x80C, D_007FA878);
        CSDLIB_RCPtrAbs_Construct2(&a, 0);
    }
    void* p = *(void**)(self + 0x31C);
    if (p) func_003432D0(p);
}
