#include "common.h"
struct T62S4FA;
typedef void (T62S4FA::*T62PM4FA)(s32);
struct T62S4FA {
    char pad0[0x8C];
    s32 i8C;
    s32 i90;
    s32 i94;
    char pad98[0xA4 - 0x98];
    T62PM4FA pm;
};
extern "C" s32 func_004FA3E0(T62S4FA* s) {
    if (s->i94 < -2) {
        if (s->i8C < 10) {
            s->i8C = s->i8C + 1;
            return 1;
        }
    }
    s->i8C = 0;
    s->i90 = 0;
    if (s->pm) {
        (s->*s->pm)(s->i94);
        s->pm = 0;
    }
    return 0;
}
