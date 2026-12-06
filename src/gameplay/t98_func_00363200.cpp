#include "common.h"
struct E { char pad0[2]; s16 id; char pad4[0x64]; };
struct Q { s32 a; s32 b; };
struct H { char pad[8]; s32 n; };
struct T { char pad0[4]; H* p4; E* p8; char padC[0x10]; Q* p1C; s32 x20; };
extern "C" void* func_0067ECC8(void*, s32, u32);
extern "C" s32 func_00363560(E*, void*, s32*);
extern "C" s32 func_003634A0(T*, s32);
extern "C" void CIdPostOffice_NotifySwitchId(void*, s32, s32);
extern "C" void func_003634E0(T*, s32);
extern "C" void func_00363520(T*, s32);
extern "C" void func_00363490(T*);
extern "C" s32 func_00363200(T* t, void* a, void* b) {
    s8 cnt[0x80];
    E* e = t->p8;
    Q* q = t->p1C;
    s32 r = 0;
    func_0067ECC8(cnt, 0, 0x80);
    for (s32 i = 0; i < t->p4->n; i++, e++, q++) {
        s32 v = func_00363560(e, a, &q->b);
        if (v) cnt[e->id]++;
        if (t->x20 == 0) q->a = v;
    }
    for (s32 i = 0; i < 0x80; i++) {
        s32 st = func_003634A0(t, i);
        if (cnt[i] > 0) {
            if (st == 0) {
                if (b) CIdPostOffice_NotifySwitchId(b, 1, i);
                func_003634E0(t, i);
            }
            r++;
        } else if (st == 1) {
            if (b) CIdPostOffice_NotifySwitchId(b, 0, i);
            func_00363520(t, i);
        }
    }
    if (t->x20 == 1) func_00363490(t);
    return r;
}
