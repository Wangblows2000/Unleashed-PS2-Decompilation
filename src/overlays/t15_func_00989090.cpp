#include "common.h"
class O {
public:
    u8 p0[0xBEC]; u32 wBEC; u8 pBF0[0xD00 - 0xBF0]; f32 fD00;
    void func_009886D0(); void func_00988750(); void func_009889E0(); void func_00988BC0();
    void func_00988DF0(); void func_00988FD0(); void func_00989030();
};
typedef void (O::*PM)();
extern "C" f32 func_0098C990(O*);
extern "C" f32 func_001F7E20();
extern "C" void func_00989090(O* s) {
    PM tab[7] = { &O::func_009886D0, &O::func_00988750, &O::func_009889E0, &O::func_00988BC0,
                  &O::func_00988DF0, &O::func_00988FD0, &O::func_00989030 };
    (s->*tab[s->wBEC])();
    f32 f = 0.875f / func_0098C990(s);
    s->fD00 = s->fD00 + f * func_001F7E20();
    if (s->fD00 > 1.0f) s->fD00 = 1.0f;
}
