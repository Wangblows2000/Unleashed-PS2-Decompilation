#include "common.h"
struct Raw { f32 x, y, z; void* vt; };
struct V2 { f32 x, y; };
struct S { s32 a, b, c, d; s8 e; u8 f, g, h, i, j; s8 k; u8 l; V2 m; };
extern "C" u8 D_0084A2C0[];
extern "C" void CVector_Construct49(S* s);
extern "C" void func_002F3740(S* s, s32 n);
extern "C" void func_000DB420(Raw* r, void* p, Raw* v);
extern "C" s32 func_00351300(void* self, char* o) {
    Raw t;
    S s;
    Raw r;
    CVector_Construct49(&s);
    func_002F3740(&s, 1);
    s.b = 0;
    s.c = 15;
    S* d = *(S**)(o + 0x10);
    *d = s;
    func_000DB420(&r, d + 1, &t);
    r.vt = D_0084A2C0;
    t.vt = D_0084A2C0;
    return 1;
}
