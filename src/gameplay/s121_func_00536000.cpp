#include "common.h"
extern "C" void func_005388B0(void* p, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7,
                              s64 s0, s64 s1, s64 s2, s64 s3, s64 s4, s64 s5, s64 s6, s64 s7, s64 s8);
struct S121Obj536000 { char p0[8]; u16 w8; u16 wA; u16 wC; u16 wE; char p1[0x10]; };
extern "C" s32 func_00536000(S121Obj536000* o, s32 a1, s32 a2, s64 a3, s64 a4, s64 a5, s32 flag) {
    s32 code;
    u32 wc = o->wC;
    u32 we = o->wE;
    s64 wa = 0;
    switch (o->w8 & 0xFF00) {
    case 0x6200: code = flag ? 0x2C : 0x24; break;
    case 0x6400: code = 0x1B; break;
    case 0x6300: wa = o->wA; code = flag ? 0x2C : 0x24; break;
    case 0x6500: wa = o->wA; code = 0x1B; break;
    default: return -1;
    }
    func_005388B0((char*)o + 0x10, a1, code, wc, we, 1, 0, a2, a3, 0, 0, 0, wa, a4, a5, 2, 0xF70);
    return 0;
}
