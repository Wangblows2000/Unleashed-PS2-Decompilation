// Family template: factory: argument block built by func_00265B20(&args, @N0@, 0x10020000|@N2@, self);
// operator-new(@N1@); if allocated p = func_@A0@(p, &args); returns p. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* __nw__FUi(unsigned n);
extern "C" void func_00265B20(void* args, int size, u32 flags, void* self);
struct W20FactoryArgs_@SELF@ { u8 hdr[0x30]; };
extern "C" void* func_@A0@(void* p, W20FactoryArgs_@SELF@* a);
extern "C" void* func_@SELF@(void* self) {
    W20FactoryArgs_@SELF@ args;
    func_00265B20(&args, @N0@, 0x10020000 | @N2@, self);
    void* p = __nw__FUi(@N1@);
    if (p) p = func_@A0@(p, &args);
    return p;
}
