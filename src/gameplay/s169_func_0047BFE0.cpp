#include "common.h"
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
struct S { s32 a, b, c; u8 d; char pad[3]; char sub[0x10]; };
extern "C" CVector func_000DB420(char*, char*);
extern "C" S* func_0047BFE0(S* d, S* s) {
    d->a = s->a;
    d->b = s->b;
    d->c = s->c;
    d->d = s->d;
    func_000DB420(d->sub, s->sub);
    return d;
}
