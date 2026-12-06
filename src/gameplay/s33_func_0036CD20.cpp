#include "common.h"
extern "C" s32 D_00760518[];
extern "C" s32 D_0076051C[];
extern "C" char* func_00420340();
extern "C" int func_00119AD0(void* s);
extern "C" void sq_getinteger(void* s, int k, int* out);
extern "C" int func_0036CD20(char* self, void* s) {
    int n = func_00119AD0(s);
    if (n == 2) {
        int v = 0;
        if (n >= 2) sq_getinteger(s, 2, &v);
        int w = v;
        if (w >= D_00760518[0]) { int t = (w > D_0076051C[0]); if (!t) { *(u8*)(func_00420340() + w + 0x365D) = 1; } }
        return 0;
    }
    return -1;
}
