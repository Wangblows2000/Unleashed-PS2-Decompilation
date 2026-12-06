#include "common.h"
extern "C" int func_00217440(void* p);
extern "C" int func_002173B0(void* p, void* q);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s, void* a, void* b, int n) { func_002194A0(this, s, a, b, n); } };
class C_00850390 : public Bs { public: C_00850390(void* s, void* a, void* b, int n) : Bs(s, a, b, n) {} virtual void v0(); char pad[0x4]; };
extern "C" int func_0068E520(char* self, void* a1, int a2, void* a3, int a4) {
    if (func_00217440(*(void**)(self + 0x2C)) != 0) {
        if (func_002173B0(*(void**)(self + 0x2C), a1) != 0) {
            if (a3 != 0) {
                C_00850390 a(*(void**)(self + 0x2C), a1, a3, a4);
                CSDLIB_RCPtrAbs_Construct2(&a, 0);
            }
            return 1;
        }
        return 2;
    }
    return 0;
}
