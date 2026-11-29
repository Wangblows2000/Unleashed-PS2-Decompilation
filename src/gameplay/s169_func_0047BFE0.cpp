#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
struct S { s32 a, b, c; u8 d; char pad[3]; char sub[0x10]; };
extern "C" C_0084A2C0 func_000DB420(char*, char*);
extern "C" S* func_0047BFE0(S* d, S* s) {
    d->a = s->a;
    d->b = s->b;
    d->c = s->c;
    d->d = s->d;
    func_000DB420(d->sub, s->sub);
    return d;
}
