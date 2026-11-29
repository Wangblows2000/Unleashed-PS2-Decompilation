#include "common.h"
extern "C" {
extern void* D_00872CC0;
extern s8 D_00872C34;
extern u8 D_00874C40[];
extern u8 D_008983E0[];
void func_000E1670(void* p);
void func_000E16E0(void* p, s32 f);
void func_00539F80(void* o, void* d, void* m);
}
static inline void* Mgr() {
    if (!D_00872CC0) {
        if (!D_00872C34) {
            func_000E1670(D_00874C40);
            func_00539F80(D_00874C40, (void*)func_000E16E0, D_008983E0);
            D_00872C34 = 1;
        }
        D_00872CC0 = D_00874C40;
    }
    return D_00872CC0;
}
struct P { u32 flags; u8 pad[0x98 - 4]; f32 f98; };
extern "C" P* func_000E19A0(void* m);
class O {
public:
    u8 pad[0x580]; s32 cnt; u8 pad2[0x598 - 0x584];
    void (O::*pm)();
    void func_004ACF20();
    void func_004AC0E0();
};
extern "C" s32 func_004CA980(O* o);
extern "C" void func_004ACE10(O* o) {
    if (func_004CA980(o)) return;
    P* p = func_000E19A0(Mgr());
    if ((p->flags & 0x20) || p->f98 < -0.6f) {
        o->cnt = o->cnt - 1;
        if (o->cnt < 1) o->pm = &O::func_004ACF20;
    } else {
        o->pm = &O::func_004AC0E0;
    }
}
