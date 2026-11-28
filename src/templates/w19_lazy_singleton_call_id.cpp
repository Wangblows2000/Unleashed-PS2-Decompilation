// Family template: if (self->id > -1) { lazily construct a static manager (guard byte in $gp, pointer in $gp, atexit registration) and call func_@A7@(mgr, self->id); self->id = -1; }. Names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
struct W19Mgr { u32 d[8]; };
struct W19Blk { u32 d[4]; };
extern W19Mgr D_@A0@;
extern W19Blk D_@A1@;
extern W19Mgr* D_@A2@;
extern s8 D_@A3@;
extern "C" void func_@A4@(W19Mgr* m);
extern "C" void func_@A5@(W19Mgr* m, void (*dtor)(), W19Blk* b);
extern "C" void func_@A6@();
extern "C" void func_@A7@(W19Mgr* m, s32 id);
struct W19S_@SELF@ { s32 id; };
extern "C" void func_@SELF@(W19S_@SELF@* s) {
    if (s->id > -1) {
        if (!D_@A2@) {
            if (!D_@A3@) {
                func_@A4@(&D_@A0@);
                func_@A5@(&D_@A0@, func_@A6@, &D_@A1@);
                D_@A3@ = 1;
            }
            D_@A2@ = &D_@A0@;
        }
        func_@A7@(D_@A2@, s->id);
        s->id = -1;
    }
}
