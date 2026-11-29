#include "common.h"
class O {
public:
    u8 p0[0x174];
    s32 state;
    u8 p178[8];
    s32 f180;
    void func_00452120();
    void func_004522B0();
    void func_00452780();
    void func_00452920();
    void func_00452450();
    void func_00452570();
};
typedef void (O::*PM)();
extern "C" void func_00453280(O* s) {
    PM tab[7] = { &O::func_00452120, &O::func_004522B0, &O::func_00452780, &O::func_00452920,
                  &O::func_00452450, &O::func_00452570, &O::func_00452920 };
    s32 i = s->state;
    s->f180 = 1;
    if (i >= 0 && i < 4) {
        (s->*tab[i])();
    }
}
