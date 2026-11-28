#include "common.h"
extern u64* D_00873DD4;
extern s32 D_00873DD0;
extern "C" void func_005371B0(s32);
extern "C" void func_00525EC0() {
    if (D_00873DD4) *D_00873DD4 |= 0x8000;
    func_005371B0(D_00873DD0);
}
