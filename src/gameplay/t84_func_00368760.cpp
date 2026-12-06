#include "common.h"
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void func_000D0230(void*);
extern "C" void func_000D02D0(void*, s32);
struct M { u8 p[0x2C]; s32 f2C; };
extern M* D_00872C08;
extern s8 D_00872C04;
extern u8 D_00874500[];
extern u8 D_00890C18[];
static inline M* inst() {
    if (!D_00872C08) {
        if (!D_00872C04) {
            func_000D0230(D_00874500);
            __register_global_object(D_00874500, (void*)func_000D02D0, D_00890C18);
            D_00872C04 = 1;
        }
        D_00872C08 = (M*)D_00874500;
    }
    return D_00872C08;
}
extern "C" s32 func_00119AD0(void* L);
extern "C" void sq_getinteger(void* L, s32 i, u32* v);
extern "C" s32 func_0036D350(void* s);
extern "C" void func_0036C240(void* s, s32 a, s32 b);
extern "C" void* func_003207B0();
extern "C" void func_00320790(void* p, s32 n);
static inline u32 getarg(void* L, s32 n, s32 i) {
    u32 t = 0;
    if (n >= i) sq_getinteger(L, i, &t);
    return t;
}
extern "C" s32 func_00368760(char* s, void* L) {
    s32 n = func_00119AD0(L);
    if (n == 2) {
    u32 v = getarg(L, n, 2);
    *(u32*)(s + 0xA00C) = v;
    switch (v) {
    case 6:
        if (func_0036D350(s) != 1) func_0036C240(s, 8, 0);
        break;
    }
    inst()->f2C = 0xF;
    if (func_003207B0()) func_00320790(func_003207B0(), 0xF);
    return 0;
    }
    return -1;
}
