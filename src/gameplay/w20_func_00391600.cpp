// Fetches func_00164070, clears it with func_001DCE50 when func_001DD5C0 is true, sets state 6, zeroes the byte at +0x68 and calls CPlayerSpeedStateHangOnBase_Enter.
// Names unknown.
#include "common.h"
extern "C" void* func_00164070();
extern "C" int func_001DD5C0(void* p);
extern "C" void func_001DCE50(void* p, int a);
extern "C" void func_0016E2C0(void* p, int a);
extern "C" void CPlayerSpeedStateHangOnBase_Enter(void* o);
struct O { u8 p[0x68]; u8 b68; };
extern "C" void func_00391600(O* o) {
    void* v = func_00164070();
    if (func_001DD5C0(v)) func_001DCE50(v, 0);
    func_0016E2C0(v, 6);
    o->b68 = 0;
    CPlayerSpeedStateHangOnBase_Enter(o);
}
