#include "common.h"
extern "C" u8 D_007CB2D0[];
extern "C" void* func_0028DEF0(int, void*, int);
extern "C" void func_0028ED40(void*);
struct P { char pad[4]; f32 x; f32 y; };
struct O { char pad[0x74]; u32 fl; P* p; u32 g; };
extern "C" void func_00281290(char* t, f32 x, f32 y) {
    O* o = *(O**)(t + 0xC);
    u32 fl = o->fl;
    if (fl & 2) {
        P* p = o->p;
        if (p->x == x) {
            if (fl & 4) {
                if (p->y == y) return;
            }
        }
    }
    o->fl = o->fl | 6;
    if (!o->p) o->p = (P*)func_0028DEF0(0x3C, D_007CB2D0, 0x153);
    o->p->x = x;
    o->p->y = y;
    o->g &= ~6u;
    o->g &= ~0x200000u;
    o->g &= ~0x80000u;
    func_0028ED40(o);
}
