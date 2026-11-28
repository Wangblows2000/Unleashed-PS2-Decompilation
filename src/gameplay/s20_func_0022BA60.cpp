#include "common.h"
struct G { char pad[0xC]; void* f; };
struct GP { G* p; int pad[3]; };
extern "C" GP D_0077F760;
extern "C" char D_007C6130[];
extern "C" void func_0067D008(void* a, char* s);
extern "C" void func_0067B560(void);
struct Vec { int pad; u32 size; char* data; };
extern "C" u32* func_0022BA60(Vec* v, u32 i) {
    if (i >= v->size) {
        func_0067D008(D_0077F760.p->f, D_007C6130);
        func_0067B560();
    }
    return (u32*)(v->data + i * 4);
}
