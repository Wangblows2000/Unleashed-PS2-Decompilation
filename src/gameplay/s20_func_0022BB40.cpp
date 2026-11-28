#include "common.h"
struct Vec { int pad; u32 size; char* data; };
extern "C" void func_0022BEA0(Vec* v, char* p, u32 n, u32 val);
extern "C" void func_0022BDF0(Vec* v, char* a, char* b);
extern "C" void func_0022BB40(Vec* v, u32 n, u32 val) {
    if (v->size < n) {
        func_0022BEA0(v, v->data + *(volatile u32*)&v->size * 2, n - v->size, val);
    } else if (n < v->size) {
        func_0022BDF0(v, v->data + n * 2, v->data + *(volatile u32*)&v->size * 2);
    }
}
