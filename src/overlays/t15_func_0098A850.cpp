#include "common.h"
class O {
public:
    u8 p0[0xBEC]; u32 wBEC; u8 pBF0[0xD00 - 0xBF0]; f32 fD00;
    void func_00989E20(); void func_00989E80(); void func_0098A010(); void func_0098A2D0();
    void func_0098A520(); void func_0098A7A0();
};
typedef void (O::*PM)();
extern "C" f32 func_0098CE20(O*);
extern "C" f32 func_001F7E20();
extern "C" void func_0098A850(O* s) {
    PM tab[6] = { &O::func_00989E20, &O::func_00989E80, &O::func_0098A010, &O::func_0098A2D0,
                  &O::func_0098A520, &O::func_0098A7A0 };
    (s->*tab[s->wBEC])();
    f32 f = 0.875f / func_0098CE20(s);
    s->fD00 = s->fD00 + f * func_001F7E20();
    if (s->fD00 > 1.0f) s->fD00 = 1.0f;
}
