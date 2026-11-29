#include "common.h"
struct O {
    char b[0x208];
    s32 idx;
    void func_004D3C70();
    void func_004D3710();
    void func_004D3830();
    void func_004D3BC0();
};
typedef void (O::*PM)();
extern "C" void func_004D3240(O* o) {
    if (o->idx < 4) {
        PM tbl[4] = { &O::func_004D3C70, &O::func_004D3710, &O::func_004D3830, &O::func_004D3BC0 };
        (o->*tbl[o->idx])();
    }
}
