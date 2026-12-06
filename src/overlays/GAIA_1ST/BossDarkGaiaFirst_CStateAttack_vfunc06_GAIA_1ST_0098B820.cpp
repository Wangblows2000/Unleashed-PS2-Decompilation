#include "common.h"
struct CMessage_GAIA_1ST { s32 a; s32 b; s32 c; CMessage_GAIA_1ST() { a = 0; } virtual ~CMessage_GAIA_1ST() {} };
struct Message_MsgPlayCSD_GAIA_1ST : CMessage_GAIA_1ST { void* d; void* e; Message_MsgPlayCSD_GAIA_1ST(void* x, void* y) { d = x; e = y; } virtual ~Message_MsgPlayCSD_GAIA_1ST() {} };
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
    Message_MsgPlayCSD_GAIA_1ST msg(D_0098EE18, D_0098EE28);
    func_003A2060(func_001ED970(D_00872F48), &msg);
}
