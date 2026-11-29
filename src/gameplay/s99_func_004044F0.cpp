#include "common.h"
extern "C" char* func_004058B0(int, int);
extern "C" int func_004044F0(char* self, int key) {
    char* tbl = *(char**)(self + 0x74);
    if (!tbl) return 0;
    int x = *(int*)(tbl + 0x24);
    if (!x) return 0;
    char* e = func_004058B0(x, 0);
    int n = **(int**)(self + 0x74);
    for (int i = 0; i < n; i++, e += 0x50) {
        if (*(int*)(e + 4) == 1) {
            int c = *(int*)(e + 0xC);
            for (int j = 0; j < c; j++) {
                int v = *(int*)(e + (j << 2) + 0x10);
                if (v == key) return *(int*)(e + 8);
            }
        }
    }
    return 0;
}
