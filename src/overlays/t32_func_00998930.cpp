#include "common.h"
struct O;
typedef void (O::*PM)();
struct O {
    u8 p0[0x9B8]; f32 u9B8; u8 p1[0xA04 - 0x9BC]; s32 uA04; s32 uA08; s32 uA0C; u8 p2[0xA88 - 0xA10]; s32 uA88;
    u8 p3[0xBC0 - 0xA8C]; s32 uBC0;
    void func_009966E0(); void func_00996A20(); void func_00996B00(); void func_00997B10(); void func_00996D10(); void func_00997080(); void func_00997C20(); void func_00997FB0(); void func_00998310(); void func_00998800(); void func_00998330(); void func_00998DB0(); void func_00999A40(); void func_00999DB0(); void func_0099A0C0(); void func_0099A880(); void func_0099AA20(); void func_0099AAB0();
    void func_0098C720(); void func_0098CD90(); void func_0098D9C0(); void func_0098DB30(); void func_0098E510();
    void SetState(s32 n) {
        PM tab[18] = { &O::func_009966E0, &O::func_00996A20, &O::func_00996B00, &O::func_00997B10, &O::func_00996D10, &O::func_00997080, &O::func_00997C20, &O::func_00997FB0, &O::func_00998310, &O::func_00998800, &O::func_00998330, &O::func_00998DB0, &O::func_00999A40, &O::func_00999DB0, &O::func_0099A0C0, &O::func_0099A880, &O::func_0099AA20, &O::func_0099AAB0 };
        uA08 = uA04;
        uA04 = n;
        u9B8 = 0;
        (this->*tab[uA04])();
    }
};
extern "C" void func_0098B5B0(O*);
extern "C" void func_0098B080(O*);
extern "C" void func_00996110(O*, s32, s32);
extern "C" void func_00279210(O*, s32);
extern "C" void func_00998930(O* s) {
    PM t[5] = { &O::func_0098C720, &O::func_0098CD90, &O::func_0098D9C0, &O::func_0098DB30, &O::func_0098E510 };
    (s->*t[s->uA88])();
    if (s->uBC0 != 0) {
        switch (s->uA0C) {
        case 16:
            if (s->uA88 == 4) func_00279210(s, 0);
            break;
        case 4:
            s->uA88 = -1;
            func_0098B080(s);
            func_00996110(s, 0, 1);
            return;
        case 2:
            func_0098B5B0(s);
            break;
        }
        s->uA88 = -1;
        s->SetState(s->uA0C);
    }
}
