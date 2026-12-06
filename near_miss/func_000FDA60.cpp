// near miss: 11/33, orig keeps dead first instr of bnel target blocks; branch layout
#include "common.h"
struct E44 { char b[44]; };
struct S_000FDA60 { char pad[0x1C]; s32 n; E44* arr; };
extern "C" s32 func_000FE040(S_000FDA60* s);
extern "C" void* func_000FDA60(S_000FDA60* s) {
    s32 i = func_000FE040(s);
    if (i < 0 || i >= s->n) return s;
    if (s->n > i) { if (s->arr) s = (S_000FDA60*)&s->arr[i]; return s; }
    return s;
}
