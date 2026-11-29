#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
struct Mtx;
extern "C" void func_001FA490(Mtx* d, const Mtx* s);
struct Mtx {
    char b[0x40];
    Mtx() {}
    Mtx& operator=(const Mtx& o) { func_001FA490(this, &o); return *this; }
};
struct S { char pad[0x80]; Mtx m; char pad2[0x860 - 0xC0]; char tab[4]; };
extern "C" char D_007C8418[];
extern "C" s32 func_00260250(void* t, const char* n);
extern "C" void func_00260890(void* t, Mtx* out, s32 i);
extern "C" Mtx func_001FA500(const Mtx* a, const Mtx* b);
extern "C" C_0084A2C0 func_001F9D00(const Mtx* m);
extern "C" C_0084A2C0 func_000DB420(s32 k, const C_0084A2C0& v);
inline s32 getMtx(S* s, Mtx* out) {
    s32 i = func_00260250(s->tab, D_007C8418);
    if (i < 0) return 0;
    func_00260890(s->tab, out, i);
    *out = func_001FA500(&s->m, out);
    return 1;
}
extern "C" s32 func_0024F6C0(S* s, char* p) {
    Mtx m;
    if (getMtx(s, &m) != 0) {
        C_0084A2C0 v = func_001F9D00(&m);
        func_000DB420(*(s32*)(p + 0x10), v);
        return 1;
    }
    return 0;
}
