#include "common.h"
extern "C" int func_002905F0(void*);
extern "C" int func_002905C0(void*, int);
extern "C" int func_00161B00(char* self, int a) {
    int ok = func_002905F0(self + 0x20);
    if (ok) {
        int x = func_002905C0(self + 0x20, a);
        if (x != -1) return 1;
    }
    return 0;
}
