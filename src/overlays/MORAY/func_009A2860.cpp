#include "common.h"
struct P9A2860 {
    void func_009A2930();
    void func_009A2940();
    void func_009A2950();
};
extern "C" void func_009A29C0(P9A2860*);
extern "C" void func_009A2860(P9A2860* self) {
    void (P9A2860::*tbl[3])() = { &P9A2860::func_009A2930, &P9A2860::func_009A2940, &P9A2860::func_009A2950 };
    (self->*tbl[*(u8*)((u8*)self + 0x290)])();
    func_009A29C0(self);
}
