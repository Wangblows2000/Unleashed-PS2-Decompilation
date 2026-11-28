#include "common.h"
struct N { N* l; N* r; int f8; };
extern "C" void* func_000F1CA0(void*);
extern "C" void func_000F1C20(void*, void*);
extern "C" void* func_000F1C00(void*);
extern "C" void func_000F1BF0(void*, void*, int);
extern "C" void func_000F1B70(void* a, N* n) {
    if (n->l) func_000F1B70(a, n->l);
    if (n->r) func_000F1B70(a, n->r);
    func_000F1C20(func_000F1CA0(a), (char*)n + 0xC);
    func_000F1BF0(func_000F1C00(a), n, 1);
}
