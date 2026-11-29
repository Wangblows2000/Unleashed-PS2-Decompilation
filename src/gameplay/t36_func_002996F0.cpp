#include "common.h"
struct M2996F0 { char b[0x40]; } __attribute__((aligned(16)));
extern "C" void func_001FA490(void* d, const void* s);
extern "C" void func_002996F0(char* s, s32 k, void* m) {
    s32 b = *(s32*)(s + 0x1BC) == k;
    if (b) {
        M2996F0 t;
        func_001FA490(&t, m);
        func_001FA490(s + 0x310, &t);
    }
}
