#include "common.h"
extern "C" char D_007FCDD0[];
extern "C" char D_007FCC68[];
extern "C" char D_007FCC78[];
extern "C" char D_007FCC80[];
extern u8 D_00872370;
extern "C" void* func_00364F90();
extern "C" int func_00367270(void*, int);
extern "C" int func_0046DA20(void*);
extern "C" void func_00681230(char*, char*, char*, ...);
extern "C" void func_003AEBB0(void*);
extern "C" void func_00445C80(void*);
extern "C" void* func_0043CDC0();
extern "C" void func_0043CDD0(void*);
extern "C" void func_0043CE50(void*);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s, void* a, void* b) { func_002194A0(this, s, a, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a, void* b) : Bs(s, a, b) {} virtual void v0(); char pad[0x4]; };
struct Obj {
    char pad0[0x2C];
    u8 f0:1, f1:1, f2:1, f3:1, f4:1, f5:1, f6:1, f7:1;
    char pad1[0x8D8 - 0x2D];
    u8 g0:1, g1:1, g2:1, g3:1, g4:1, g5:1, g6:1, g7:1;
};
extern "C" void func_0046AF60(Obj* t) {
    int s = *(int*)((char*)t + 0x54);
    if (s < 0) s = -1;
    if (s >= 0) {
        if (func_00367270(func_00364F90(), s + 3)) {
            char buf[0x28];
            if (!(u8)func_0046DA20(t)) {
                func_00681230(buf, D_007FCC68, D_007FCC78, s + 0x41);
            } else {
                func_00681230(buf, D_007FCC68, D_007FCC80, s + 0x41);
            }
            t->f2 = 1;
            t->g1 = 1;
            CSDLIB_RCPtr_CSDLIB_CScene a((char*)t + 0x24C, buf, D_007FCDD0);
            CSDLIB_RCPtrAbs_Construct2(&a, 0);
            func_00445C80(t);
            func_003AEBB0(t);
            if (D_00872370) {
                func_0043CDD0(func_0043CDC0());
                func_0043CE50(func_0043CDC0());
            }
        }
    }
}
