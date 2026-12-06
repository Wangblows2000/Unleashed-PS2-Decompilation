#include "common.h"
struct B { u32 w[7]; };
struct Src { u32 w[8]; B b; f32 f; };
struct Dst { char pad[0x1130]; u32 w[8]; B b; f32 f; };
extern "C" void func_001E69A0(char* d, char* s);
extern "C" void CVector_Construct10(Dst* d, Src* s) {
    d->w[0] = s->w[0]; d->w[1] = s->w[1]; d->w[2] = s->w[2]; d->w[3] = s->w[3];
    d->w[4] = s->w[4]; d->w[5] = s->w[5]; d->w[6] = s->w[6]; d->w[7] = s->w[7];
    d->b = s->b;
    d->f = s->f;
    func_001E69A0((char*)d + 0x1170, (char*)s + 0x40);
}
/* CVector_Construct10 was func_001E6920 (address 0x001E6920); evidence: analysis/naming/names.csv */
