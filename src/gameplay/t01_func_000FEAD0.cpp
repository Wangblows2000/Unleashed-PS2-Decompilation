#include "common.h"
struct B_000FEAD0 { u8 f : 1; u8 n : 7; };
struct Raw_000FEAD0 { u32 w[3]; };
struct Str_000FEAD0 {
    u32 w0;
    u32 len;
    char* ptr;
};
extern "C" Str_000FEAD0* func_000FEB50(Str_000FEAD0* t, u32 pos, u32 n, Str_000FEAD0* o);
extern "C" Str_000FEAD0* func_000FEAD0(Str_000FEAD0* t, Str_000FEAD0* o) {
    bool tl = (t->w0 & 1) != 0;
    if (!tl && !(o->w0 & 1)) {
        *(Raw_000FEAD0*)t = *(Raw_000FEAD0*)o;
        return t;
    }
    return func_000FEB50(t, 0, tl ? t->len : ((B_000FEAD0*)t)->n, o);
}
