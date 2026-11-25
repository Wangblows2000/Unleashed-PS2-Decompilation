// Family template: builds a 0x34-byte descriptor on the stack with func_00265B20(&d, 0x34, id, arg) (id =
// (@N0@ << 16) | @N1@), clears its words at +0x2C and +0x30, then `new CC_@A0@(d)` (operator new(@N2@), out-of-line
// constructor taking the descriptor by reference), returned. Real names and the descriptor layout unknown.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W13_NEW_WITH_DESC34
#define DEF_W13_NEW_WITH_DESC34
struct W13Desc34 {
    u8 unk0[0x2C];
    u32 unk2C;
    u32 unk30;
};
extern "C" void func_00265B20(W13Desc34* d, u32 size, u32 id, void* arg);
#endif
struct CC_@A0@ {
    u8 unk[@N2@];
    CC_@A0@(const W13Desc34& d);
};
extern "C" CC_@A0@* func_@SELF@(void* arg) {
    W13Desc34 d;
    func_00265B20(&d, 0x34, ((u32)@N0@ << 16) | @N1@, arg);
    d.unk2C = 0;
    d.unk30 = 0;
    return new CC_@A0@(d);
}
