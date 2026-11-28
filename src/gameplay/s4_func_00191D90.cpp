#include "common.h"
struct G { char pad[0x34]; int a; int b; };
extern "C" G* D_00872F48;
extern "C" void func_0016DDF0(void*, void*);
extern "C" void func_001FA490(void*, void*);
extern "C" void func_001ECC90(void*, int);
extern "C" void func_00191D90(void* a) {
    char o[0x40];
    func_0016DDF0(o, a);
    func_001FA490((char*)D_00872F48 + 0x40, o);
    G* g = D_00872F48;
    if (g->a == 0) g->b = 2;
    g = D_00872F48;
    g->a = 1;
    func_001ECC90(g, 0);
}
