#include "common.h"
extern "C" void func_00217920(void* p);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, void* c);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s, void* a, void* b, void* c) { func_002194A0(this, s, a, b, c); } };
class C_00850390 : public Bs { public: C_00850390(void* s, void* a, void* b, void* c) : Bs(s, a, b, c) {} virtual void v0(); char pad[4]; };
extern "C" s32 func_0068E490(char* self, void* a, void* b, void* c) {
    if (*(void**)(self + 0x2C) != 0) {
        func_00217920(*(void**)(self + 0x2C));
        C_00850390 o(*(void**)(self + 0x2C), a, b, c);
        CSDLIB_RCPtrAbs_Construct2(&o, 0);
    }
    return 1;
}
