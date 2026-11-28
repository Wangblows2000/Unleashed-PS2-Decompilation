#include "common.h"
struct V { s64 a, b; } __attribute__((aligned(16)));
extern "C" void func_00193BA0(V*);
extern "C" V func_001FFF90(int);
extern "C" V* func_001FE690(V* p) {
    func_00193BA0(p);
    V q = func_001FFF90(0);
    *p = q;
    return p;
}
