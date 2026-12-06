#include "common.h"
extern "C" char D_007F0FF0[], D_007F0FD0[], D_007F1000[], D_007EFF88[];
struct P { char pad[0x1C4]; char m[1]; };
struct O { char pad[0x50]; P* p; };
extern "C" void func_00217920(void* a, void* b);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
extern "C" void func_002C5C30(int a, int b, int c, int d);
struct Bs { Bs(void* s, char* a, char* b) { func_002194A0(this, s, a, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, char* a, char* b) : Bs(s, a, b) {} virtual void v0(); char pad[0x4]; };
extern "C" void func_003B1F00(O* o) {
    func_00217920(o->p->m, D_007F0FF0);
    {
        CSDLIB_RCPtr_CSDLIB_CScene a(o->p->m, D_007F0FF0, D_007EFF88);
        CSDLIB_RCPtrAbs_Construct2(&a, 0);
    }
    {
        CSDLIB_RCPtr_CSDLIB_CScene b(o->p->m, D_007F0FD0, D_007F1000);
        CSDLIB_RCPtrAbs_Construct2(&b, 0);
    }
    func_002C5C30(0x1C04A9, 0x10, 1, 0);
}
