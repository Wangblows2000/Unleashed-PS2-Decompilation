#include "common.h"
extern "C" s32 func_00683658(s32);
extern "C" s32 func_000E5690(const s8* a, const s8* b) {
    s8 ca = func_00683658(*a);
    s8 cb = func_00683658(*b);
    while (ca == cb) {
        if (ca == 0) return 0;
        a++;
        ca = func_00683658(*a);
        b++;
        cb = func_00683658(*b);
    }
    return ca - cb;
}
