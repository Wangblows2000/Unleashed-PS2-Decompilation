#include "common.h"
struct Vec { int p0; volatile unsigned size; char* data; };
extern "C" void func_002D2D90(Vec* v, char* p, unsigned n, void* x);
extern "C" void func_002D2B80(Vec* v, char* a, char* b);
extern "C" void func_002D1C50(Vec* v, unsigned n, void* x) {
    unsigned s = v->size;
    if (s < n) {
        func_002D2D90(v, v->data + v->size * 0x50, n - s, x);
    } else if (n < s) {
        func_002D2B80(v, v->data + n * 0x50, v->data + v->size * 0x50);
    }
}
