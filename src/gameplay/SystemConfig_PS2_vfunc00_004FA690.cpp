#include "common.h"
extern "C" s32 func_0068DC58();
extern "C" s32 SystemConfig_PS2_vfunc00() {
    switch (func_0068DC58()) {
    case 0: return 0;
    default: return 2;
    case 1:
    case 2: return 1;
    }
}
/* SystemConfig_PS2_vfunc00 was func_004FA690 (address 0x004FA690); evidence: analysis/naming/names.csv */
