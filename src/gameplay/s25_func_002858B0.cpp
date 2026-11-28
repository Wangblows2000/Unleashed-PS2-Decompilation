#include "common.h"
extern "C" void func_0029D470(void* a, void* l);
extern "C" void func_000FE4A0(void* out, void* b, void* e, s32 c);
extern "C" void func_000D23E0(void* p, s32 f);
struct L25 { s32 a; s32 n; char* p; s8 c; L25() { a = 0; n = 0; p = 0; } };
struct S25Ow { char pad[0xC]; void* m; };
extern "C" s32 func_002858B0(s32* out, S25Ow* o) {
    L25 l;
    func_0029D470(o->m, &l);
    out[0] = 0;
    out[1] = 0;
    out[2] = 0;
    func_000FE4A0(out, l.p, l.p + l.n * 12, l.c);
    func_000D23E0(&l, 0);
    return 0;
}
