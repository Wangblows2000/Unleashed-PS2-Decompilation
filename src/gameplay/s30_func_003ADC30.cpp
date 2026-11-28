#include "common.h"
extern "C" char D_007F0B90[];
extern "C" int func_000FD610(void*);
extern "C" int func_000FD720(void*);
extern "C" int func_003ADD20(void*);
extern "C" void func_000FD260(void*, void*, int, int, int);
extern "C" void func_000FD460(void*, int, int, int, int);
struct S { char pad[0x5FC]; char m[1]; };
static inline u16 chk(void* m) {
    if (func_000FD610(m) && func_000FD720(m)) return 1;
    return 0;
}
extern "C" void func_003ADC30(S* s) {
    if (!chk(s->m)) {
        if (func_003ADD20(s)) func_000FD260(s->m, D_007F0B90, 0xB, 0, 0);
        else func_000FD460(s->m, 0x129A, 0xB, 0, 0);
    }
}
