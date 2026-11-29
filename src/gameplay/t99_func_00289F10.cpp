#include "common.h"
struct S289 {
    char pad0[0x28]; s32 w28;
    char pad2c[0x40 - 0x2C]; f32 f40; s32 w44;
    char pad48[0x7C - 0x48]; u32 w7c;
    char pad80[0x8C - 0x80]; s32 w8c;
};
struct P289 { char pad[8]; s32 w8; };
extern "C" void func_0028A0A0(S289*, P289*, s32, s32, s32);
extern "C" void func_0028ACE0(S289*, P289*, s32);
extern "C" void func_0028A7D0(S289*);
extern "C" void func_0028A380(S289*, P289*, s32, s32);
extern "C" void func_00289F10(S289* s, P289* p, s32 a, s32 b, s32 c, s32 d, u32 flags) {
    if (s->w8c == 0) return;
    if (p->w8 == 0) return;
    if (!(flags & 1)) {
        u32 st = s->w7c;
        if (!(st & 0x80000)) {
            s32 o28;
            s32 o44;
            s32 full;
            o28 = s->w28;
            o44 = s->w44;
            f32 o40 = s->f40;
            full = (st & 0xF00) == 0xF00;
            func_0028A0A0(s, p, a, b, d);
            if (!(st & 0x200000)) s->w7c |= 0x18000;
            if (o28 != s->w28) s->w7c |= 0x28000;
            if (o44 != s->w44) s->w7c |= 0x48000;
            if (o40 != s->f40) func_0028ACE0(s, p, d);
            if (!full) {
                func_0028A7D0(s);
                s->w7c |= 0x48000;
            }
        }
    }
    if (s->w7c & 0x8000) func_0028A380(s, p, c, d);
}
