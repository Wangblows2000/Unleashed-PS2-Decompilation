/* w17: ENM_NIGH 0x008D5020, 156 bytes. Accumulate a step into the float at +0 of a pair; once past 0.5 either reset both on a helper hit or add it into the second float, returning 1 when the second float exceeds the limit; roles TENTATIVE. */
#include "common.h"
extern "C" f32 D_008709B4;
extern "C" f32 D_008705CC;
extern "C" s32 func_008D4AA0(void* o, f32 f);
extern "C" s32 func_008D5020(f32* s, void* o, f32 lim) {
    f32 a = s[0] + D_008709B4;
    s[0] = a;
    if (a > 0.5f) {
        if (func_008D4AA0(o, D_008705CC) != 0) {
            s[1] = 0.0f;
        } else {
            f32 b = s[1] + s[0];
            s[1] = b;
            if (b > lim) return 1;
        }
        s[0] = 0.0f;
    }
    if (s[1] > lim) return 1;
    return 0;
}
