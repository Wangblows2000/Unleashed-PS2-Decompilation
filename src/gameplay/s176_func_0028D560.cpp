#include "common.h"
struct Vec { int cap; int size; int* data; int back() { return *(end() - 1); } int* end() { return data + size; } };
extern Vec* D_00873164;
extern int D_00873168;
extern int D_0087316C;
extern "C" void func_000D71D0(Vec*, int*, int, int*);
extern "C" void func_0028D560(int v) {
    D_00873168 = D_00873164->back();
    func_000D71D0(D_00873164, D_00873164->end(), 1, &v);
    D_0087316C = D_00873164->back();
}

