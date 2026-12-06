#include "common.h"

struct T_008D1100 {
    char pad0[0x520];
    char a[0x1050 - 0x520];
    s32 x1050;
    char pad1054[0xC];
    char b[0x10];
};

extern "C" f32 func_001F9500(void*, void*);

extern "C" bool func_008D1100(T_008D1100* p) {
    s32 r;
    void* a = p->a;
    if (p->x1050) {
        r = 0;
    } else if (!(func_001F9500(a, p->b) <= 100.0f)) {
        r = 1;
    } else {
        r = 0;
    }
    return r;
}
