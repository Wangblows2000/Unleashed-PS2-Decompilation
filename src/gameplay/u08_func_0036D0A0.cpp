#include "common.h"
extern "C" s32 D_00760584[];
extern "C" s32 D_00760588[];
extern "C" u8 D_008733BC;
extern "C" s32 D_0087099C;
static inline void set(char* s, s32 v) {
    if (!(v < D_00760584[0]) && !(D_00760588[0] < v)) *(s32*)(s + 0xA038) = v;
}
extern "C" void func_0036D0A0(char* s, s32 v) {
    if (v < D_00760584[0] || D_00760588[0] < v) return;
    set(s, v);
    if (!D_008733BC) {
        if (D_0087099C == 6) *(s32*)(s + 0xA018) = 3;
    }
}
