// Family template: arr=*(s32**)(this+N0); if (arr && *(s32*)(this+N2) < *(s32*)(this+N1)) return arr[idx]; return -1.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@SELF@(u8* self) {
    s32* arr = *(s32**)(self + @N0@);
    if (arr) {
        if (*(s32*)(self + @N2@) < *(s32*)(self + @N1@)) return arr[*(s32*)(self + @N2@)];
    }
    return -1;
}
