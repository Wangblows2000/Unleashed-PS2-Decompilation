#include "common.h"
struct O {
    u8 p0[0x9B8]; s32 u9B8; u8 p1[0xA04 - 0x9BC]; s32 uA04; s32 uA08; s32 uA0C; u8 p2[0xA88 - 0xA10]; s32 uA88;
    void func_009966E0(); void func_00996A20(); void func_00996B00(); void func_00997B10(); void func_00996D10(); void func_00997080(); void func_00997C20(); void func_00997FB0(); void func_00998310(); void func_00998800(); void func_00998330(); void func_00998DB0(); void func_00999A40(); void func_00999DB0(); void func_0099A0C0(); void func_0099A880(); void func_0099AA20(); void func_0099AAB0();
};
typedef void (O::*PM)();
extern "C" void func_00995B40(O* s, s32 a, s32 b, s32 c) {
    s->uA88 = a;
    s->uA0C = b;
    if (c) {
    PM tab[18] = { &O::func_009966E0, &O::func_00996A20, &O::func_00996B00, &O::func_00997B10, &O::func_00996D10, &O::func_00997080, &O::func_00997C20, &O::func_00997FB0, &O::func_00998310, &O::func_00998800, &O::func_00998330, &O::func_00998DB0, &O::func_00999A40, &O::func_00999DB0, &O::func_0099A0C0, &O::func_0099A880, &O::func_0099AA20, &O::func_0099AAB0 };
        s->uA08 = s->uA04;
        s->uA04 = 10;
        s->u9B8 = 0;
        (s->*tab[s->uA04])();
    } else {
    PM tab[18] = { &O::func_009966E0, &O::func_00996A20, &O::func_00996B00, &O::func_00997B10, &O::func_00996D10, &O::func_00997080, &O::func_00997C20, &O::func_00997FB0, &O::func_00998310, &O::func_00998800, &O::func_00998330, &O::func_00998DB0, &O::func_00999A40, &O::func_00999DB0, &O::func_0099A0C0, &O::func_0099A880, &O::func_0099AA20, &O::func_0099AAB0 };
        s->uA08 = s->uA04;
        s->uA04 = 9;
        s->u9B8 = 0;
        (s->*tab[s->uA04])();
    }
}
