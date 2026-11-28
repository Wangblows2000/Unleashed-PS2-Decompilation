#include "common.h"
struct G { char pad[0xC]; void* o; };
extern "C" G* D_0077F760[4];
extern "C" char D_007AD530[];
extern "C" void* func_000D6BD0(int);
extern "C" void func_0067D008(void*, void*);
extern "C" void func_0067B560();
extern "C" void* func_001658A0(void* self, int n) {
    void* p = func_000D6BD0(n << 4);
    if (!p) {
        func_0067D008(D_0077F760[0]->o, D_007AD530);
        func_0067B560();
    }
    return p;
}
