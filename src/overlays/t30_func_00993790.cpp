#include "common.h"
class O {
public:
    u8 p0[0x99C]; s32 u99C; u8 p1[0xCE0 - 0x9A0]; s32 uCE0; s32 uCE4;
    void func_00993DB0(); void func_00993770(); void func_00994260(); void func_00995B30();
    void func_00996C90(); void func_00996CA0(); void func_00997B30(); void func_00997440();
    void func_00998240(); void func_009986F0(); void func_009997D0(); void func_00999E30();
    void func_0099A2A0(); void func_0099A7E0();
};
typedef void (O::*PM)();
struct Ent { PM a; PM b; };
extern "C" void func_00993790(O* s, s32 st) {
    Ent tab[12] = {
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
    s32 cur = s->uCE0;
    s->uCE4 = cur;
    (s->*tab[cur].b)();
    s->uCE0 = st;
    s->u99C = 0;
    (s->*tab[s->uCE0].a)();
}
