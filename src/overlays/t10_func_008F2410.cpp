/* t10: ENM_NIGH 0x008F2410, 76 bytes. When the owner's check passes and the flag at +0xA38 is set, request state 2 at +0xB0C and return true; otherwise false; roles TENTATIVE. */
#include "common.h"
extern "C" s32 func_00278A50(u8* o);
extern "C" bool func_008F2410(u8* o) {
    if (func_00278A50(o)) {
        if (*(s32*)(o + 0xA38) != 0) {
            *(s32*)(o + 0xB0C) = 2;
            return true;
        }
    }
    return false;
}
