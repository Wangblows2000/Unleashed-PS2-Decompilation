#include "common.h"
struct St { s32 cur; s32 prev; s32 n8; };
inline void setSt(St* s, s32 v) { s->prev = s->cur; s->cur = v; }
struct Obj {
    St* p0;
    St* p4;
    char pad8[0x290 - 0x8];
    s32 arr[(0x2D0 - 0x290) / 4];
    s32 m2d0;
    s32 m2d4;
    char pad2d8[4];
    f32 m2dc;
    f32 m2e0;
    f32 m2e4;
    f32 m2e8;
    char pad2ec[4];
    u8 idx;
};
extern "C" void* D_008737E0;
extern "C" void func_004751D0(void*, s32);
extern "C" bool func_004CC9D0(Obj* o) {
    bool r = false;
    bool b = o->m2e8 >= o->m2e4;
    if (o->p0->n8 >= o->arr[o->idx]) {
        o->m2e0 = o->m2e0 + 0.5f;
        if (b) o->m2d4 = 1;
    } else {
        o->m2e0 = o->m2e0 - 1.0f;
        if (b) o->m2d4 = -1;
    }
    if (o->m2e0 <= -1.0f) {
        o->m2d4 = -1;
        o->m2d0 = 5;
    } else if (o->m2e0 >= 2.0f) {
        o->m2e0 = 2.0f;
    }
    if (o->m2e0 == 0.0f && o->m2dc != 0.0f) {
        o->m2dc = 0.0f;
        o->m2d0 = 5;
        setSt(o->p0, 5);
        setSt(o->p4, 2);
        func_004751D0(D_008737E0, 3);
    } else if (o->m2e0 == 1.0f && o->m2dc != 1.0f) {
        o->m2dc = 1.0f;
        r = true;
        func_004751D0(D_008737E0, -1);
    } else if (o->m2e0 == 2.0f && o->m2dc != 2.0f) {
        o->m2dc = 2.0f;
        o->m2d0 = 2;
        setSt(o->p0, 2);
        setSt(o->p4, 5);
        func_004751D0(D_008737E0, 4);
    }
    o->idx++;
    o->p0->n8 = 0;
    return r;
}
