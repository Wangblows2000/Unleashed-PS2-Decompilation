#include "common.h"
typedef int V __attribute__((mode(TI)));
struct S121Obj5383A0 { char p0[0x20]; u32 flip; };
extern "C" u8* func_005383A0(S121Obj5383A0* o, u32* out, u32 a2, u32 a3, u32 t0) {
    u32 fl = o->flip ? 0x200 : 0;
    u32 t1 = a2 * a3;
    u64 hi = t0;
    out[0] = 0x01000404;
    out[1] = 0;
    out[2] = 0;
    out[3] = fl | ((t1 + 2) << 16) | 0x6C000000;
    *(V*)(out + 4) = 0;
    out[4] = a2;
    out[7] = a2 * 208;
    *(u64*)(out + 8) = (u64)a2 | 0x0000400000008000ULL | (hi << 47) | 0x3000000000000000ULL;
    *(u64*)(out + 10) = 0x412;
    o->flip = o->flip ^ 1;
    return (u8*)(out + 12);
}
