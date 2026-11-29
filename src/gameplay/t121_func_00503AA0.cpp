#include "common.h"
struct Pad {
    char p0[8]; u8 delay; u8 rate; char pA[2];
    u32 cur; u32 inv; u32 press; u32 release; u32 rep; u32 cnt[32];
    char pA0[0x242 - 0xA0]; u8 hi; u8 lo; char p244[2]; u8 ax; u8 ay;
    char p248[0x284 - 0x248]; s8 analog;
};
extern "C" void func_00503AA0(Pad* p) {
    u16 raw = ~((p->hi << 8) | p->lo);
    u16 b = 0;
    if (raw & 0x1000) b |= 0x1000;
    if (raw & 0x4000) b |= 0x4000;
    if (raw & 0x8000) b |= 0x8000;
    if (raw & 0x2000) b |= 0x2000;
    if (raw & 0x10) b |= 0x10;
    if (raw & 0x40) b |= 0x40;
    if (raw & 0x80) b |= 0x80;
    if (raw & 0x20) b |= 0x20;
    if (raw & 0x200) b |= 0x200;
    if (raw & 0x400) b |= 0x400;
    if (raw & 0x4) b |= 0x4;
    if (raw & 0x1) b |= 0x1;
    if (raw & 0x8) b |= 0x8;
    if (raw & 0x2) b |= 0x2;
    if (raw & 0x800) b |= 0x800;
    if (raw & 0x100) b |= 0x100;
    if (p->analog != 0) {
        int x = 0x80 - p->ax;
        int y = 0x80 - p->ay;
        if (x < -0x40) b |= 0x2000;
        if (x > 0x40) b |= 0x8000;
        if (y < -0x40) b |= 0x4000;
        if (y > 0x40) b |= 0x1000;
    }
    u32 v = b;
    p->press = v & (p->cur ^ v);
    p->release = ~v & (p->cur ^ v);
    p->cur = v;
    p->inv = ~v;
    p->rep = p->press;
    for (u32 i = 0; i < 32; i++) {
        u32 m = 1 << i;
        if (p->press & m) {
            p->cnt[i] = p->delay;
        } else if (p->cur & m) {
            if (--p->cnt[i] == 0) {
                p->rep |= m;
                p->cnt[i] = p->rate;
            }
        }
    }
}
