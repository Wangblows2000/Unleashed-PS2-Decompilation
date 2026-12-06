// Squirrel-glue setter: reads one integer argument and sets the byte at offset 0x20 plus that value to 1; returns -1 when the argument count is not 2.
// Names unknown.
#include "common.h"
extern "C" int func_00119AD0(void* L);
extern "C" void sq_getinteger(void* L, int i, int* out);
extern "C" int func_00410310(u8* o, void* L) {
    int n = func_00119AD0(L);
    if (n == 2) {
        int x = 0;
        if (n >= 2) sq_getinteger(L, 2, &x);
        o[x + 0x20] = 1;
        return 0;
    }
    return -1;
}
