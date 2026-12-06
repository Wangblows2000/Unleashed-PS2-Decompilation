#include "common.h"
extern "C" char D_007F0678[];
extern "C" char D_007F06F0[];
extern "C" char D_007F06E0[];
extern "C" char D_007F04C0[];
extern "C" char D_007F0988[];
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s, void* a, void* b) { func_002194A0(this, s, a, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a, void* b) : Bs(s, a, b) {} virtual void v0(); char pad[0x4]; };
extern "C" void func_003AAE40(char* self, void* p) {
    { CSDLIB_RCPtr_CSDLIB_CScene a(*(void**)(self + 0x86C), D_007F0678, p); CSDLIB_RCPtrAbs_Construct2(&a, 0); }
    { CSDLIB_RCPtr_CSDLIB_CScene a(*(void**)(self + 0x86C), D_007F06F0, p); CSDLIB_RCPtrAbs_Construct2(&a, 0); }
    { CSDLIB_RCPtr_CSDLIB_CScene a(*(void**)(self + 0x86C), D_007F06E0, p); CSDLIB_RCPtrAbs_Construct2(&a, 0); }
    { CSDLIB_RCPtr_CSDLIB_CScene a(*(void**)(self + 0x86C), D_007F04C0, p); CSDLIB_RCPtrAbs_Construct2(&a, 0); }
    { CSDLIB_RCPtr_CSDLIB_CScene a(*(void**)(self + 0x86C), D_007F0988, p); CSDLIB_RCPtrAbs_Construct2(&a, 0); }
}
