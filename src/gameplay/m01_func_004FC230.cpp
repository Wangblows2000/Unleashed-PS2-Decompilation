#include "common.h"
extern "C" s32 func_004FC230(void* self, u32 k) {
    switch (k) {
    case 0: return 1;
    case 1: return 0x100;
    case 2: return 0x200;
    case 3: return 0x20000;
    case 4: return 0x4000;
    case 5: return 0x5000;
    case 6: return 0x20;
    default: return 0;
    }
}
