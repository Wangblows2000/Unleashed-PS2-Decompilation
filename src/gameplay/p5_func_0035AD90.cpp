#include "common.h"
extern "C" s32 func_00119AD0(void*);
extern "C" void func_000D68D0(void);
extern "C" s32 func_0030A6F0(void**, void*, s32);
extern "C" void func_000D6900(void*);
extern "C" s32 func_0035AD90(void* p) {
    s32 r = func_00119AD0(p);
    if (r == 1) {
        func_000D68D0();
        return 0;
    }
    if (r == 2) {
        void* o;
        if (func_0030A6F0(&o, p, 2)) {
            func_000D6900(o);
            return 0;
        }
    }
    return -1;
}
