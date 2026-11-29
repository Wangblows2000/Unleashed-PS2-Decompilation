#include "common.h"
extern "C" void func_00535C90(s32 a);
extern "C" void func_0067ECC8(void* p, s32 v, s32 n);
struct S121Obj535680 {
    char p0[8];
    u16 w8;
    char p1[0xE];
    union {
        struct { u64 lo : 37; u64 f : 14; u64 hi : 13; } b;
        u16 h;
    } u;
};
extern "C" s32 func_00535680(S121Obj535680* o) {
    s32 sz;
    switch (o->w8 & 0xFE00) {
    case 0x6600:
    case 0x6800:
    case 0x6A00:
    case 0x6C00:
        sz = (s32)(o->u.b.f << 8);
        break;
    default:
        sz = (o->u.h & 0x3FFF) << 8;
        break;
    }
    if (sz != 0) {
        func_00535C90(sz);
        func_0067ECC8(o, 0, 0x30);
        return 1;
    }
    return -1;
}
