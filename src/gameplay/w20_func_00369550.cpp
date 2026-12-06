// Squirrel-glue getter: reads one integer argument and returns the byte at 0x363D plus the low 16 bits of it in the table returned by func_00420340; returns -1 when the argument count is not 2.
// Names unknown.
#include "common.h"
extern "C" int func_00119AD0(void* L);
extern "C" void sq_getinteger(void* L, int i, int* out);
extern "C" u8* func_00420340();
extern "C" int func_00369550(void* self, void* L) {
    int n = func_00119AD0(L);
    if (n == 2) {
        int x = 0;
        if (n >= 2) sq_getinteger(L, 2, &x);
        int t = x;
        return func_00420340()[0x363D + (u16)t];
    }
    return -1;
}
