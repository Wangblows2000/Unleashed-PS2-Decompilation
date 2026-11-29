#include "common.h"
struct E { u8 p0[6]; s8 vol; u8 p7; u16 fl; u16 w; u8 pa[4]; s32 id; u8 pb[0xC]; f32 pos[3]; u8 pc[0x3C - 0x2C]; };
struct Bank { u8 pad[0x28]; E e[0x30]; };
struct M { u8 on; u8 pad[3]; Bank* bank; };
extern "C" char D_00874A00[];
extern "C" char D_00885A70[];
extern "C" M* D_00873264;
extern "C" s8 D_00872C2C;
extern "C" void func_002C2510(void*);
extern "C" void func_002C2570();
extern "C" void func_00539F80(void*, void (*)(), void*);
extern "C" s32 func_002C4CE0(Bank* m, s32 id, s32 a, void* p2, f32 f, s32 b, s32 c, void* p1, void* d, void* p3);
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
static inline bool check(Bank* b, s32 ch, s32 id) {
    if (ch < 0 || ch >= 0x30) return false;
    E* e = &b->e[ch];
    if ((!e->fl) & 0x17) return false;
    if (e->id != id && id != -1) return false; return true;
}
static inline s32 set_w(Bank* b, s32 ch, u16 v) {
    if (ch >= 0 && ch < 0x30) {
        E* e = &b->e[ch];
        u16 f = e->fl;
        if (f & 0x8000) {
            if (f & 0x1000) e->fl = f | 0x2000;
            else e->w = v;
        }
    }
    return ch;
}
extern "C" s32 func_002C5E40(s32 id, u16 v, void* p2, void* p3, s32 ch) {
    if (id == 0) return -1;
    M* m = inst();
    Bank* b;
    if (m && m->on && (b = m->bank) != 0) {
        ch = check(b, ch, id) ? ch : func_002C4CE0(b, id, -1, p2, 0.0f, 0, 0, 0, p3, 0);
        if (ch >= 0) {
            return set_w(b, ch, v);
        }
    }
    return -1;
}
