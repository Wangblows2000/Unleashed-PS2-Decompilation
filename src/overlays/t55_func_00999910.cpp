#include "common.h"
struct O {
    char p0[0xC8]; f32 fC8;
    char p0a[0x520 - 0xCC]; u8 u520[0x10];
    char p0b[0x99C - 0x530]; f32 f99C;
    char p1[0xCAC - 0x9A0]; f32 fCAC[1];
    char p1a[0xCE0 - 0xCB0]; s32 uCE0; s32 uCE4;
    char p2[0x1190 - 0xCE8]; u8 u1190[0x10]; s32 u11A0;
    char p3[0x11F0 - 0x11A4]; s32 u11F0;
    char p4[0x1218 - 0x11F4]; f32 f1218; char p5[0x1224 - 0x121C]; s32 u1224; f32 f1228; s32 u122C;
    char p6[0x1294 - 0x1230]; s32 u1294;
    void func_00993DB0(); void func_00993770(); void func_00994260(); void func_00995B30();
    void func_00996C90(); void func_00996CA0(); void func_00997B30(); void func_00997440();
    void func_00998240(); void func_009986F0(); void func_009997D0(); void func_00999E30();
    void func_0099A2A0(); void func_0099A7E0();
};
typedef void (O::*PM)();
struct T { PM a; PM b; };
static inline void setstate(O* s, s32 n) {
    T tab[12] = {
        { &O::func_00993DB0, &O::func_00993770 },
        { &O::func_00994260, &O::func_00993770 },
        { &O::func_00995B30, &O::func_00996C90 },
        { &O::func_00996CA0, &O::func_00993770 },
        { &O::func_00997B30, &O::func_00993770 },
        { &O::func_00997440, &O::func_00993770 },
        { &O::func_00998240, &O::func_00993770 },
        { &O::func_009986F0, &O::func_00993770 },
        { &O::func_009997D0, &O::func_00993770 },
        { &O::func_00999E30, &O::func_00993770 },
        { &O::func_0099A2A0, &O::func_00993770 },
        { &O::func_0099A7E0, &O::func_00993770 },
    };
    s32 i = s->uCE0;
    s->uCE4 = i;
    (s->*tab[i].b)();
    s->uCE0 = n;
    s->f99C = 0.0f;
    (s->*tab[s->uCE0].a)();
}
extern "C" void func_00984AF0(O*);
extern "C" void func_00987C30(O*, f32);
extern "C" f32 func_001F94F0(void*, void*);
extern "C" void func_00984210(O*, s32, s32, s32, f32);
extern "C" void func_0098AAB0(O*);
extern "C" void func_00987DA0(O*, s32, s32);
extern "C" void func_00999910(O* s, f32 dt) {
    func_00984AF0(s);
    s->f1218 = s->f1218 + dt;
    switch (s->u1224) {
    case 1: {
        f32 fr = s->fCAC[s->u11F0];
        func_00987C30(s, s->fC8 + s->f1228 * dt);
        if (s->u11A0 == 0x1C) {
            f32 d = func_001F94F0(s->u1190, s->u520);
            if (s->u1294 != 0 && d < 20.0f) func_00984210(s, 0x11, 1, 1, 0.2f);
        }
        if (s->f1218 >= fr) {
            s->u1224 = 0;
            s->f1218 = 0.0f;
            s->u1294 = 0;
            s->u122C = 0;
            func_0098AAB0(s);
            setstate(s, 10);
        }
        break;
    }
    case 2:
        if (s->f1218 >= 240.0f) {
            s->u1224 = 0;
            s->u1294 = 0;
            s->f1218 = 0.0f;
            s->u122C = 0;
            func_0098AAB0(s);
            func_00987DA0(s, 5, 1);
        }
        break;
    }
}
