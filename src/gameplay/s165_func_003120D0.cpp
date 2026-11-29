#include "common.h"
struct L003120D0 { u32 big : 1; u32 rest : 31; u32 len; char* ptr; };
struct S003120D0 { u8 big : 1; u8 len : 7; char buf[11]; };
union U003120D0 { L003120D0 l; S003120D0 s; };
extern "C" U003120D0* func_003120D0(U003120D0* self, char c) {
    char* p;
    if (*(u32*)self & 1) {
        p = self->l.ptr;
        self->l.len = 1;
    } else {
        self->s.len = 1;
        p = self->s.buf;
    }
    p[0] = c;
    p[1] = 0;
    return self;
}
