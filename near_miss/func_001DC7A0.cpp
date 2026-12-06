// near miss: 17/19, sltu instead of andi 0xFF before bnel
#include "common.h"
extern "C" f32 func_00188110();
static inline bool lt1(f32 v) { return v < 1.0f; }
static inline bool tb(u8 b) { if (b) return true; return false; }
extern "C" s32 func_001DC7A0() {
    if (!tb(!lt1(func_00188110()))) return 0;
    return 1;
}
