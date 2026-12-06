#include "common.h"
extern "C" void func_00218A10(void* d);
extern "C" int func_00286520(void* p);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
extern "C" void* func_002864C0(void* p);
extern "C" int func_00286EF0(void* p);
extern "C" void func_00286F00(void* p, int a, void* o, int c);
extern "C" void func_000DCC90(void* d, void* s);
extern "C" void func_000D2760(void* p, s32 f);
extern "C" void func_000FE660(void* v, void* pos, s32 n, void* val);
extern "C" void func_000FE4A0(void* out, void* b, void* e, s32 c);
extern "C" void func_000D23E0(void* p, s32 f);
extern "C" u8 D_00850390[];
struct Loc { void* vp; int p; int x; s8 c; };
struct Str { char pad[0x10]; };
struct L { s32 a; s32 n; char* p; s32 q; };
extern "C" s32 func_00219350(s32* out) {
    Loc a;
    L l;
    Str s;
    char buf[0x100];
    func_00218A10(&a);
    if (!func_00286520(&a)) {
        out[0] = 0;
        out[1] = 0;
        out[2] = 0;
        a.vp = D_00850390;
        CSDLIB_RCPtrAbs_Construct2(&a, 0);
        return 0;
    }
    l.a = 0;
    l.n = 0;
    l.p = 0;
    for (s32 i = 0; i < func_00286EF0(func_002864C0(&a)); i++) {
        func_00286F00(func_002864C0(&a), i, buf, 0x100);
        func_000DCC90(&s, buf);
        func_000FE660(&l, l.p + l.n * 12, 1, &s);
        func_000D2760(&s, -1);
    }
    out[0] = 0;
    out[1] = 0;
    out[2] = 0;
    func_000FE4A0(out, l.p, l.p + l.n * 12, a.c);
    func_000D23E0(&l, 0);
    a.vp = D_00850390;
    CSDLIB_RCPtrAbs_Construct2(&a, 0);
    return 0;
}
