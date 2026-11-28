#include "common.h"
extern "C" void func_000D6700(void* p);
struct S502D40 { char pad[0x270]; int a; int b; int c; void* d; };
extern "C" void func_00502D40(S502D40* s) {
    s->a = 0; s->b = 0; s->c = 0;
    if (s->d) { func_000D6700(s->d); s->d = 0; }
}
