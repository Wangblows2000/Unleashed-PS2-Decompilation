// Family template: factory: builds a 0x48-byte argument block with func_00265B20(&args, 0x48, (N4<<16)|@N2@, self),
// sets three fields (0, 10.0f, 10.0f) at +0x2C, operator-new(@N1@) and, if allocated, constructs it with
// func_@A0@(p, &args); returns p. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* __nw__FUi(unsigned n);
extern "C" void func_00265B20(void* args, int size, u32 flags, void* self);
struct W20FactoryArgs_@SELF@ {
    u8 hdr[0x2C];
    u32 w2c;
    u32 f30;
    u32 f34;
    u8 tail[0x10];
};
extern "C" void* func_@A0@(void* p, W20FactoryArgs_@SELF@* a);
extern "C" void* func_@SELF@(void* self) {
    W20FactoryArgs_@SELF@ args;
    func_00265B20(&args, 0x48, ((u32)@N4@ << 16) | @N2@, self);
    args.w2c = (u32)@N3@ << 16;
    args.f30 = (u32)@N3@ << 16;
    args.f34 = 0;
    void* p = __nw__FUi(@N1@);
    if (p) p = func_@A0@(p, &args);
    return p;
}
