#include "common.h"
extern "C" s32 func_00681DD8(char* a, char* b, s32 n);
extern "C" s32 func_0067B588(char* a);
extern "C" char D_007AA508[];
extern "C" s32 func_00114B50(void* a0, char* s, f32* o1, f32* o2) {
    s32 n = 0;
    char* p = s;
    for (; *p; p++) {
        if (func_00681DD8(p, D_007AA508, 2) == 0) {
            s32 c = p[2];
            if (c >= 0x30 && c < 0x3A) {
                s32 v = func_0067B588(p + 2);
                if (n == 0) *o1 = (f32)v;
                else if (n == 1) { *o2 = (f32)v; return 1; }
                n++;
                p += 2;
            }
        }
    }
    return 0;
}
