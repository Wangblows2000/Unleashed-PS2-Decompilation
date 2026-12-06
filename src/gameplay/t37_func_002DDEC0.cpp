#include "common.h"
extern "C" void func_001F5340(void* out, void* a, void* b);
extern "C" void SquirrelObject_Destruct(void* p, s32 f);
extern "C" s32 func_002DDEC0(void* a, void* b) {
    if (b != 0) {
        u32 l[4];
        func_001F5340(l, a, b);
        s32 eq = l[1] == 0x01000001;
        SquirrelObject_Destruct(l, -1);
        if (eq) return 0;
    }
    return 1;
}
