#include "common.h"
struct O {
    char p0[0x99C]; f32 f99C;
    char p1[0xCE0 - 0x9A0]; s32 uCE0; s32 uCE4;
    char p2[0x1048 - 0xCE8]; s32 u1048;
    char p3[0x110C - 0x104C]; s32 u110C;
    void func_00988430(); void func_00988CC0(); void func_00989640(); void func_00989BA0();
    void func_0098A470(); void func_0098AE50(); void func_0098B250();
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
extern "C" s32 func_0098B310(O*);
extern "C" void func_00996EF0(O* s) {
    PM t2[7] = { &O::func_00988430, &O::func_00988CC0, &O::func_00989640, &O::func_00989BA0,
                 &O::func_0098A470, &O::func_0098AE50, &O::func_0098B250 };
    (s->*t2[s->u1048])();
    if (func_0098B310(s)) {
        s->u1048 = -1;
        setstate(s, s->u110C);
    }
}
