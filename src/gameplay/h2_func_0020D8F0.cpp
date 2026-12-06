#include "common.h"
extern "C" void CPlayerSpeedStateWallJump_Enter(void* a);
extern "C" void* func_00164070(void* a);
extern "C" s32 func_00191D50(void* a, s32 b);
extern "C" void func_00191D70(void* a);
extern "C" void func_0020D8F0(u8* a) {
    CPlayerSpeedStateWallJump_Enter(a);
    void* s = func_00164070(a);
    if (func_00191D50(s, 0x12) != 0) {
        func_00191D70(s);
    }
}
