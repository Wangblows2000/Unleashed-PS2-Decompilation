#include "common.h"
struct S14Mgr { void (*fn)(void*, void*, s32); };
struct S14Fn { S14Mgr* m; char buf[4]; };
struct S14Self { char pad[0x23C]; S14Fn f; };
extern "C" void func_001C0520(S14Self* self, S14Fn* src) {
    if (src != &self->f) {
        if (self->f.m) {
            if (self->f.m->fn) self->f.m->fn(self->f.buf, self->f.buf, 1);
            self->f.m = 0;
        }
        S14Mgr* m = src->m;
        bool e = !m;
        if (!e) {
            self->f.m = m;
            src->m->fn(src->buf, self->f.buf, 0);
        }
    }
}
