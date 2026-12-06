#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" f32 D_008702D4;
extern "C" int func_0024BDC0(int);
extern "C" C_0084A2C0 func_001DA790(int, void*);
extern "C" void func_00260810(int, void*, int, f32, C_0084A2C0*);
extern "C" void ChkaLookAtIK_vfunc00(char* self, int a1, int a2) {
    if (*(int*)(self + 0x40) == 2) {
        C_0084A2C0 t = func_001DA790(func_0024BDC0(a2), self + 0x50);
        func_00260810(a1, self, *(int*)(self + 0x44), D_008702D4, &t);
    }
}
/* ChkaLookAtIK_vfunc00 was func_00265D20 (address 0x00265D20); evidence: analysis/naming/names.csv */
