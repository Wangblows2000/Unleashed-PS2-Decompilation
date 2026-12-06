#include "common.h"
extern "C" char D_007FCC68[];
extern "C" char D_007FCC70[];
extern "C" char D_007FCBA8[];
extern "C" void* func_00364F90();
extern "C" int func_00367270(void*, int);
extern "C" void func_00367100(void*, int, int);
extern "C" void func_002C5C30(int, int, int, int);
extern "C" void func_00681230(char*, char*, char*, ...);
extern "C" void func_00217920(void*, void*);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s, void* a, void* b) { func_002194A0(this, s, a, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a, void* b) : Bs(s, a, b) {} virtual void v0(); char pad[0x4]; };
extern "C" void func_00468A30(char* t) {
    unsigned i = 0;
    do {
        int k = i + 3;
        if (func_00367270(func_00364F90(), k) == 2) {
            func_00367100(func_00364F90(), k, 3);
        }
        if (func_00367270(func_00364F90(), k) == 3) {
            char buf[0x28];
            func_002C5C30(0x2704A9, 0x10, 1, 0);
            func_00681230(buf, D_007FCC68, D_007FCC70, i + 0x41);
            func_00217920(t + 0x24C, buf);
            CSDLIB_RCPtr_CSDLIB_CScene a(t + 0x24C, buf, D_007FCBA8);
            CSDLIB_RCPtrAbs_Construct2(&a, 0);
        }
        i++;
    } while (i < 6);
}
