#include "common.h"
extern "C" int func_000FD610(void*);
extern "C" int func_000FD720(void*);
extern "C" void func_000FD460(void*, int, int, int, int);
struct S { char pad[0x2E4]; char m[1]; };
static inline u16 chk(void* m) {
    if (func_000FD610(m) && func_000FD720(m)) return (long long)1;
    return 0;
}
extern "C" void func_003AE330(S* s) {
    if (!chk(s->m)) func_000FD460(s->m, 0x28, 0xB, 0, 0);
}
