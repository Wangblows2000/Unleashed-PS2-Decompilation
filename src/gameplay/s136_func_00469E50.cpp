#include "common.h"
extern "C" char D_007FCCF0[];
extern "C" char D_007FCD00[];
extern "C" f32 D_00765D50[];
extern "C" f32 D_00765D54[];
extern "C" f32 D_00765D58[];
extern "C" void* func_00364F90();
extern "C" int func_00367270(void*, int);
extern "C" int func_0046DA20(void*);
extern "C" void func_00681230(char*, char*, ...);
extern "C" void func_00217600(void*, void*, f32);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s, void* a, void* b) { func_002194A0(this, s, a, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a, void* b) : Bs(s, a, b) {} virtual void v0(); char pad[0x4]; };
extern "C" void func_00469E50(char* t) {
    if (func_00367270(func_00364F90(), 0)) {
        char buf[0x28];
        if (!(u8)func_0046DA20(t)) {
            func_00681230(buf, D_007FCCF0);
        } else {
            func_00681230(buf, D_007FCD00);
        }
        f32 af[3];
        af[0] = D_00765D50[0];
        af[1] = D_00765D54[0];
        af[2] = D_00765D58[0];
                if (*(int*)(t + 0x58) != 5) {
            int i = 0;
            char* s;
            goto test;
        body:
            {
                CSDLIB_RCPtr_CSDLIB_CScene a(t + 0x24C, s, buf);
                CSDLIB_RCPtrAbs_Construct2(&a, 0);
                func_00217600(t + 0x24C, s, 0.0f);
                i++;
            }
        test:
            s = ((char**)af)[i];
            if (s) goto body;
        }
    }
}
