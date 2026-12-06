#include "common.h"
extern "C" void* func_00164070(void);
extern "C" s32 func_001DD5C0(void*);
extern "C" void func_001DCE50(void*, s32);
extern "C" void func_0016E2C0(void*, s32);
extern "C" void CPlayerSpeedStateHangOnBase_Enter(void*);
extern "C" void func_0046FA80(void* a0) {
    void* s = func_00164070();
    if (func_001DD5C0(s) != 0) {
        func_001DCE50(s, 0);
    }
    func_0016E2C0(s, 2);
    CPlayerSpeedStateHangOnBase_Enter(a0);
}
