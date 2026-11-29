#include "common.h"
extern "C" s32 func_00681890(const char*, const char*);
extern "C" void func_00240D80(void*, s32);
extern "C" s32 func_00119AD0(void*);
extern "C" s32 func_0030A6E0(s32*, void*, s32);
extern "C" s32 func_0030A710(const char**, void*, s32);
extern "C" void func_00116D20(void*, s32);
struct S {
    u8 b0; char pad1[3]; void* p4; char pad8[0x40]; char name[0x20];
    bool h(s32 idx = -1, const char* n = 0) {
        while (b0) {
            if (!n || !func_00681890(n, name)) {
                if (p4) { func_00240D80(p4, idx); return true; }
            }
            break;
        }
        return false;
    }
};
extern "C" s32 func_0023F610(S* s, void* L) {
    s32 n = func_00119AD0(L);
    if (n == 3) {
        s32 a;
        const char* b;
        if (func_0030A6E0(&a, L, 2) && func_0030A710(&b, L, 3)) {
            func_00116D20(L, s->h(a, b));
            return 1;
        }
    } else if (n == 2) {
        s32 a;
        if (func_0030A6E0(&a, L, 2)) {
            func_00116D20(L, s->h(a));
            return 1;
        }
    } else if (n == 1) {
        func_00116D20(L, s->h());
        return 1;
    }
    return -1;
}
