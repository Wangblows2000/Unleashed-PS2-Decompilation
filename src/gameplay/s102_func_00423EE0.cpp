#include "common.h"
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
extern "C" void func_00217920(void* a, void* b);
extern "C" char D_007F8708[];
extern "C" char D_007F8780[];
extern "C" char D_007F87B0[];
struct In { char pad[0x68]; void* q; };
struct T { char pad[0x18]; In* in; };
struct Bs { Bs(void* s, void* a, void* b) { func_002194A0(this, s, a, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a, void* b) : Bs(s, a, b) {} virtual void v0(); char pad[4]; };
extern "C" void func_00423EE0(T* t) {
    void* a[6] = { (void*)0x7F8760, (void*)0x7F8780, (void*)0x7F8710, (void*)0x7F8730, (void*)0x7F8720, 0 };
    int i = 0;
    void* s;
    goto test;
body:
    {
        CSDLIB_RCPtr_CSDLIB_CScene x(t->in->q, s, D_007F8708);
        CSDLIB_RCPtrAbs_Construct2(&x, 0);
    }
    func_00217920(t->in->q, s);
    i++;
test:
    s = a[i];
    if (s) goto body;
    {
        CSDLIB_RCPtr_CSDLIB_CScene y(t->in->q, D_007F8780, D_007F87B0);
        CSDLIB_RCPtrAbs_Construct2(&y, 0);
    }
}
