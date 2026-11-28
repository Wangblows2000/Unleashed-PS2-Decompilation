/*
 * func_00115630 -- SLUS_218.46, 0x00115630, 76 bytes. Names are placeholders.
 * If 0 < n < 32: q->0 = 0; q->0xC = 0; returns 0. Otherwise: q->0 = a; q->4 = a; q->0xC = a->8;
 * q->8 = a + 0x20; returns 1.
 * TENTATIVE: parameter and field types and names; meanings of the fields.
 */
#include "common.h"
struct H5Q115630 {
    void* f0;
    void* f4;
    void* f8;
    s32 fC;
};
extern "C" s32 func_00115630(H5Q115630* q, u8* a, s32 n) {
    if (n > 0 && n < 32) {
        q->f0 = 0;
        q->fC = 0;
        return 0;
    }
    q->f0 = a;
    q->f4 = a;
    q->fC = *(s32*)(a + 8);
    q->f8 = (u8*)q->f4 + 0x20;
    return 1;
}
