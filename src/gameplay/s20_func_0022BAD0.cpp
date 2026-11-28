#include "common.h"
struct Vec { int pad; u32 size; char* data; };
extern "C" void func_000D71D0(Vec* v, char* p, u32 n, u32 val);
extern "C" void func_0022BD60(Vec* v, char* a, char* b);
extern "C" void func_0022BAD0(Vec* v, u32 n, u32 val) {
    if (v->size < n) {
        func_000D71D0(v, v->data + *(volatile u32*)&v->size * 4, n - v->size, val);
    } else if (n < v->size) {
        func_0022BD60(v, v->data + n * 4, v->data + *(volatile u32*)&v->size * 4);
    }
}
