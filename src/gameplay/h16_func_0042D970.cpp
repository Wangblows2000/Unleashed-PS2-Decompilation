#include "common.h"
struct H16D970 { void* p; s32 pad4; s32 f8; };
extern "C" s32 func_003F4D20(void* p);
extern "C" s32 func_0042D970(H16D970* s) {
    if (s->f8 != 0) {
        if (s->p != 0) {
            if (func_003F4D20(s->p) != 0) {
                return 1;
            }
        }
    }
    return 0;
}
