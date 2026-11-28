// Family template: f32 returned by switch (self->@N3@) { 0: 60 * g->@N0@; 1: 60 * g->@N1@; 2: 60 * g->@N2@ } where g is
// the singleton returned by func_@A0@(); default 0. Roles TENTATIVE.
// SYMBOL: func_@SELF@
#include "common.h"
struct S_@SELF@ { u8 u0[@N3@]; s32 uSel; };
extern "C" u8* func_@A0@();
extern "C" f32 func_@SELF@(S_@SELF@* s) {
    f32 r = 0.0f;
    switch (s->uSel) {
    case 0: r = 60.0f * *(f32*)(func_@A0@() + @N0@); break;
    case 1: r = 60.0f * *(f32*)(func_@A0@() + @N1@); break;
    case 2: r = 60.0f * *(f32*)(func_@A0@() + @N2@); break;
    }
    return r;
}
