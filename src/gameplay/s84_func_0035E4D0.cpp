#include "common.h"
struct G { u8 on; char pad[3]; void* h; };
extern "C" void* GetSoundIdByCueName(void* a, void* b);
extern "C" void func_002C5C30(void* p, s32 a, s32 b, s32 c);
extern "C" void func_002C2510(void* p);
extern "C" void func_00539F80(void* p, void* a, void* b);
extern "C" void func_002C4FC0(void* h, void* p, s32 a, s32 b, s32 c, s32 d);
extern "C" u8 D_00874A00[];
extern "C" u8 D_002C2570[];
extern "C" u8 D_00886B40[];
extern "C" G* D_00873264;
extern "C" s8 D_00872C2C;
static inline G* get() {
    if (!D_00873264) {
        if (!D_00872C2C) {
            func_002C2510(D_00874A00);
            func_00539F80(D_00874A00, D_002C2570, D_00886B40);
            D_00872C2C = 1;
        }
        D_00873264 = (G*)D_00874A00;
    }
    return D_00873264;
}
extern "C" void func_0035E4D0(void* a, void* b, s32 c) {
    void* p = GetSoundIdByCueName(a, b);
    if (p) {
        if (!c) {
            func_002C5C30(p, 0, 0, 0);
        } else if (p) {
            G* g = get();
            if (g && g->on && g->h)
                func_002C4FC0(g->h, p, 0x64, 0, 1, 0);
        }
    }
}
