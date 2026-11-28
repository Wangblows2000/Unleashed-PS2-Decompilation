#include "common.h"
extern "C" s32 D_00760518[];
extern "C" s32 D_0076051C[];
extern "C" char* func_00420340();
extern "C" int func_00119AD0(void* s);
extern "C" void func_00119170(void* s, int k, int* out);
extern "C" int func_0036E9A0(char* self, void* s) {
    int n = func_00119AD0(s);
    if (n == 2) {
        int v = 0;
        if (n >= 2) func_00119170(s, 2, &v);
        if (v >= D_00760518[0]) { int t = (v > D_0076051C[0]); if (!t) { *(s32*)(func_00420340() + 0x3EA4) = v; } }
        return 0;
    }
    return -1;
}
