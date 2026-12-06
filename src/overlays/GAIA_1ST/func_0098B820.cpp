#include "common.h"
struct C_0086F8D8 { s32 a; s32 b; s32 c; C_0086F8D8() { a = 0; } virtual ~C_0086F8D8() {} };
struct C_0086F9B0 : C_0086F8D8 { void* d; void* e; C_0086F9B0(void* x, void* y) { d = x; e = y; } virtual ~C_0086F9B0() {} };
extern "C" void* func_00164070();
extern "C" void func_009854D0(void*, s32);
extern "C" void func_00985360(void*);
extern "C" void func_009859A0(void*, s32, s32);
extern "C" void func_00985830(void*, s32);
extern "C" void* func_001ED970(void*);
extern "C" void func_003A2060(void*, void*);
extern void* D_00872F48;
extern u8 D_0098EE18[];
extern u8 D_0098EE28[];
extern "C" void BossDarkGaiaFirst_CStateAttack_vfunc06_GAIA_1ST() {
    void* m = func_00164070();
    func_009854D0(m, 0);
    func_009854D0(m, 1);
    func_00985360(m);
    func_009859A0(m, 2, 4);
    func_009859A0(m, 3, 4);
    func_00985830(m, 0);
    C_0086F9B0 msg(D_0098EE18, D_0098EE28);
    func_003A2060(func_001ED970(D_00872F48), &msg);
}
