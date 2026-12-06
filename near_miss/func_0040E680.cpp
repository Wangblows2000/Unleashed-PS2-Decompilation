// near miss: 10/70 (276 bytes), b5C return-0 delay slot fill, final f8&4 branch polarity
#include "common.h"
extern "C" {
extern void* D_00872CC0;
extern s8 D_00872C34;
extern u8 D_00874C40[];
extern u8 D_008920A0[];
void func_000E1670(void* p);
void func_000E16E0(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
}
struct T0040E680 { u8 pad[8]; s32 f8; };
extern "C" T0040E680* func_000E19A0(void* m);
extern "C" void* func_00364F90(void);
extern "C" u8 func_0036CB90(void* p, s32 i);
struct S0040E680 { u8 pad[0x20]; u8 b20[0x3C]; u8 b5C; };
extern "C" s32 func_0040E830(S0040E680* s);
static inline void* GetMgr() {
    if (!D_00872CC0) {
        if (!D_00872C34) {
            func_000E1670(D_00874C40);
            func_00539F80(D_00874C40, (void*)func_000E16E0, D_008920A0);
            D_00872C34 = 1;
        }
        D_00872CC0 = D_00874C40;
    }
    return D_00872CC0;
}
static inline s32 Inner(S0040E680* s, s32 i) {
    if (!s->b5C) return 0;
    T0040E680* t = func_000E19A0(GetMgr());
    u8 has = 0;
    u8 ok;
    if (i <= 0 || i >= 0x3C) {
        ok = 1;
    } else {
        ok = func_0036CB90(func_00364F90(), i);
        has = s->b20[i];
    }
    if (ok || has) {
        if (!(t->f8 & 4)) return 0;
        return 1;
    }
    return 0;
}
extern "C" s32 func_0040E680(S0040E680* s, s32 i) {
    if (!func_0040E830(s)) {
        return Inner(s, i);
    }
    return 0;
}
