#include "common.h"
extern "C" void* func_0047D8A0();
extern "C" s8 func_0047DB70(void* p);
extern "C" u8 D_007F27B0[], D_007F27C0[], D_007F27D0[], D_007F27E0[];
extern "C" void* func_003C8060() {
    s8 v = func_0047DB70(func_0047D8A0());
    if (v == 0) return D_007F27B0;
    if (v == 1) return D_007F27C0;
    if (v == 2) return D_007F27D0;
    return D_007F27E0;
}
