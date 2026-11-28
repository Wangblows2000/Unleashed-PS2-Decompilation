/*
 * func_0043CD70 -- SLUS_218.46, 0x0043CD70, 76 bytes. Returns 1 when the byte at self+0 is not 1, else 0.
 */
#include "common.h"
extern "C" u8 func_0043CD70(void* self) {
    u8 r;
    if (*(u8*)self == 1) {
        r = 0;
    } else {
        r = 1;
    }
    return r;
}
