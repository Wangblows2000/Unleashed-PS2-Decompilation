#include "common.h"
extern "C" char D_007F0C78[], D_007F0C88[], D_007F0C98[], D_007F0CA8[], D_007EFED8[];
struct P { char pad[0x1C4]; char m[1]; };
struct O { char pad[0x50]; P* p; };
extern "C" void func_003B2060(P* p);
extern "C" void func_00217920(void* a, void* b);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s, char* a) { func_002194A0(this, s, a, D_007EFED8, 1); } };
class C_00850390 : public Bs { public: C_00850390(void* s, char* a) : Bs(s, a) {} virtual void v0(); char pad[0x4]; };
extern "C" void func_003B1E40(O* o, unsigned i) {
    char* arr[5] = { D_007F0C78, D_007F0C88, D_007F0C98, D_007F0CA8, 0 };
    if (i < 4) {
        func_003B2060(o->p);
        char* s = arr[i];
        func_00217920(o->p->m, s);
        C_00850390 a(o->p->m, s);
        CSDLIB_RCPtrAbs_Construct2(&a, 0);
    }
}
