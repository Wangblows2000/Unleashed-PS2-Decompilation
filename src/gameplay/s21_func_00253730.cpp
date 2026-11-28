#include "common.h"
extern "C" void func_00253880(s32* s, s32 x);
extern "C" void func_00253730(s32* s, s32 x, f32 a, f32 b) {
    f32 k = a / 60.0f;
    if (b <= k) {
        s[0] = 1;
    } else {
        s32 n = (s32)(b / k);
        s[0] = n;
        if (n > 16) s[0] = 16;
    }
    s[1] = 0;
    func_00253880(s, x);
}
