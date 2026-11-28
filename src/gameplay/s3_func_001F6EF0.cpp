#include "common.h"
struct S { void* a; void* b; int c; };
extern "C" void func_001F7120(S*);
extern "C" void func_00539630(void*, void*);
extern "C" void func_001F7630();
extern "C" void func_000D6C10(void*);
extern "C" void func_001F6EF0(S* s) {
    func_001F7120(s);
    s->c = 0;
    if (s->b) {
        func_00539630(s->b, (void*)func_001F7630);
        s->b = 0;
    }
    if (s->a) {
        func_000D6C10(s->a);
        s->a = 0;
    }
}
