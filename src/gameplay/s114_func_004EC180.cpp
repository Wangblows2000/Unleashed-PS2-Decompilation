#include "common.h"
extern "C" u8 D_00814410[];
extern "C" u8 D_00814420[];
extern "C" u8 D_00814920[];
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
extern "C" void func_00217920(void*, void*);
struct Bs { Bs(void* s, void* a) { func_002194A0(this, s, a, D_00814920, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a) : Bs(s, a) {} virtual void v0(); char pad[0x4]; };
class O;
typedef void (O::*PM)();
extern PM D_00767E60;
class O { public: char pad[0x6B0]; char sub[8]; char pad2[0x7B8 - 0x6B8]; PM pm; };
extern "C" void func_004EC180(O* o) {
    char* s = o->sub;
    func_00217920(s, D_00814410);
    CSDLIB_RCPtr_CSDLIB_CScene a(s, D_00814410);
    CSDLIB_RCPtrAbs_Construct2(&a, 0);
    func_00217920(s, D_00814420);
    CSDLIB_RCPtr_CSDLIB_CScene b(s, D_00814420);
    CSDLIB_RCPtrAbs_Construct2(&b, 0);
    o->pm = D_00767E60;
    if (o->pm) (o->*(o->pm))();
}
