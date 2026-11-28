#include "common.h"
struct F { char pad[0x38]; u16 flags; };
struct Z {};
extern "C" void func_002D3E10(void*, int, F*, void*, int, int);
extern "C" void func_002D3BF0(void*, int, F*, void*, int, int);
extern "C" void func_002D3CC0(void*, int, F*, void*, int, int);
static inline void g(void* a, int b, F* f, void* d, int e, Z) {
    u16 m = f->flags & 0x4A;
    switch (m) {
    case 0x40: func_002D3E10(a, b, f, d, e, 0); break;
    case 8: func_002D3BF0(a, b, f, d, e, 0); break;
    default: func_002D3CC0(a, b, f, d, e, 0); break;
    }
}
extern "C" void func_002D3B80(void* a, int b, F* f, void* d, int e) {
    g(a, b, f, d, e, Z());
}
