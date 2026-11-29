#include "common.h"
struct S { char pad[0x1C]; f32 f1C; };
extern "C" f32 func_004A44D0(S*);
extern "C" f32 func_004A4510(S*);
extern "C" bool func_004A4430(S* s) {
    if (s->f1C < func_004A44D0(s)) return false;
    return !(func_004A4510(s) <= s->f1C);
}
