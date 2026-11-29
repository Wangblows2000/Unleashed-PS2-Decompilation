#include "common.h"
struct Key { s32 time; f32 v; char pad[0x10]; };
struct Track { s32 mode; s32 n; Key* keys; };
struct Pair { Key* k; s32 v; };
struct F { f32 v; };
extern "C" f32 func_0067B4D0(f32 a, f32 b);
extern "C" void func_0028BCA0(F* o, u32 kind, s32 x, Pair* p);
extern "C" void func_0028B610(F* o, u32 kind, s32 x, Pair* a, Pair* b);
extern "C" void func_0028B590(F* o, u32 kind, s32 x, Pair* a, Pair* b);
extern "C" void func_0028B850(F* o, Key* a, Key* b);
extern "C" f32 func_0028BF40(f32 t, s32 a, s32 b);
extern "C" void func_0028B220(F* out, Track* tr, s32** tbl, u32 kind, s32* flag, s32 x, f32 t, f32 dt) {
    s32 last = tr->keys[tr->n - 1].time;
    if ((f32)last <= t) {
        if (tr->mode == 2) {
            if (last == 0) {
                t = 0.0f;
                if (!(dt <= t)) *flag = 0;
            } else {
                t = func_0067B4D0(t, (f32)last);
            }
        } else {
            if (!(dt <= 0.0f)) *flag = 0;
            s32 v = tbl ? (*tbl)[tr->n - 1] : 0;
            Pair p;
            p.k = &tr->keys[tr->n - 1];
            p.v = v;
            func_0028BCA0(out, kind, x, &p);
            return;
        }
    }
    if (!((f32)tr->keys[0].time <= t)) {
        if (dt < 0.0f) *flag = 0;
        s32 v = tbl ? (*tbl)[0] : 0;
        Pair p;
        p.k = tr->keys;
        p.v = v;
        func_0028BCA0(out, kind, x, &p);
        return;
    }
    Pair lo, hi;
    lo.k = 0; lo.v = 0; hi.k = 0; hi.v = 0;
    for (s32 i = 0; i < tr->n; i++) {
        lo = hi;
        hi.k = &tr->keys[i];
        hi.v = tbl ? (*tbl)[i] : 0;
        if (!((f32)hi.k->time <= t)) break;
    }
    if (!lo.k) lo = hi;
    switch (kind) {
    case 0: case 12: case 13: case 14:
        func_0028B610(out, kind, x, &lo, &hi);
        break;
    case 1: case 2: case 3: case 4: case 5:
        func_0028B590(out, kind, x, &lo, &hi);
        break;
    case 6: {
        F tmp;
        func_0028B590(&tmp, kind, x, &lo, &hi);
        f32 a = lo.k->v, b = hi.k->v;
        f32 fr;
        if (b == a) fr = 0.0f; else fr = (tmp.v - a) / (b - a);
        tmp.v = func_0028BF40(fr, (s32)a, (s32)b);
        *(s32*)out = *(s32*)&tmp;
        break;
    }
    case 7: case 8: case 9: case 10: case 11:
        func_0028B850(out, lo.k, hi.k);
        break;
    default:
        func_0028B610(out, kind, x, &lo, &hi);
        break;
    }
}
