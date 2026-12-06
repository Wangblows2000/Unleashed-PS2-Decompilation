#include "common.h"
struct P4B_000FDDD0 { u8 f : 1; u8 n : 7; };
struct P4Str_000FDDD0 {
    u32 w0;
    u32 len;
    char* ptr;
};
struct P4It_000FDDD0 {
    char* p;
    P4It_000FDDD0(char* q) : p(q) {}
    bool operator==(const P4It_000FDDD0& o) const { return p == o.p; }
    bool operator!=(const P4It_000FDDD0& o) const { return !(*this == o); }
};
inline P4It_000FDDD0 p4Begin(P4Str_000FDDD0* s) {
    return P4It_000FDDD0((s->w0 & 1) ? s->ptr : (char*)s + 1);
}
inline P4It_000FDDD0 p4End(P4Str_000FDDD0* s) {
    u32 sz;
    char* d;
    if (!(s->w0 & 1)) {
        d = (char*)s + 1;
        sz = ((P4B_000FDDD0*)s)->n;
    } else {
        d = s->ptr;
        sz = s->len;
    }
    return P4It_000FDDD0(d + sz);
}
extern "C" s32 func_0067DA60(s32 c);
extern "C" s32 func_00683658(s32 c);
extern "C" void func_000FDDD0(P4Str_000FDDD0* s) {
    for (P4It_000FDDD0 it = p4Begin(s); it != p4End(s); it.p++) {
        if (func_0067DA60(*it.p)) {
            *it.p = func_00683658(*it.p);
        }
    }
}
