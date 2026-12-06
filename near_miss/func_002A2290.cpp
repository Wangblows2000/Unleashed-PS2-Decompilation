// near miss: 25/79, bool temporaries folded; n==1 keeps r in s1 differently
#include "common.h"
struct Node { void* prev; void* next; };
struct Lst {
    s32 n; Node h;
    bool empty() { return n == 0; }
};
struct O { char p[0x20]; char o20[0x1E8 - 0x20]; Lst l; char o1F4[4]; };
struct S { char p[0x110]; O* o; };
extern "C" s32 func_00119AD0(void*);
extern "C" void sq_getstring(void*, int, void*);
extern "C" int func_000DBBD0(void*);
extern "C" int func_00100740(void*, char*);
extern "C" void func_00116D20(void*, int);
extern "C" int sq_throwerror(void*, const char*);
extern "C" char D_007CC660[];
static inline char* gs(void* L, s32 n, int i) { char* v = 0; if (n >= i) sq_getstring(L, i, &v); return v; }
static inline bool isPlay(O* o) { return !o->l.empty() || func_000DBBD0(o->o20) != 0; }
static inline bool isPlayA(O* o) {
    if (!o->l.empty()) return true;
    if (func_000DBBD0(o->o20)) return true;
    return false;
}
extern "C" int SimpleModel_SqIsPlay(S* self, void* L)
{
    s32 n = func_00119AD0(L);
    if (n == 1) {
        func_00116D20(L, isPlayA(self->o));
        return 1;
    } else if (n == 2) {
        O* o = self->o;
        bool r;
        char* a = gs(L, n, 2);
        if (a == 0) {
            r = isPlay(o);
        } else {
            r = false;
            if (func_00100740(o->o1F4, a) == 0 && func_000DBBD0(o->o20)) r = true;
        }
        func_00116D20(L, r);
        return 1;
    }
    return sq_throwerror(L, D_007CC660);
}
/* SimpleModel_SqIsPlay was func_002A2290 (address 0x002A2290); evidence: analysis/naming/names.csv */
