#include "common.h"
extern "C" void func_000D6BF0(void*);
struct E { char pad[0xC]; void* p; };
struct V { int a; int n; E* d; };
extern "C" void func_0017D770(V* v) {
    E* b = v->d;
    E* e = b + v->n;
    while (b < e) {
        --e;
        if (e) {
            char* q = (char*)e + 4;
            if (q) { if (q) { if (q) { void* r = *(void**)((char*)e + 0xC); if (r) func_000D6BF0(r); } } }
        }
    }
    v->n = 0;
}
