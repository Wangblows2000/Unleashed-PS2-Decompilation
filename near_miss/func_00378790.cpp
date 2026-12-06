// near miss: 18/38, only arg load order: lw a1 0x590 before lw a0 gp
#include "common.h"
struct Mgr_00378790 { u32 d[8]; };
struct Blk_00378790 { u32 d[4]; };
extern "C" Mgr_00378790 D_0087C600;
extern "C" Blk_00378790 D_00890C28;
extern "C" Mgr_00378790* D_00873234;
extern "C" s8 D_00872CEC;
extern "C" void func_002AF3C0(Mgr_00378790* m);
extern "C" void func_00539F80(Mgr_00378790* m, void (*dtor)(), Blk_00378790* b);
extern "C" void func_002AF400();
extern "C" s32 func_002AF780(Mgr_00378790* m, s32 a, s32 b, s32 c, s32 d);

struct S_00378790 {
    char pad[0x590];
    s32 m590;
    char pad2[0x5E8 - 0x594];
    s32 m5E8;
};

static inline Mgr_00378790* get_00378790() {
    if (!D_00873234) {
        if (!D_00872CEC) {
            func_002AF3C0(&D_0087C600);
            func_00539F80(&D_0087C600, func_002AF400, &D_00890C28);
            D_00872CEC = 1;
        }
        D_00873234 = &D_0087C600;
    }
    return D_00873234;
}

extern "C" void func_00378790(S_00378790* s) {
    if (s->m5E8 < 0) {
        s->m5E8 = func_002AF780(get_00378790(), s->m590, 0, 0, 0);
    }
}
