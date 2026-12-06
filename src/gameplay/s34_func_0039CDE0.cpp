#include "common.h"
extern "C" void* func_00164070();
extern "C" void func_00185AB0(void* a, f32 f);
extern "C" s32 func_001DD5C0(void* a);
extern "C" void func_001DCE50(void* a, s32 b);
extern "C" void func_0016E2C0(void* a, s32 b);
extern "C" void CPlayerSpeedStateHangOnBase_Enter(void* a);
extern "C" void func_0039CDE0(void* t) {
    void* s = func_00164070();
    func_00185AB0(s, -1.0f);
    if (func_001DD5C0(s)) func_001DCE50(s, 0);
    func_0016E2C0(s, 0x29);
    CPlayerSpeedStateHangOnBase_Enter(t);
}
