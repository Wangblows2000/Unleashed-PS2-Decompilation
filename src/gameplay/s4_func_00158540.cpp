#include "common.h"
extern "C" int func_00119170(void*, int, int*);
extern "C" void func_00116CB0(void*, int);
extern "C" int func_00158540(void* a) {
    int t;
    func_00119170(a, 2, &t);
    s16 v = (s16)t;
    func_00116CB0(a, (v << 8) | ((v >> 8) & 0xFF));
    return 1;
}
