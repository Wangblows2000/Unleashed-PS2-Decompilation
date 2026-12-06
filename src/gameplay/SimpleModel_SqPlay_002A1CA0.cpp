#include "common.h"
struct It { void* p; It(void* q) : p(q) {} It(const It& o) : p(o.p) {} };
struct Node { void* prev; void* next; };
struct Lst;
extern "C" It func_002A2FC0(Lst*, It, It);
struct Lst {
    s32 n; Node h;
    void clear() { func_002A2FC0(this, It(h.next), It(&h)); }
};
struct O { char p[0x1E8]; Lst l; };
struct S { char p[0x110]; O* o; };
extern "C" s32 func_00119AD0(void*);
extern "C" void sq_getstring(void*, int, void*);
extern "C" void sq_getinteger(void*, int, void*);
extern "C" void func_001191F0(void*, int, void*);
extern "C" int func_0029EF00(O*, char*, bool, bool, f32);
extern "C" void func_00116D20(void*, int);
extern "C" int sq_throwerror(void*, const char*);
extern "C" char D_007CCC00[];
static inline bool run(S* self, char* a, bool b, bool c, f32 f) {
    if (func_0029EF00(self->o, a, b, c, f)) {
        self->o->l.clear();
        return true;
    }
    return false;
}
static inline char* gs(void* L, s32 n, int i) { char* v = 0; if (n >= i) sq_getstring(L, i, &v); return v; }
static inline s32 gi(void* L, s32 n, int i) { s32 v = 0; if (n >= i) sq_getinteger(L, i, &v); return v; }
static inline f32 gf(void* L, s32 n, int i) { f32 v = 0.0f; if (n >= i) func_001191F0(L, i, &v); return v; }
extern "C" int SimpleModel_SqPlay(S* self, void* L)
{
    s32 n = func_00119AD0(L);
    if (n == 2) {
        char* a = gs(L, n, 2);
        func_00116D20(L, run(self, a, false, false, 0.2f));
        return 1;
    } else if (n == 3) {
        char* a = gs(L, n, 2);
        s32 b = gi(L, n, 3);
        func_00116D20(L, run(self, a, b != 0, false, 0.2f));
        return 1;
    } else if (n == 4) {
        char* a = gs(L, n, 2);
        s32 b = gi(L, n, 3);
        s32 c = gi(L, n, 4);
        func_00116D20(L, run(self, a, b != 0, c != 0, 0.2f));
        return 1;
    } else if (n == 5) {
        char* a = gs(L, n, 2);
        s32 b = gi(L, n, 3);
        s32 c = gi(L, n, 4);
        f32 f = gf(L, n, 5);
        func_00116D20(L, run(self, a, b != 0, c != 0, f));
        return 1;
    }
    return sq_throwerror(L, D_007CCC00);
}
/* SimpleModel_SqPlay was func_002A1CA0 (address 0x002A1CA0); evidence: analysis/naming/names.csv */
