#include "common.h"
extern "C" int func_00119AD0(int s);
extern "C" void func_00119170(int s, int i, int* out);
extern "C" void func_000D9400();
extern "C" void func_000D93F0();
extern "C" int func_00410530(int self, int s) {
    int out;
    int t = func_00119AD0(s);
    if (t == 2) {
        out = 0;
        if (t >= 2) func_00119170(s, 2, &out);
        if (out) func_000D9400(); else func_000D93F0();
        return 0;
    }
    return -1;
}
