// Family template: `p = func_@A0@(); if (!p) throw_exception(C_@A1@()); return p->unk0 (f32);` (exception class C_@A1@ derived
// from the fixed base C_0084A6A0, temporary on the stack; throw_exception func_000D15C0). Names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
struct C_0084A6A0 {
    virtual ~C_0084A6A0() {}
};
struct C_@A1@ : C_0084A6A0 {
};
extern "C" void func_000D15C0(const C_0084A6A0& e);
struct W19P_@SELF@ { f32 unk0; };
extern "C" W19P_@SELF@* func_@A0@(void);
extern "C" f32 func_@SELF@(void) {
    W19P_@SELF@* p = func_@A0@();
    if (p == 0) func_000D15C0(C_@A1@());
    return p->unk0;
}
