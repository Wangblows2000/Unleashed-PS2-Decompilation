#include "common.h"
extern "C" int func_003D8530(void*);
extern "C" f32 func_003D8380(void*);
extern "C" int func_003D1A10(char* s) {
    if (!func_003D8530(s + 0x1E8)) return 1;
    int r = 1;
    f32 f = func_003D8380(s + 0x1E8);
    if ((0.0f == f) != 0) r = 1;
    if ((240.0f <= f && f < 340.0f) != 0) {
        r = 3;
    } else if ((0.0f < f && f <= 240.0f) != 0) {
        r = 2;
    } else if ((340.0f <= f && f <= 530) != 0) {
        r = 0;
    }
    return r;
}
