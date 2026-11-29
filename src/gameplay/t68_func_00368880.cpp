#include "common.h"
extern "C" void* D_00872C08;
extern "C" s8 D_00872C04;
extern "C" char D_00874500[];
extern "C" char D_00890C18[];
extern "C" void func_000D0230(void* p);
extern "C" void func_000D02D0(void* p, int n);
extern "C" void func_00539F80(void* o, void* d, void* l);
extern "C" s32 func_00119AD0(void* L);
extern "C" void func_00119170(void* L, s32 idx, s32* out);
extern "C" void* func_003207B0();
extern "C" void func_00320790(void* p, s32 v);
static inline void* getInst() {
    if (D_00872C08 == 0) {
        if (D_00872C04 == 0) {
            func_000D0230(D_00874500);
            func_00539F80(D_00874500, (void*)func_000D02D0, D_00890C18);
            D_00872C04 = 1;
        }
        D_00872C08 = D_00874500;
    }
    return D_00872C08;
}
static inline s32 getArg(void* L, s32 n) { s32 v = 0; if (n >= 2) func_00119170(L, 2, &v); return v; }
extern "C" s32 func_00368880(void* self, void* L) {
    s32 n = func_00119AD0(L);
    if (n == 2) {
        s32 r = getArg(L, n);
        char* inst = (char*)getInst();
        s16 x = r;
        *(s32*)(inst + 0x2C) = x;
        if (func_003207B0()) {
            func_00320790(func_003207B0(), x);
            return 0;
        }
        return 0;
    }
    return -1;
}
