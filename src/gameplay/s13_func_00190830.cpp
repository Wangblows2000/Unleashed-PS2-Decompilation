#include "common.h"
extern "C" void func_000D6700(void*);
struct S { char pad[0x6CC]; void* a; void* b; char* c; };
extern "C" void func_00190830(S* s) {
    if (s->a) { func_000D6700(s->a); s->a = 0; }
    if (s->b) { func_000D6700(s->b); s->b = 0; }
    if (s->c) {
        if (*(void**)(s->c + 4)) { func_000D6700(*(void**)(s->c + 4)); *(void**)(s->c + 4) = 0; }
        if (s->c) { func_000D6700(s->c); s->c = 0; }
    }
}
