#include "common.h"
extern "C" s32 D_00873150;
extern "C" s32 D_00873154;
extern "C" u32 D_00873158;
extern "C" s32 func_00288DB0(s32 n, u32 mask) {
    s32 cnt;
    s32 i;
    if (!mask) return -1;
    cnt = 0;
    i = 0;
    if (D_00873158 == mask) {
        s32 last = D_00873154;
        if (last <= n) {
            cnt = D_00873150;
            i = last;
        }
    }
    for (; i < 15; i++) {
        if (i == n) {
            D_00873154 = n;
            D_00873150 = cnt;
            D_00873158 = mask;
            if (mask & (1 << i)) return cnt;
            return -1;
        }
        if (mask & (1 << i)) cnt++;
    }
    D_00873158 = 0;
    return -1;
}
