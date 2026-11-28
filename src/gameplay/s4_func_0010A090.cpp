#include "common.h"
struct N { char pad[0x10]; int v; };
struct It { N* n; int q; };
extern "C" void func_0010A480(It* out, char* self, int* key);
extern "C" int func_0010A090(char* self, int key) {
    It it;
    func_0010A480(&it, self, &key);
    if (it.n == (N*)(self + 4)) return 0;
    return it.n->v;
}
