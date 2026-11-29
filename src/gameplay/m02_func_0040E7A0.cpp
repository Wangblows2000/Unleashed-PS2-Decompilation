#include "common.h"
class UnkVirt_0040E7A0 { public: virtual void v0(); virtual u32 v1(); };
extern "C" UnkVirt_0040E7A0* func_004FA780();
extern "C" s32 func_0040E7A0() {
    switch (func_004FA780()->v1()) {
    case 0: return 0;
    case 1: return 1;
    case 2: return 3;
    case 4: return 4;
    case 5: return 5;
    case 3: return 6;
    case 6: return 7;
    default: return 1;
    }
}
