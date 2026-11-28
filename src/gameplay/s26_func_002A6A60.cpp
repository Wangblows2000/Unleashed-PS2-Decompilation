#include "common.h"
struct Vec { int p0; u32 n; char* data; };
struct G { int p0, p4, p8; int pC; };
struct GP { G* p; int pad[3]; };
extern "C" GP D_0077F760;
extern "C" u8 D_007CCEE0[];
extern "C" void func_0067D008(int, void*);
extern "C" void func_0067B560();
extern "C" char* func_002A6A60(Vec* v, u32 i) {
    if (!(i < v->n)) {
        func_0067D008(D_0077F760.p->pC, D_007CCEE0);
        func_0067B560();
    }
    return v->data + i * 16;
}
