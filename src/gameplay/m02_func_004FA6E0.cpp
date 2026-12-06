#include "common.h"
extern "C" u32 func_0068DBD8();
extern "C" s32 SystemConfig_PS2_vfunc01() {
    switch (func_0068DBD8()) {
    case 0: return 0;
    case 1: return 1;
    case 2: return 2;
    case 3: return 3;
    case 4: return 4;
    case 5: return 5;
    case 6: return 6;
    case 7: return 7;
    default: return 8;
    }
}
/* SystemConfig_PS2_vfunc01 was func_004FA6E0 (address 0x004FA6E0); evidence: analysis/naming/names.csv */
