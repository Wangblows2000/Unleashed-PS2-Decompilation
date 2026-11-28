#include "common.h"
struct N { char p[0x10]; void* v; };
extern "C" void func_002013C0(N** out, void* t, int* key);
extern "C" void func_001FC110(void*, int, int);
extern "C" void func_00201240(char* self, int k, int a, int b) {
    N* it;
    int key = k;
    func_002013C0(&it, self + 4, &key);
    if (it != (N*)(self + 8)) func_001FC110(it->v, a, b);
}
