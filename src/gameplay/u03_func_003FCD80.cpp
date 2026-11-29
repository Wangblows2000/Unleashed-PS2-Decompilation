#include "common.h"
extern "C" u8 D_008578E8[];
extern "C" void func_000FD0C0(void*, s32);
extern "C" void func_002A34F0(void*, s32);
extern "C" void func_000D6BF0(void*);
extern "C" s32 func_003FCD80(void* v) {
    if (v) {
        char* t = (char*)v;
        if (t) {
            *(void**)(t + 8) = D_008578E8;
            func_000FD0C0(t + 0x814, -1);
            func_002A34F0(t, 0);
            func_000D6BF0(t);
        }
    }
    return 0;
}
