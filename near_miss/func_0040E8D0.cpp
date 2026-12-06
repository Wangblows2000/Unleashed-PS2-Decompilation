// near miss: 18/66, case 0x10/0x12 branch shapes (bnel+b nop vs beq) differ
#include "common.h"
extern "C" s32 func_0010CF00(s32 n);
extern "C" void func_0010D8D0(void* p, s32 v);
extern "C" void func_0010DB10(void* p, u32 v);
extern "C" u8 D_0087F7B0[];
extern s32 D_0087099C;
extern s32 D_00870998;
struct S { u16 u0; u16 p2; s32 u4; u16 u8; u16 pa; u32 uC; };
extern "C" s32 func_0040E8D0(S* s, s32 a) {
    s32 r = 9;
    s32 st = D_0087099C;
    s32 sub = D_00870998;
    switch (st) {
    case 0x10:
        r = 1;
        if (sub != r) {
            s32 k = 0x17;
            if (sub != k) {
                s->u0 = r;
                r = 0xC;
            } else {
                r = k;
            }
        }
        break;
    case 0x13:
    case 0x12: {
        s32 n = s->u8;
        u32 t = s->uC;
        if (n > 0 && n < 0x6E) {
            if (a) { r = 4; break; }
            s->u8 = 0;
            func_0010D8D0(D_0087F7B0, func_0010CF00(n));
            r = 4;
            break;
        }
        if (t >= 0x3C) { r = s->u4; break; }
        if (a) { r = 0xD; break; }
        s->uC = 0x3C;
        func_0010DB10(D_0087F7B0, t);
        r = 0xD;
        break;
    }
    case 0xD:
        r = 0x17;
        if (sub != r) r = 6;
        break;
    }
    return r;
}
