#include "common.h"
struct O {
    u8 p0[0x99C]; f32 u99C; u8 p1[0xCE0 - 0x9A0]; s32 uCE0;
    void func_00993E30(); void func_00994360(); void func_00995D00(); void func_00996EF0(); void func_00997C50(); void func_00997720(); void func_00998280(); void func_009988B0(); void func_00999910(); void func_00999E60(); void func_0099A3E0(); void func_0099A840();
};
typedef void (O::*PM)();
extern "C" void func_00984EF0(O*);
extern "C" void func_00993B90(O* s, f32 dt) {
    PM tab[12] = { &O::func_00993E30, &O::func_00994360, &O::func_00995D00, &O::func_00996EF0, &O::func_00997C50, &O::func_00997720, &O::func_00998280, &O::func_009988B0, &O::func_00999910, &O::func_00999E60, &O::func_0099A3E0, &O::func_0099A840 };
    s->u99C += dt;
    (s->*tab[s->uCE0])();
    func_00984EF0(s);
}
