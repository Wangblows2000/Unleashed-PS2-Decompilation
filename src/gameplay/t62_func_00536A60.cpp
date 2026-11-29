#include "common.h"
struct T62M536 { f32 m[16]; } __attribute__((aligned(16)));
extern "C" T62M536 D_008A4220;
extern "C" s32 D_00873F48;
extern "C" void func_00536B00(T62M536* m);
extern "C" void func_00537D40(s32 h, s32 reg, T62M536* m, s32 n);
extern "C" void func_00536A60(u8 kind, T62M536* m) {
    switch (kind) {
    default:
        asm __volatile__(
            "lq $8, 0x0(%1)\n"
            "lq $9, 0x10(%1)\n"
            "lq $10, 0x20(%1)\n"
            "lq $11, 0x30(%1)\n"
            "sq $8, 0x0(%0)\n"
            "sq $9, 0x10(%0)\n"
            "sq $10, 0x20(%0)\n"
            "sq $11, 0x30(%0)\n"
            : : "r"(&D_008A4220), "r"(m) : "$8", "$9", "$10", "$11", "memory");
        break;
    case 1:
        func_00536B00(m);
        break;
    case 2:
        func_00537D40(D_00873F48, 0x3F0, m, 4);
        break;
    case 3:
        func_00537D40(D_00873F48, 0x3F4, m, 4);
        break;
    }
}
