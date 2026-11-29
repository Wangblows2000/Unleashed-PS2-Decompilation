#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_000DB420(void* d, void* s);
struct Blk { int d[8]; };
struct S {
    u8 a; char pad[0xF];
    char v[0x10];
    Blk b;
    int i;
    f32 f;
    u8 c;
};
extern "C" S* func_0047BF00(S* d, S* s) {
    d->a = s->a;
    func_000DB420(d->v, s->v);
    d->b = s->b;
    d->i = s->i;
    d->f = s->f;
    d->c = s->c;
    return d;
}
