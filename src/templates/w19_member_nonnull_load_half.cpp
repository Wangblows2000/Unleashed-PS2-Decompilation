// Family template: m = *(s32*)(self+@N0@); return m ? *(s16*)m : 0. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@SELF@(u8* self) {
    s16* m = *(s16**)(self + @N0@);
    if (m) return *m;
    return 0;
}
