#include "common.h"

struct S_0010D4B0 {
    char pad[0xC];
    s32 a;
    s32 b;
};

extern "C" s32 func_0010D4B0(S_0010D4B0* p) {
    s32 b;
    s32 a = p->a;
    if (a != (b = p->b)) {
        p->a = b;
        return 1;
    }
    return 0;
}
