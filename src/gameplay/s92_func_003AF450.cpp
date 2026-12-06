#include "common.h"
extern "C" char D_007F07C8[], D_007EFED8[], D_007F06B8[], D_007F0DE0[], D_007F0DF0[];
struct G { char pad[0x34]; int v; };
extern "C" G* D_00872F48;
struct P { char pad[0x86C]; void* q; };
struct O { char pad[0x50]; P* p; };
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
extern "C" void func_00217920(void* a, void* b);
extern "C" void func_00681230(void* b, void* f, int v);
extern "C" void func_00218D20(void* a, void* b, void* c, void* d);
struct Bs { Bs(void* s) { func_002194A0(this, s, D_007F07C8, D_007EFED8, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s) : Bs(s) {} virtual void v0(); char pad[0x4]; };
extern "C" void func_003AF450(O* o, int a, int b) {
    if (D_00872F48->v == 0) {
        {
            CSDLIB_RCPtr_CSDLIB_CScene c(o->p->q);
            CSDLIB_RCPtrAbs_Construct2(&c, 0);
        }
        func_00217920(o->p->q, D_007F07C8);
        char buf[0x28];
        func_00681230(buf, D_007F06B8, b);
        func_00218D20(o->p->q, D_007F07C8, D_007F0DE0, buf);
        func_00681230(buf, D_007F06B8, a);
        func_00218D20(o->p->q, D_007F07C8, D_007F0DF0, buf);
    }
}
