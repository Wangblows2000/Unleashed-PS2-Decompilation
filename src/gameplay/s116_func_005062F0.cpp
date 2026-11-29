#include "common.h"
extern "C" {
int func_00506850(int);
void func_005053B0(void*, void*, int, int, f32, f32, f32);
void func_005063D0(void*);
extern f32 D_00870154;
struct S116Q {
    char pad[0x110]; int w110, w114, w118; int pad1C; f32 f120; f32 f124; int w128, w12C;
};
void func_005062F0(S116Q* s) {
    if (s->w118) {
        if (s->w128) {
            if (s->w12C) {
                if (func_00506850(s->w12C)) {
                    if (s->w128) {
                        if (s->w12C) s->w128 = 0;
                    }
                }
            }
        }
        if (s->w110) {
            s->w110 = 0;
        } else {
            if (s->w114) {
                f32 v = s->f120 - D_00870154;
                s->f120 = v;
                if (v <= 0.0f) {
                    s->f120 = 0.0f;
                    s->w114 = 0;
                    s->w118 = 0;
                }
            }
            func_005053B0(s, (char*)s + 0x90, 1, 1, 1.0f, s->f120, s->f124);
        }
        func_005063D0(s);
    }
}
}
