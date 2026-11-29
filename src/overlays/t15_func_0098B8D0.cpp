#include "common.h"
class O {
public:
    u8 p0[0xBEC]; u32 wBEC; u8 pBF0[0xD00 - 0xBF0]; f32 fD00;
    void func_0098AD90(); void func_0098AE20(); void func_0098AEA0(); void func_0098AF50(); void func_0098B140(); void func_0098B1D0(); void func_0098B240(); void func_0098B2D0(); void func_0098B310(); void func_0098B4F0(); void func_0098B690();
};
typedef void (O::*PM)();
extern "C" f32 func_0098D040(O*);
extern "C" f32 func_001F7E20();
extern "C" void func_0098B8D0(O* s) {
    PM tab[11] = { &O::func_0098AD90, &O::func_0098AE20, &O::func_0098AEA0, &O::func_0098AF50, &O::func_0098B140, &O::func_0098B1D0, &O::func_0098B240, &O::func_0098B2D0, &O::func_0098B310, &O::func_0098B4F0, &O::func_0098B690 };
    (s->*tab[s->wBEC])();
    f32 f = 0.875f / func_0098D040(s);
    s->fD00 = s->fD00 + f * func_001F7E20();
    if (s->fD00 > 1.0f) s->fD00 = 1.0f;
}
