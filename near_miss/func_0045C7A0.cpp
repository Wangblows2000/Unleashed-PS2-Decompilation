// near miss: 20/78, MW folds int-to-float constants; original converts 400/340/125/390 at runtime
#include "common.h"
extern "C" void* D_00872CC0;
extern "C" s8 D_00872C34;
extern "C" char D_00874C40[];
extern "C" char D_00897CC0[];
extern "C" f32 D_008709B0;
extern "C" f32 D_00870654;
extern "C" f32 D_008708EC;
extern "C" void func_000E1670(void*);
extern "C" void func_000E16E0(void*, s32);
extern "C" void func_00539F80(void*, void (*)(void*, s32), void*);
extern "C" u32* func_000E19A0(void*);
extern "C" void func_0047E560(f32, f32, f32, f32, f32);
struct O_45C7A0 {
    char pad0[0xC];
    f32 uC;
    char pad10[0x7C - 0x10];
    s32 u7C;
    f32 u80;
};
static inline s32 sx_45C7A0(s32 v) { return (s32)(v * D_00870654); }
static inline s32 sy_45C7A0(s32 v) { return (s32)(v * D_008708EC); }
extern "C" void func_0045C7A0(O_45C7A0* o) {
    if (D_00872CC0 == 0) {
        if (!D_00872C34) {
            func_000E1670(D_00874C40);
            func_00539F80(D_00874C40, func_000E16E0, D_00897CC0);
            D_00872C34 = 1;
        }
        D_00872CC0 = D_00874C40;
    }
    if (*func_000E19A0(D_00872CC0) & 1) o->u80 = 0.0f;
    f32 f = o->u80 - D_008709B0;
    o->u80 = f;
    if (f < 0.0f) {
        o->u80 = 0.0f;
        o->u7C++;
        func_0047E560(o->uC, sx_45C7A0(400), sy_45C7A0(125), sx_45C7A0(340), sy_45C7A0(390));
    }
}
