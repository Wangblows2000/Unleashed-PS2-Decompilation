#include "common.h"
extern "C" int func_00119AD0(void* s);
extern "C" void sq_getinteger(void* s, int k, int* out);
extern "C" int func_0036EFF0(char* self, void* s) {
    int n = func_00119AD0(s);
    if (n == 2) {
        int v = 0;
        if (n >= 2) sq_getinteger(s, 2, &v);
        *(u8*)(self + 0x10000 - 0x5FC4) = (v != 0);
        return 0;
    }
    return -1;
}
