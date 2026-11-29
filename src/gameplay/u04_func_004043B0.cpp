#include "common.h"
extern "C" void func_00405940(int*, int, int*);
extern "C" int func_004043B0(char* s, int* key) {
    int* e = *(int**)(s + 0x64);
    int n = *(int*)(s + 0x68);
    for (int i = 0; i < n; i++, e += 2) {
        int v = *e;
        if (key[1] == v) {
            func_00405940(e, key[1], key);
            return 1;
        }
        if (key[1] < v) return 0;
    }
    return 0;
}
