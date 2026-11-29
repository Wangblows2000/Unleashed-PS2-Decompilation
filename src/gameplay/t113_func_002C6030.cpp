#include "common.h"
struct E { u8 p0[6]; s8 vol; u8 p7; u16 fl; u8 pa[6]; s32 id; u8 pb[0xC]; f32 pos[3]; u8 pc[0x3C - 0x2C]; };
struct Bank { u8 pad[0x28]; E e[0x30]; };
struct M { u8 on; u8 pad[3]; Bank* bank; };
extern "C" char D_00874A00[];
extern "C" char D_00885A70[];
extern "C" M* D_00873264;
extern "C" s8 D_00872C2C;
extern "C" void func_002C2510(void*);
extern "C" void func_002C2570();
extern "C" void func_00539F80(void*, void (*)(), void*);
static inline M* inst() {
    if (!D_00873264) {
        if (!D_00872C2C) {
            func_002C2510(D_00874A00);
            func_00539F80(D_00874A00, func_002C2570, D_00885A70);
            D_00872C2C = 1;
        }
        D_00873264 = (M*)D_00874A00;
    }
    return D_00873264;
}
static inline E* get(Bank* b, s32 ch) {
    if (ch < 0 || ch >= 0x30) return 0;
    return &b->e[ch];
}
static inline bool check(Bank* b, s32 ch, s32 id) {
    if (ch < 0 || ch >= 0x30) return false;
    E* e = &b->e[ch];
    if ((!e->fl) & 0x17) return false;
    if (e->id != id && id != -1) return false; return true;
}
static inline void set_pos(Bank* b, s32 ch, const f32* p) {
    if (ch < 0 || ch >= 0x30) return;
    E* e = &b->e[ch];
    e->pos[0] = p[0];
    e->pos[1] = p[1];
    e->pos[2] = p[2];
    e->fl |= 0x200;
}
static inline s32 set_vol(Bank* b, s32 ch, s8 vol) {
    if (ch >= 0 && ch < 0x30) {
        E* e = &b->e[ch];
        if (e->fl) {
            e->vol = vol;
            if (vol > 100) e->vol = 100;
            if (e->vol < -100) e->vol = -100;
            e->fl |= 0x100;
        }
    }
    return ch;
}
extern "C" s32 func_002C6030(s32 id, s8 vol, const f32* pos, s32 ch) {
    if (id == 0) return -1;
    M* m = inst();
    Bank* b;
    if (m && m->on && (b = m->bank) != 0) {
        if (check(b, ch, id)) {
            set_pos(b, ch, pos);
            return set_vol(b, ch, vol);
        }
    }
    return -1;
}
