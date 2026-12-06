#include "common.h"
struct SStr_00311F10 { u8 f : 1; u8 sz : 7; };
struct Str_00311F10 { u32 w0; u32 w4; char* p8; };
struct It_00311F10 {
    char* p;
    It_00311F10(char* q) : p(q) {}
};
extern "C" s32 func_0067A9A8(double v);
extern "C" void func_00312040(Str_00311F10* s, const char* t, s32 a);
extern "C" void func_0029F720(Str_00311F10* d, Str_00311F10* s);
extern "C" void func_000D2760(Str_00311F10* s, s32 f);
extern "C" s32 func_00683658(s32 c);
extern "C" char D_007D2F40[];
extern "C" char D_007D2F48[];
struct S_00311F10 { u8 pad[0x38]; u16 flags; };
static inline char* sbegin(Str_00311F10* s) {
    if (s->w0 & 1) {
        return s->p8;
    }
    return (char*)s + 1;
}
static inline char* send(Str_00311F10* s) {
    char* d;
    u32 n;
    if (!(s->w0 & 1)) {
        d = (char*)s + 1;
        n = ((SStr_00311F10*)s)->sz;
    } else {
        d = s->p8;
        n = s->w4;
    }
    return d + n;
}
extern "C" void func_00311F10(S_00311F10* self, double v, Str_00311F10* out) {
    if (func_0067A9A8(v)) {
        Str_00311F10 t;
        func_00312040(&t, D_007D2F48, 0);
        func_0029F720(out, &t);
        func_000D2760(&t, -1);
    } else {
        Str_00311F10 t;
        func_00312040(&t, D_007D2F40, 0);
        func_0029F720(out, &t);
        func_000D2760(&t, -1);
    }
    if ((u16)(self->flags & 0x4000)) {
        for (It_00311F10 i(sbegin(out)); i.p < send(out); i.p++) {
            *i.p = func_00683658(*i.p);
        }
    }
}
