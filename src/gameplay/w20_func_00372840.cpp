// Squirrel getter n>=2 form
// Names unknown.
#include "common.h"
extern "C" int func_00119AD0(void* L);
extern "C" void sq_getinteger(void* L, int i, int* out);
extern "C" int func_00372840(u8* o, void* L) {
    int n = func_00119AD0(L);
    if (n == 2) {
        int x = 0;
        if (n >= 2) sq_getinteger(L, 2, &x);
        return o[x + 0xA050];
    }
    return -1;
}
