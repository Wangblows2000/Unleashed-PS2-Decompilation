#include "common.h"
extern "C" int func_004044F0(char*, int);
extern "C" int func_00405CD0(int*);
extern "C" void func_00405950(int*, int);
static inline bool is3(int x) { return x == 3; }
extern "C" void func_00404420(char* self, int* ev) {
    int z = (unsigned)(ev[0] ^ 3) < 1u;
    if (z) {
        if (*(int**)(self + 0x74)) {
            int k = func_004044F0(self, ev[1]);
            (*(int**)(self + 0x74))[k + 1]--;
        }
    }
    if (func_00405CD0(ev)) ev[0] = 4;
    int* a = *(int**)(self + 0x64);
    int n = *(int*)(self + 0x68);
    for (int i = 0; i < n; i++, a += 2) {
        int v = a[0];
        int k = ev[1];
        if (k == v) { func_00405950(a, k); return; }
        if (k < v) break;
    }
}
